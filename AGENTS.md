# Agent & Developer Notes

## 1. Fork Architecture
- Keep custom features in standalone modules (`src/pipe/modules/{diffus,xpass,crt,ntsc}/`) and separate preset files rather than modifying `filmsim` directly, so rebasing/merging upstream `hanatos/vkdt` stays conflict-free.

## 2. Building with the Nix Flake
If the host lacks `clang`/`glslang`/`vulkan-headers` (e.g. immutable distros), build inside `nix develop`. Note that a host `rustup` toolchain on `PATH` (typically `~/.cargo/bin`) can conflict with Nix's `cargo` when compiling `i-raw/rawloader-c`; strip `~/.cargo/bin` from `PATH` inside the dev shell:

```bash
# CLI + modules + LUTs:
nix --extra-experimental-features "nix-command flakes" develop --command bash -c \
  'export PATH=$(echo "$PATH" | tr : "\n" | grep -v "\.cargo/bin" | paste -sd:); make -j$(nproc) cli lut VKDT_USE_RAWINPUT=2 VKDT_USE_MCRAW=0'

# Full build including GUI (bin/vkdt):
nix --extra-experimental-features "nix-command flakes" develop --command bash -c \
  'export PATH=$(echo "$PATH" | tr : "\n" | grep -v "\.cargo/bin" | paste -sd:); make -j$(nproc) all VKDT_USE_RAWINPUT=2 VKDT_USE_MCRAW=0'
```

## 3. Running Nix-Built Binaries on Non-NixOS Linux
Nix-built `bin/vkdt` and `bin/vkdt-cli` link against Nix's `vulkan-loader` and `glibc`. On non-NixOS hosts, system `/usr/share/vulkan/icd.d/*.json` ICDs often fail to load due to `libLLVM`/`glibc` mismatches, and an unpinned `nixpkgs#mesa` can also mismatch `glibc`. Point `VK_DRIVER_FILES` at the Mesa built from **this repo's `flake.lock`**:

```bash
MESA=$(nix --extra-experimental-features "nix-command flakes" build --inputs-from . --no-link --print-out-paths "nixpkgs#mesa")

VK_DRIVER_FILES="$MESA/share/vulkan/icd.d/<driver>_icd.x86_64.json" \
  ./bin/vkdt-cli -g <graph.cfg> --filename <out> --format o-jpg --quality 95
```

(The same `VK_DRIVER_FILES=...` prefix applies when launching `./bin/vkdt`.)

## 4. Custom Modules
- **`src/pipe/modules/diffus/`** (GPL-3.0-or-later) — GPU optical diffusion / mist filter ported from upstream `spektrafilm` (`apply_diffusion_filter_um`):
  - Models **Glimmerglass**, **Black Pro-Mist**, **Pro-Mist**, and **CineBloom** as an energy-conserving blend of unscattered light and a 9-exponential PSF (`core` + warmth-redistributed `halo` + power-law `bloom`).
  - `setup.comp` projects all 9 exponentials analytically onto a 16-tap log-spaced Gaussian pyramid bank (`dt_api_blur`) via Maxwell-Boltzmann log-sigma density ($u^3 e^{-u^2/2}$).
  - Note: very low-resolution comparisons against a point-sampled 2D exponential PSF ($e^{-r/\lambda}/(2\pi\lambda^2)$) diverge when $\lambda < 1\text{ px}$ because point-sampling at $r=0$ overweights the central pixel relative to the continuous integral; compare at full-sensor pixel pitch ($\sim 6\text{–}10\;\mu\text{m/px}$).
- **`src/pipe/modules/xpass/`** (BSD-2-Clause) — 41-band (`380–780 nm`) spectral optical filter:
  - Upsamples linear Rec.2020 RGB via `data/spectra-em.lut`, multiplies by a smooth filter transmittance curve, applies optional D65 luminance filter-factor compensation (`comp`), and integrates back via CIE 1931 CMFs.
  - Presets: `ortho 580nm`, `ortho 550nm`, `hoya x0`, `hoya x1`, `hoya y2`, `hoya ya3`, `hoya r1`, `blue #47`, `sodium notch`, plus `custom` (`bandpass`, `shortpass`, `longpass`, `notch` with `lo nm`, `hi nm`, `lo roll`, `hi roll`, `floor`, `strength`, `comp`).
