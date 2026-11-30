// SPDX-License-Identifier: BSD-2-Clause

#include "modules/api.h"
#include "constants.h"
#include <math.h>

typedef struct crt_preset_t
{
  float ntsc;
  float comb;
  float luma_bw;
  float chrm_bw;
  float ringing;
  float rf_noise;
  float jitter;
  float lines;
  float scan_str;
  float beam_blm;
  float conv;
  float curv;
  float gamma;
  int   mask;
  float mask_str;
  float mask_sc;
  float phosphor;
  float black;
  float hal_amt;
  float hal_sz;
  float vignette;
} crt_preset_t;

// Preset indices 1..5 stored at 0..4 (index 0 matches `params` file defaults: pvm trinitron).
static const crt_preset_t crt_presets[5] = {
  // 1: pvm trinitron
  {
    .ntsc = 0.00f, .comb = 0.80f, .luma_bw = 0.95f, .chrm_bw = 0.85f,
    .ringing = 0.05f, .rf_noise = 0.00f, .jitter = 0.00f,
    .lines = 480.0f, .scan_str = 0.65f, .beam_blm = 0.45f,
    .conv = 0.35f, .curv = 0.02f, .gamma = 2.35f,
    .mask = CRT_MASK_APERTURE, .mask_str = 0.45f, .mask_sc = 1.00f,
    .phosphor = 0.45f, .black = 0.002f,
    .hal_amt = 0.35f, .hal_sz = 1.00f, .vignette = 0.15f,
  },
  // 2: hd bvm 1080
  {
    .ntsc = 0.00f, .comb = 0.90f, .luma_bw = 0.98f, .chrm_bw = 0.92f,
    .ringing = 0.02f, .rf_noise = 0.00f, .jitter = 0.00f,
    .lines = 1080.0f, .scan_str = 0.58f, .beam_blm = 0.45f,
    .conv = 0.22f, .curv = 0.00f, .gamma = 2.35f,
    .mask = CRT_MASK_APERTURE, .mask_str = 0.40f, .mask_sc = 0.45f,
    .phosphor = 0.40f, .black = 0.0015f,
    .hal_amt = 0.30f, .hal_sz = 0.90f, .vignette = 0.10f,
  },
  // 3: consumer tv
  {
    .ntsc = 0.65f, .comb = 0.35f, .luma_bw = 0.65f, .chrm_bw = 0.35f,
    .ringing = 0.30f, .rf_noise = 0.06f, .jitter = 0.05f,
    .lines = 320.0f, .scan_str = 0.75f, .beam_blm = 0.65f,
    .conv = 1.10f, .curv = 0.10f, .gamma = 2.45f,
    .mask = CRT_MASK_SLOT, .mask_str = 0.60f, .mask_sc = 1.65f,
    .phosphor = 0.70f, .black = 0.006f,
    .hal_amt = 0.65f, .hal_sz = 1.25f, .vignette = 0.25f,
  },
  // 4: rf / vhs
  {
    .ntsc = 0.95f, .comb = 0.10f, .luma_bw = 0.42f, .chrm_bw = 0.16f,
    .ringing = 0.50f, .rf_noise = 0.25f, .jitter = 0.45f,
    .lines = 240.0f, .scan_str = 0.70f, .beam_blm = 0.80f,
    .conv = 1.60f, .curv = 0.14f, .gamma = 2.50f,
    .mask = CRT_MASK_SHADOW, .mask_str = 0.55f, .mask_sc = 2.20f,
    .phosphor = 0.85f, .black = 0.012f,
    .hal_amt = 0.85f, .hal_sz = 1.50f, .vignette = 0.32f,
  },
  // 5: photographic
  {
    .ntsc = 0.08f, .comb = 0.90f, .luma_bw = 0.92f, .chrm_bw = 0.70f,
    .ringing = 0.10f, .rf_noise = 0.00f, .jitter = 0.00f,
    .lines = 0.0f, .scan_str = 0.00f, .beam_blm = 0.60f,
    .conv = 0.75f, .curv = 0.00f, .gamma = 2.30f,
    .mask = CRT_MASK_NONE, .mask_str = 0.00f, .mask_sc = 1.00f,
    .phosphor = 0.65f, .black = 0.003f,
    .hal_amt = 0.75f, .hal_sz = 1.40f, .vignette = 0.12f,
  },
};

