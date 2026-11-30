// SPDX-License-Identifier: BSD-2-Clause
// Signal pipeline and VHS artifact design inspired by ntsc-rs by valadaptive
// (https://github.com/valadaptive/ntsc-rs, https://ntsc.rs/).

#ifndef NTSC_CONSTANTS_H
#define NTSC_CONSTANTS_H

#define NTSC_PRESET_CUSTOM 0
#define NTSC_PRESET_VHS_SP 1
#define NTSC_PRESET_VHS_LP 2
#define NTSC_PRESET_VHS_EP 3
#define NTSC_PRESET_BCAST  4
#define NTSC_PRESET_SVIDEO 5
#define NTSC_NUM_PRESETS   6

// 4 * f_sc (NTSC color subcarrier = 3.57954545 MHz)
#define NTSC_FS_MHZ 14.3181818f

#define NTSC_P_PRESET   0
#define NTSC_P_STRENGTH 1
#define NTSC_P_TABS     2
#define NTSC_P_COMP     3
#define NTSC_P_COMB     4
#define NTSC_P_LUMA_MHZ 5
#define NTSC_P_CHRM_MHZ 6
#define NTSC_P_RINGING  7
#define NTSC_P_LINES    8
#define NTSC_P_SHARPEN  9
#define NTSC_P_V_BLEND  10
#define NTSC_P_EDGE_WV  11
#define NTSC_P_HEAD_SW  12
#define NTSC_P_CHRM_SAT 13
#define NTSC_P_Y_NOISE  14
#define NTSC_P_C_NOISE  15
#define NTSC_P_C_PHASE  16
#define NTSC_P_SNOW     17
#define NTSC_P_SEED     18

#endif
