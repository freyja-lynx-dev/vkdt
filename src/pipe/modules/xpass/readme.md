# xpass: spectral optical bandpass and orthochromatic filter

this module applies a physically inspired spectral transmittance filter directly
in wavelength space (`380`–`780` nm) by upsampling scene-referred linear
Rec.2020 RGB via `data/spectra-em.lut`, multiplying by a tunable filter curve
(bandpass, shortpass, longpass, or notch), and integrating back through CIE
1931 color matching functions.

it includes presets for orthochromatic film emulation (`580` nm and `550` nm
shortpass) and classic B&W taking contrast filters (`hoya x0`, `x1`, `y2`,
`ya3`, `r1`, `blue #47`, `sodium notch`), plus a `custom` mode for scientific
bandpass tuning.

## connectors

* `input` scene-referred linear Rec.2020 RGB input (typically after `colour` or `autoexp`)
* `output` spectrally filtered linear Rec.2020 RGB output
* `spectra` wire `data/spectra-em.lut` (emission spectral upsampling table)

## parameters

* `preset` built-in spectral filter presets or `custom` scientific bandpass controls
* `type` filter topology in custom mode: bandpass, shortpass, longpass, or notch
* `lo nm` lower cutoff wavelength in nanometres (`380`–`780` nm)
* `hi nm` upper cutoff wavelength in nanometres (`380`–`780` nm)
* `lo roll` transition rolloff width of the lower edge in nanometres
* `hi roll` transition rolloff width of the upper edge in nanometres
* `floor` minimum out-of-band transmittance leakage (`0.0`–`0.5`)
* `strength` mix between unfiltered input and filtered transmission (`0.0` bypasses)
* `comp` automatic D65 luminance filter-factor exposure compensation (`0.0`–`1.0`)

## licence

this module is licensed under the BSD-2-Clause licence (`LICENCE.bsd2`).

## references

* spectral upsampling reuses `vkdt`'s `data/spectra-em.lut` and `shared/upsample.glsl`
  (Wenzel Jakob and Johannes Hanika, "A Low-Dimensional Function Space for Efficient
  Spectral Upsampling", Eurographics 2019).
* CIE 1931 2-degree standard observer colour matching functions and CIE D65
  standard illuminant data.