static inline void
crt_set_f(dt_module_t *module, int parid, float val, float defval, int only_if_default)
{
  float *p = (float *)dt_module_param_float(module, parid);
  if(!only_if_default || fabsf(p[0] - defval) < 1e-6f) p[0] = val;
}

static inline void
crt_set_i(dt_module_t *module, int parid, int val, int defval, int only_if_default)
{
  int *p = (int *)dt_module_param_int(module, parid);
  if(!only_if_default || p[0] == defval) p[0] = val;
}

static void
crt_apply_preset(dt_module_t *module, int preset, int only_if_default)
{
  if(preset < 1 || preset >= CRT_NUM_PRESETS) return;
  const crt_preset_t *d = &crt_presets[0];
  const crt_preset_t *p = &crt_presets[preset - 1];
  crt_set_f(module, CRT_P_NTSC,     p->ntsc,     d->ntsc,     only_if_default);
  crt_set_f(module, CRT_P_COMB,     p->comb,     d->comb,     only_if_default);
  crt_set_f(module, CRT_P_LUMA_BW,  p->luma_bw,  d->luma_bw,  only_if_default);
  crt_set_f(module, CRT_P_CHRM_BW,  p->chrm_bw,  d->chrm_bw,  only_if_default);
  crt_set_f(module, CRT_P_RINGING,  p->ringing,  d->ringing,  only_if_default);
  crt_set_f(module, CRT_P_RF_NOISE, p->rf_noise, d->rf_noise, only_if_default);
  crt_set_f(module, CRT_P_JITTER,   p->jitter,   d->jitter,   only_if_default);
  crt_set_f(module, CRT_P_LINES,    p->lines,    d->lines,    only_if_default);
  crt_set_f(module, CRT_P_SCAN_STR, p->scan_str, d->scan_str, only_if_default);
  crt_set_f(module, CRT_P_BEAM_BLM, p->beam_blm, d->beam_blm, only_if_default);
  crt_set_f(module, CRT_P_CONV,     p->conv,     d->conv,     only_if_default);
  crt_set_f(module, CRT_P_CURV,     p->curv,     d->curv,     only_if_default);
  crt_set_f(module, CRT_P_GAMMA,    p->gamma,    d->gamma,    only_if_default);
  crt_set_i(module, CRT_P_MASK,     p->mask,     d->mask,     only_if_default);
  crt_set_f(module, CRT_P_MASK_STR, p->mask_str, d->mask_str, only_if_default);
  crt_set_f(module, CRT_P_MASK_SC,  p->mask_sc,  d->mask_sc,  only_if_default);
  crt_set_f(module, CRT_P_PHOSPHOR, p->phosphor, d->phosphor, only_if_default);
  crt_set_f(module, CRT_P_BLACK,    p->black,    d->black,    only_if_default);
  crt_set_f(module, CRT_P_HAL_AMT,  p->hal_amt,  d->hal_amt,  only_if_default);
  crt_set_f(module, CRT_P_HAL_SZ,   p->hal_sz,   d->hal_sz,   only_if_default);
  crt_set_f(module, CRT_P_VIGNETTE, p->vignette, d->vignette, only_if_default);
}

static inline int
crt_signal_active_vals(float ntsc, float luma_bw, float chrm_bw, float ringing, float rf_noise, float jitter)
{
  return (ntsc > 0.0f) || (luma_bw < 0.999f) || (chrm_bw < 0.999f) ||
         (ringing > 0.0f) || (rf_noise > 0.0f) || (jitter > 0.0f);
}

