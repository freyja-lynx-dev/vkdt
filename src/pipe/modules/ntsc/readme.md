# ntsc: analog NTSC composite and VHS tape signal emulation

this module implements 1D causal per-scanline NTSC signal processing and VHS
magnetic tape degradation on a virtual NTSC raster (`~480` scanlines at
4x color subcarrier sample rate) in scene-referred linear Rec.2020 space.

unlike symmetric 2D blurs, analog video and VHS keep full vertical scanline
crispness while applying causal left-to-right bandwidth limiting, chroma smear,
VCR edge peaking, 1H vertical chroma delay-line bleeding, wide horizontal noise
bands, RF comet dropouts, edge wave, and bottom head-switching tear.

presets cover common signal paths:

* `vhs sp` standard-play consumer VCR (noticeable chroma smear, subtle noise, crisp vertical lines)
* `vhs lp` long-play VCR (tighter bandwidth, stronger sharpening, tracking wave, more snow)
* `vhs ep` extended-play tape (heavy chroma smear, noisy pastel bands, head-switching tear, comets)
* `broadcast` sharp NTSC composite over the air (cross-color rainbowing and mild RF snow)
* `s-video` clean separated Y/C consumer tape without composite dot crawl

pair `ntsc -> crt` to view tape playback on a Trinitron or consumer TV, or
`ntsc -> crt -> diffus -> filmsim` to photograph a VHS CRT on film.

## connectors

* `input` linear Rec.2020 RGB input
* `output` linear Rec.2020 RGB output

## parameters

* `preset` built-in signal profile (`custom`, `vhs sp`, `vhs lp`, `vhs ep`, `broadcast`, `s-video`)
* `strength` wet/dry mix with bypassed original (`0.0` bypasses the module)
* `tabs` parameter group selector (`signal`, `vhs`, `noise`)
* `comp` composite modulation mix driving NTSC cross-luma and cross-color artifacts
* `comb` 2D line comb filter efficiency separating luminance and chrominance
* `luma mhz` horizontal luminance cutoff frequency in MHz
* `chrm mhz` horizontal chrominance cutoff frequency in MHz (causes rightward VHS chroma smear)
* `ringing` resonant analog filter overshoot trailing sharp horizontal edges
* `lines` virtual NTSC scanline count (`240` to `576`)
* `sharpen` VCR hardware high-frequency edge peaking (bright/dark edge halos)
* `v blend` 1H vertical chroma delay-line blending across adjacent scanlines
* `edge wv` horizontal scanline tracking wobble along vertical edges
* `head sw` bottom-of-frame helical-scan VCR head-switching tear and static
* `chrm sat` chrominance gain multiplier prior to modulation
* `y noise` bandwidth-matched horizontal luminance tape hiss
* `c noise` low-frequency horizontal pastel chroma noise bands
* `c phase` random horizontal chroma phase drift along each scanline
* `snow` RF static spikes and causal horizontal white/dark dropout comet streaks
* `seed` deterministic pseudo-random noise seed

## licence

this module is licensed under the BSD-2-Clause licence (`LICENCE.bsd2`).

## acknowledgements

* signal-processing pipeline structure, VHS tape speed profiles, chroma
  vertical blending, VCR edge sharpening, edge wave, and head-switching
  concepts are inspired by [ntsc-rs](https://github.com/valadaptive/ntsc-rs)
  ([ntsc.rs](https://ntsc.rs/)) by `valadaptive` (core `ntscrs` library
  licensed MIT / ISC / Apache-2.0). all C and GLSL compute shader code here
  is an independent GPU implementation for `vkdt`.
* SMPTE-170M YIQ colour space and 4x colour-subcarrier (`14.31818 MHz`)
  quadrature modulation conventions.
