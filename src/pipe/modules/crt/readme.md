# crt: physical RGB CRT monitor, phosphor grille, and glass faceplate emulation

this module models an RGB CRT monitor in scene-referred linear Rec.2020 space:
equal-bandwidth video amplifier + vertical scanline prefiltering, electron-gun
spot bloom and corner magnetic-yoke defocus, cylindrical/spherical/flat tube
geometry, black-matrix phosphor masks with Trinitron damper wires, P22 phosphor
primaries with D65->D93 white-point tuning, and emission-weighted glass
faceplate halation.

for composite NTSC signal artifacts or VHS tape degradation, place the dedicated
`ntsc` module upstream (`ntsc -> crt`). for external optical diffusion, set
`hal amt` to `0` and chain `crt -> diffus` (or `crt -> diffus -> filmsim`).

presets cover four display looks:

* `pvm trinitron` 480-line cylindrical RGB broadcast monitor with black-matrix aperture grille and damper wires
* `hd bvm 1080` flat 1080-line master reference monitor with fine grille and tight convergence
* `consumer tv` spherical slot-mask CRT with softer focus and stronger glass bloom
* `photographic` flat beam bloom, corner defocus and convergence fringing, P22 phosphor tint, and halation without raster lines

## connectors

* `input` linear Rec.2020 RGB input
* `output` linear Rec.2020 RGB output

## parameters

* `preset` built-in CRT display profile (`custom`, `pvm trinitron`, `hd bvm 1080`, `consumer tv`, `photographic`)
* `strength` overall effect intensity (`0.0` bypasses the module)
* `tabs` parameter group selector (`beam`, `mask`, `glass`)
* `lines` virtual vertical raster line count (`0` disables scanline slicing)
* `scan str` scanline gap depth
* `beam blm` brightness-dependent vertical and horizontal electron-beam widening
* `rgb bw` equal-bandwidth horizontal video amplifier cutoff (`1.0` full sharpness)
* `conv` static and corner-radial RGB gun misconvergence
* `defocus` magnetic-yoke corner spot defocus before the phosphor mask
* `gamma` CRT electron-gun EOTF contrast gamma relative to 2.2
* `mask` phosphor mask geometry (`none`, `aperture grille`, `slot mask`, `shadow mask`)
* `mask str` black-matrix phosphor mask modulation depth
* `mask sc` phosphor triad pitch multiplier (independent of `lines`)
* `damper` Trinitron horizontal tension-wire shadow intensity at 1/3 and 2/3 height
* `phosphor` SMPTE-C (RP 145) P22 phosphor primary tint mix
* `tube wp` white point blend from D65 (`0.0`) toward Trinitron D93 (`1.0`)
* `black` BT.1886 cathode toe and ambient room glass reflection floor
* `geom` tube curvature model (`flat`, `cylindrical`, `spherical`)
* `curv` screen curvature depth and rounded glass bezel cornering
* `hal amt` built-in 3-tap emission-weighted glass faceplate bloom and TIR halation (`0` disables)
* `hal sz` spatial scale multiplier for the glass halation taps
* `vignette` radial light falloff toward the tube edges

## licence

this module is licensed under the BSD-2-Clause licence (`LICENCE.bsd2`).

## references

* SMPTE-C (RP 145) P22 phosphor chromaticities, ITU-R BT.1886 EOTF black toe,
  and CIE D65 to D93 chromatic adaptation.
