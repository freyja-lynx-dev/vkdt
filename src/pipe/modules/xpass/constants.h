// SPDX-License-Identifier: BSD-2-Clause
// Shared C/GLSL constants for spectral optical bandpass/shortpass/longpass/notch filter.
#define XPASS_NUM_BANDS  41
#define XPASS_NUM_GROUPS 11
// 3 * vec4[11] = 132 floats (fac_x, fac_y, fac_z)
#define XPASS_PREP_FLOATS (4 * 3 * XPASS_NUM_GROUPS)