static inline int
crt_signal_active(dt_module_t *module)
{
  return crt_signal_active_vals(
      dt_module_param_float(module, CRT_P_NTSC)[0],
      dt_module_param_float(module, CRT_P_LUMA_BW)[0],
      dt_module_param_float(module, CRT_P_CHRM_BW)[0],
      dt_module_param_float(module, CRT_P_RINGING)[0],
      dt_module_param_float(module, CRT_P_RF_NOISE)[0],
      dt_module_param_float(module, CRT_P_JITTER)[0]);
}

void
commit_params(
    dt_graph_t  *graph,
    dt_module_t *module)
{
  const int preset = dt_module_param_int(module, CRT_P_PRESET)[0];
  if(preset >= 1 && preset < CRT_NUM_PRESETS)
    crt_apply_preset(module, preset, 1);
}

dt_graph_run_t
check_params(
    dt_module_t *module,
    uint32_t     parid,
    uint32_t     num,
    void        *oldval)
{
  if(parid == CRT_P_PRESET)
  {
    const int o = *(int *)oldval;
    const int n = dt_module_param_int(module, CRT_P_PRESET)[0];
    if(n != o && n >= 1 && n < CRT_NUM_PRESETS)
    {
      crt_apply_preset(module, n, 0);
      return s_graph_run_all;
    }
    return s_graph_run_record_cmd_buf;
  }

  if(parid == CRT_P_TABS)
    return s_graph_run_record_cmd_buf;

  const int was_signal = crt_signal_active_vals(
      parid == CRT_P_NTSC     ? *(float *)oldval : dt_module_param_float(module, CRT_P_NTSC)[0],
      parid == CRT_P_LUMA_BW  ? *(float *)oldval : dt_module_param_float(module, CRT_P_LUMA_BW)[0],
      parid == CRT_P_CHRM_BW  ? *(float *)oldval : dt_module_param_float(module, CRT_P_CHRM_BW)[0],
      parid == CRT_P_RINGING  ? *(float *)oldval : dt_module_param_float(module, CRT_P_RINGING)[0],
      parid == CRT_P_RF_NOISE ? *(float *)oldval : dt_module_param_float(module, CRT_P_RF_NOISE)[0],
      parid == CRT_P_JITTER   ? *(float *)oldval : dt_module_param_float(module, CRT_P_JITTER)[0]);

  if(parid >= CRT_P_NTSC)
  {
    int *preset = (int *)dt_module_param_int(module, CRT_P_PRESET);
    if(*preset != CRT_PRESET_CUSTOM)
      *preset = CRT_PRESET_CUSTOM;
  }

  if(parid == CRT_P_STRENGTH)
  {
    const float o = *(float *)oldval;
    const float n = dt_module_param_float(module, CRT_P_STRENGTH)[0];
    if((o <= 0.0f) != (n <= 0.0f)) return s_graph_run_all;
    return s_graph_run_record_cmd_buf;
  }

  if(parid == CRT_P_HAL_AMT)
  {
    const float o = *(float *)oldval;
    const float n = dt_module_param_float(module, CRT_P_HAL_AMT)[0];
    if((o <= 0.0f) != (n <= 0.0f)) return s_graph_run_all;
    return s_graph_run_record_cmd_buf;
  }

  if(parid == CRT_P_HAL_SZ)
  {
    const float hal_amt = dt_module_param_float(module, CRT_P_HAL_AMT)[0];
    if(hal_amt > 0.0f) return s_graph_run_all;
    return s_graph_run_record_cmd_buf;
  }

  if(was_signal != crt_signal_active(module))
    return s_graph_run_all;

  return s_graph_run_record_cmd_buf;
}

