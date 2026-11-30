// SPDX-License-Identifier: BSD-2-Clause

#ifndef CRT_CONSTANTS_H
#define CRT_CONSTANTS_H

#define CRT_PRESET_CUSTOM 0
#define CRT_PRESET_PVM    1
#define CRT_PRESET_BVM    2
#define CRT_PRESET_TV     3
#define CRT_PRESET_VHS    4
#define CRT_PRESET_PHOTO  5
#define CRT_NUM_PRESETS   6

#define CRT_MASK_NONE     0
#define CRT_MASK_APERTURE 1
#define CRT_MASK_SLOT     2
#define CRT_MASK_SHADOW   3

#define CRT_HAL_SIGMA0_FRAC 0.0022f
#define CRT_HAL_SIGMA1_FRAC 0.0105f
#define CRT_HAL_SIGMA2_FRAC 0.0420f
#define CRT_SIGMA_NOOP_PX   (1.0f / 3.0f)

#define CRT_P_PRESET   0
#define CRT_P_STRENGTH 1
#define CRT_P_TABS     2
#define CRT_P_NTSC     3
#define CRT_P_COMB     4
#define CRT_P_LUMA_BW  5
#define CRT_P_CHRM_BW  6
#define CRT_P_RINGING  7
#define CRT_P_RF_NOISE 8
#define CRT_P_JITTER   9
#define CRT_P_LINES    10
#define CRT_P_SCAN_STR 11
#define CRT_P_BEAM_BLM 12
#define CRT_P_CONV     13
#define CRT_P_CURV     14
#define CRT_P_GAMMA    15
#define CRT_P_MASK     16
#define CRT_P_MASK_STR 17
#define CRT_P_MASK_SC  18
#define CRT_P_PHOSPHOR 19
#define CRT_P_BLACK    20
#define CRT_P_HAL_AMT  21
#define CRT_P_HAL_SZ   22
#define CRT_P_VIGNETTE 23

#endif
