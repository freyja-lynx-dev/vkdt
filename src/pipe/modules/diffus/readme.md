# diffus: optical diffusion filter (spektrafilm)

this module implements optical diffusion / mist filter emulation ported from
Andrea Volpato's [spektrafilm](https://github.com/andreavolpato/spektrafilm/),
designed to sit in the scene-referred linear pipeline right before `filmsim`.

it models four filter families (`glimmerglass`, `black pro-mist`, `pro-mist`,
and `cinebloom`) as an energy-conserving blend between unscattered light and
a three-part point spread function (core, colour-tinted halo, and long-reach
bloom), approximated on the GPU via a 16-tap Gaussian pyramid bank.

## connectors

* `input` scene-referred linear RGB input (typically from `colour`)
* `output` diffused scene-referred linear RGB output

## parameters

* `family` filter family preset: glimmerglass, black pro-mist, pro-mist, or cinebloom
* `strength` commercial filter strength in stops (0 disables; 0.125, 0.25, 0.5, 1, 2)
* `scale` spatial multiplier on all PSF radii
* `warmth` additive bias to the halo warmth axis (warm outer rim / cool inner core)
* `core int` relative weight multiplier for the core component
* `core sz` spatial size multiplier for the core component
* `halo int` relative weight multiplier for the halo component
* `halo sz` spatial size multiplier for the halo component
* `blm int` relative weight multiplier for the bloom tail component
* `blm sz` spatial size multiplier for the bloom tail component
* `frame mm` long edge of the image frame in millimetres (35.0 for 35mm full frame)

## licence

this module is licensed under the GNU General Public License v3.0 or later
(`LICENCE.gpl3`), matching upstream
[spektrafilm](https://github.com/andreavolpato/spektrafilm) by Andrea Volpato.

modifications from upstream `apply_diffusion_filter_um` (`src/spektrafilm/model/diffusion.py`):
ported to Vulkan compute shaders for `vkdt` by projecting the 9 exponential PSF
components analytically onto a 16-tap log-spaced Gaussian pyramid bank (`dt_api_blur`)
via the Maxwell-Boltzmann log-sigma kernel density.