- **`src/pipe/modules/crt/`** (BSD-2-Clause) — pure RGB CRT display monitor & faceplate emulation (no composite/VHS signal artifacts—keep those in `ntsc`):
  - `amp.comp` performs equal-bandwidth horizontal `rgb bw` rolloff and 5-tap vertical scanline prefiltering on high-res inputs; `tube.comp` models `flat` / `cylindrical` / `spherical` geometry, horizontal + vertical beam bloom, corner `defocus` + radial `conv` before the mask, isotropic band-limited black-matrix phosphor masks (`aperture grille` + `damper` wires, brick-staggered `slot mask`, hexagonal circular-dot `shadow mask`), SMPTE-C P22 phosphor primaries, BT.1886 cathode toe, and D65→D93 `tube wp`; `glass.comp` adds emission-weighted 3-tap `dt_api_blur` halation (`hal amt:0` disables so `crt -> diffus` can be chained cleanly).
  - Presets: `pvm trinitron`, `hd bvm 1080`, `consumer tv`, `photographic` (+ `custom`).
- **`src/pipe/modules/ntsc/`** (BSD-2-Clause, inspired by `ntsc-rs`) — 1D per-scanline causal Butterworth biquad NTSC composite & VHS tape emulation on a virtual $4 f_{sc}$ raster (`prep -> comp -> tape -> out`):
  - Preserves crisp vertical scanline detail while simulating causal rightward VHS chroma smear, 4×$f_{sc}$ modulation/demodulation with 2D line `comb` filtering, VCR edge `sharpen`, 1H/2H `v blend`, `edge wv`, bottom `head sw`, bandwidth-matched `y noise`, wide low-frequency pastel `c noise` bands, `c phase` drift, and RF `snow`/comet streaks.
  - Presets: `vhs sp`, `vhs lp`, `vhs ep`, `broadcast`, `s-video` (+ `custom`).

## 5. VKDT Development Gotchas
- **`dt_token_t` length**: Module, kernel, connector, and parameter names must be **≤ 8 ASCII characters**.
- **`dt_api_blur` conventions**:
  - The radius argument is **`2.0f * sigma_px`**, not `sigma_px`.
  - When `nodeid_input == -1` (connecting from a module connector rather than an existing node), `dt_api_blur_sep` and `dt_api_blur_sub` do **not** call `dt_connector_copy`. Always pass `&id_blur_in` and call `dt_connector_copy(graph, module, 0, id_blur_in, 0)` when `dt_cid_unset(graph->node[id_blur_in].connector[0].associated)`.
- **Preserving `f32` vs `f16` on custom nodes**: Passing `"rgba", "f16"` to `dt_node_add` for `"output"` and then copying `module->connector[0].chan` / `.format` onto the output node connector preserves `f32` in `i-pfm -> ... -> o-pfm` test pipelines while keeping `f16` in normal RAW graphs.
- **`filmsim` auto-WB gotcha**: `param:filmsim:01:filter c:-1` triggers `filmsim_apply_wb_auto()` in `commit_params()`, which overwrites **`ev paper`** as well as `filter c/m/y` from `wb.h`. Bake explicit `filter c/m/y` from `src/pipe/modules/filmsim/wb.h` whenever preserving a custom `ev paper`.
- **`o-pfm` linear output**: `vkdt-cli --format o-pfm` inserts `colenc` (sRGB TRC by default). Pass `--colour-prim bt2020 --colour-trc linear` for true linear float32 PFM output.
- **Base CLI graph**: Use `bin/default-darkroom.i-raw` (no `.cfg` extension) as the base darkroom graph. Wire `autoexp:01` (`reset:1`) before `diffus`/`xpass`/`filmsim` for per-frame 18% gray metering in batch CLI exports.
