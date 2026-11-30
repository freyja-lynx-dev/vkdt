// SPDX-License-Identifier: GPL-3.0-or-later
// Ported from spektrafilm (apply_diffusion_filter_um) by Andrea Volpato
// https://github.com/andreavolpato/spektrafilm (GPL-3.0-or-later)
// Modified 2026: GPU 16-tap Maxwell-Boltzmann Gaussian pyramid port for vkdt.
//
// Shared C/GLSL constants for optical diffusion filter (ported from spektrafilm).
#define DIFFUS_NUM_FAMILIES 4
#define DIFFUS_NUM_TAPS     16
// SSBO size in floats: vec4 meta (p_s, 0, 0, 0) + 16 * vec4 weights = 68 floats
#define DIFFUS_PREP_FLOATS  (4 + 4 * DIFFUS_NUM_TAPS)

// Gaussian bank range multipliers around min/max exponential decay lambdas.
// Analytical Maxwell-Boltzmann projection across 16 log-spaced scales achieves
// ~0.2-0.4% 2D L1 energy error vs the exact 9-exponential radial PSF.
#define DIFFUS_SIGMA_MIN_MULT 0.25f
#define DIFFUS_SIGMA_MAX_MULT 3.50f

// Skip identity blurs smaller than 0.15 px.
#define DIFFUS_SIGMA_NOOP_PX  0.15f