void
create_nodes(
    dt_graph_t  *graph,
    dt_module_t *module)
{
  const int preset = dt_module_param_int(module, CRT_P_PRESET)[0];
  if(preset >= 1 && preset < CRT_NUM_PRESETS)
    crt_apply_preset(module, preset, 1);

  const float strength = dt_module_param_float(module, CRT_P_STRENGTH)[0];
  if(strength <= 0.0f)
  {
    dt_connector_bypass(graph, module, 0, 1);
    return;
  }

  const int   use_signal = crt_signal_active(module);
  const float hal_amt    = dt_module_param_float(module, CRT_P_HAL_AMT)[0];
  const float hal_sz     = fmaxf(dt_module_param_float(module, CRT_P_HAL_SZ)[0], 0.05f);
  const int   use_glass  = hal_amt > 0.0f;

  const dt_token_t in_chan = module->connector[0].chan;
  const dt_token_t in_fmt  = module->connector[0].format;
  const uint32_t   wd      = module->connector[0].roi.wd;
  const uint32_t   ht      = module->connector[0].roi.ht;

  int id_sig_out = -1;
  if(use_signal)
  {
    const int id_enc = dt_node_add(graph, module, "crt", "encode", wd, ht, 1, 0, 0, 2,
        "input", "read",  "*",    "*",   dt_no_roi,
        "enc",   "write", "rgba", "f16", &module->connector[1].roi);
    dt_connector_copy(graph, module, 0, id_enc, 0);

    const int id_dec = dt_node_add(graph, module, "crt", "decode", wd, ht, 1, 0, 0, 2,
        "enc", "read",  "*",    "*",   dt_no_roi,
        "sig", "write", "rgba", "f16", &module->connector[1].roi);
    CONN(dt_node_connect(graph, id_enc, 1, id_dec, 0));
    id_sig_out = id_dec;
  }

  const int id_tube = dt_node_add(graph, module, "crt", "tube", wd, ht, 1, 0, 0, 2,
      "input",  "read",  "*",    "*",   dt_no_roi,
      "output", "write", "rgba", "f16", &module->connector[1].roi);
  if(use_signal)
    CONN(dt_node_connect(graph, id_sig_out, 1, id_tube, 0));
  else
    dt_connector_copy(graph, module, 0, id_tube, 0);

  if(!use_glass)
  {
    graph->node[id_tube].connector[1].chan   = in_chan;
    graph->node[id_tube].connector[1].format = in_fmt;
    dt_connector_copy(graph, module, 1, id_tube, 1);
    return;
  }

  const int id_glass = dt_node_add(graph, module, "crt", "glass", wd, ht, 1, 0, 0, 5,
      "tube",   "read",  "*",    "*",   dt_no_roi,
      "output", "write", "rgba", "f16", &module->connector[1].roi,
      "b0",     "read",  "*",    "*",   dt_no_roi,
      "b1",     "read",  "*",    "*",   dt_no_roi,
      "b2",     "read",  "*",    "*",   dt_no_roi);

  graph->node[id_glass].connector[1].chan   = in_chan;
  graph->node[id_glass].connector[1].format = in_fmt;
  CONN(dt_node_connect(graph, id_tube, 1, id_glass, 0));
  dt_connector_copy(graph, module, 1, id_glass, 1);

  const float sig_frac[3] = {
    CRT_HAL_SIGMA0_FRAC,
    CRT_HAL_SIGMA1_FRAC,
    CRT_HAL_SIGMA2_FRAC,
  };
  const float max_dim = fmaxf((float)MAX(wd, ht), 1.0f);
  for(int k = 0; k < 3; k++)
  {
    const float sigma_px = sig_frac[k] * max_dim * hal_sz;
    if(sigma_px < CRT_SIGMA_NOOP_PX)
      CONN(dt_node_connect(graph, id_tube, 1, id_glass, 2 + k));
    else
    {
      const int id_b = dt_api_blur(graph, module, id_tube, 1, 0, 0, 2.0f * sigma_px);
      CONN(dt_node_connect(graph, id_b, 1, id_glass, 2 + k));
    }
  }
}
