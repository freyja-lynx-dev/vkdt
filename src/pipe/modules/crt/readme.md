# crt: CRT display, NTSC analog signal, and glass faceplate emulation

this module simulates a physical CRT display and optional NTSC/VHS analog
signal path in scene-referred linear Rec.2020 space.

presets cover five looks out of the box:

* `pvm trinitron` sharp RGB broadcast monitor with 480 scanlines, aperture grille, and tight bloom
* `hd bvm 1080` flat 1080-line HD broadcast monitor with fine aperture grille and clean RGB bandwidth
* `consumer tv` curved tube with NTSC composite chroma bleed, ringing, slot mask, and corner convergence drift
* `rf / vhs` heavy analog bandwidth rolloff, tracking jitter, VHS head-switching tear, snow, and dot mask
* `photographic` flat beam bloom, subtle convergence fringing, P22 phosphor colorimetry, and glass halation without raster lines

for thick optical faceplate scattering via external diffusion, set `hal amt` to `0`
and wire `crt -> diffus` (or `crt -> diffus -> filmsim` to capture a CRT through film).

## connectors

* `input` linear Rec.2020 RGB input
* `output` linear Rec.2020 RGB output

## parameters

* `preset` built-in CRT profile (`custom`, `pvm trinitron`, `hd bvm 1080`, `consumer tv`, `rf / vhs`, `photographic`)
* `strength` overall effect intensity (`0.0` bypasses the module)
* `tabs` parameter group selector (`signal`, `beam`, `mask`, `glass`)
* `ntsc` NTSC composite subcarrier cross-luma and cross-color modulation mix
* `comb` 2D line comb filter quality for separating luma and chrominance
* `luma bw` horizontal analog luminance bandwidth (`1.0` full, lower softens horizontal edges)
* `chrm bw` horizontal analog chroma bandwidth with rightward VHS lag/smear
* `ringing` causal left-to-right analog filter overshoot after sharp horizontal edges
* `rf noise` virtual-grid RF snow and horizontal dropout streaks
* `jitter` horizontal scanline sync wobble and bottom-edge VHS head-switching tear
* `lines` virtual vertical raster line count (`0` disables scanlines for continuous photographic mode)
* `scan str` scanline gap depth
* `beam blm` brightness-dependent vertical electron beam widening in highlights
* `conv` static and corner-radial RGB gun misconvergence
* `curv` CRT tube barrel curvature and rounded glass bezel
* `gamma` CRT electron-gun EOTF contrast gamma relative to 2.2
* `mask` phosphor mask geometry (`none`, `aperture grille`, `slot mask`, `shadow mask`)
* `mask str` phosphor triad mask modulation strength
* `mask sc` phosphor triad scale multiplier (independent of `lines`; `1.0` matches 480-line pitch, lower gives finer HD grilles, higher gives chunky macro triads)
* `phosphor` P22 / SMPTE-C phosphor primary tint mix
* `black` ambient room reflection lifted into the CRT faceplate black floor
* `hal amt` built-in 3-tap glass faceplate phosphor bloom and TIR halation (`0` disables)
* `hal sz` spatial scale multiplier for the glass halation taps
* `vignette` edge light falloff across the curved tube faceplate

## licence

this module is licensed under the BSD-2-Clause licence (`LICENCE.bsd2`).

## references

* SMPTE-170M composite NTSC YIQ colour space and SMPTE-C (RP 145) P22 CRT
  phosphor chromaticities.
* analog composite signal and head-switching stage concepts informed by
  [ntsc-rs](https://github.com/valadaptive/ntsc-rs) by `valadaptive`.
