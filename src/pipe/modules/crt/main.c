// SPDX-License-Identifier: BSD-2-Clause

#include "modules/api.h"
#include "constants.h"
#include <math.h>

typedef struct crt_preset_t
{
  float lines;
  float scan_str;
  float beam_blm;
  float rgb_bw;
  float conv;
  float defocus;
  float gamma;
  int   mask;
  float mask_str;
  float mask_sc;
  float damper;
  float phosphor;
  float tube_wp;
  float black;
  int   geom;
  float curv;
  float hal_amt;
  float hal_sz;
  float vignette;
} crt_preset_t;

// Preset indices 1..4 stored at 0..3 (index 0 matches `params` file defaults: pvm trinitron).
static const crt_preset_t crt_presets[4] = {
  // 1: pvm trinitron (480-line cylindrical aperture-grille RGB monitor)
  {
    .lines = 480.0f, .scan_str = 0.68f, .beam_blm = 0.50f, .rgb_bw = 0.90f,
    .conv = 0.30f, .defocus = 0.20f, .gamma = 2.38f,
    .mask = CRT_MASK_APERTURE, .mask_str = 0.50f, .mask_sc = 1.00f, .damper = 0.25f,
    .phosphor = 0.50f, .tube_wp = 0.20f, .black = 0.002f,
    .geom = CRT_GEOM_CYL, .curv = 0.06f, .hal_amt = 0.38f, .hal_sz = 1.00f, .vignette = 0.15f,
  },
  // 2: hd bvm 1080 (flat 1080-line master broadcast monitor)
  {
    .lines = 1080.0f, .scan_str = 0.58f, .beam_blm = 0.45f, .rgb_bw = 0.98f,
    .conv = 0.18f, .defocus = 0.10f, .gamma = 2.35f,
    .mask = CRT_MASK_APERTURE, .mask_str = 0.45f, .mask_sc = 0.45f, .damper = 0.15f,
    .phosphor = 0.45f, .tube_wp = 0.05f, .black = 0.0015f,
    .geom = CRT_GEOM_FLAT, .curv = 0.00f, .hal_amt = 0.30f, .hal_sz = 0.90f, .vignette = 0.10f,
  },
  // 3: consumer tv (spherical slot-mask tube)
  {
    .lines = 320.0f, .scan_str = 0.75f, .beam_blm = 0.65f, .rgb_bw = 0.68f,
    .conv = 1.05f, .defocus = 0.45f, .gamma = 2.45f,
    .mask = CRT_MASK_SLOT, .mask_str = 0.62f, .mask_sc = 1.65f, .damper = 0.00f,
    .phosphor = 0.75f, .tube_wp = 0.40f, .black = 0.005f,
    .geom = CRT_GEOM_SPHERE, .curv = 0.12f, .hal_amt = 0.62f, .hal_sz = 1.25f, .vignette = 0.25f,
  },
  // 4: photographic (flat, scanline/mask-free beam bloom, radial convergence, glass glow)
  {
    .lines = 0.0f, .scan_str = 0.00f, .beam_blm = 0.65f, .rgb_bw = 0.92f,
    .conv = 0.70f, .defocus = 0.35f, .gamma = 2.30f,
    .mask = CRT_MASK_NONE, .mask_str = 0.00f, .mask_sc = 1.00f, .damper = 0.00f,
    .phosphor = 0.65f, .tube_wp = 0.15f, .black = 0.003f,
    .geom = CRT_GEOM_FLAT, .curv = 0.00f, .hal_amt = 0.75f, .hal_sz = 1.40f, .vignette = 0.12f,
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
  crt_set_f(module, CRT_P_LINES,    p->lines,    d->lines,    only_if_default);
  crt_set_f(module, CRT_P_SCAN_STR, p->scan_str, d->scan_str, only_if_default);
  crt_set_f(module, CRT_P_BEAM_BLM, p->beam_blm, d->beam_blm, only_if_default);
  crt_set_f(module, CRT_P_RGB_BW,   p->rgb_bw,   d->rgb_bw,   only_if_default);
  crt_set_f(module, CRT_P_CONV,     p->conv,     d->conv,     only_if_default);
  crt_set_f(module, CRT_P_DEFOCUS,  p->defocus,  d->defocus,  only_if_default);
  crt_set_f(module, CRT_P_GAMMA,    p->gamma,    d->gamma,    only_if_default);
  crt_set_i(module, CRT_P_MASK,     p->mask,     d->mask,     only_if_default);
  crt_set_f(module, CRT_P_MASK_STR, p->mask_str, d->mask_str, only_if_default);
  crt_set_f(module, CRT_P_MASK_SC,  p->mask_sc,  d->mask_sc,  only_if_default);
  crt_set_f(module, CRT_P_DAMPER,   p->damper,   d->damper,   only_if_default);
  crt_set_f(module, CRT_P_PHOSPHOR, p->phosphor, d->phosphor, only_if_default);
  crt_set_f(module, CRT_P_TUBE_WP,  p->tube_wp,  d->tube_wp,  only_if_default);
  crt_set_f(module, CRT_P_BLACK,    p->black,    d->black,    only_if_default);
  crt_set_i(module, CRT_P_GEOM,     p->geom,     d->geom,     only_if_default);
  crt_set_f(module, CRT_P_CURV,     p->curv,     d->curv,     only_if_default);
  crt_set_f(module, CRT_P_HAL_AMT,  p->hal_amt,  d->hal_amt,  only_if_default);
  crt_set_f(module, CRT_P_HAL_SZ,   p->hal_sz,   d->hal_sz,   only_if_default);
  crt_set_f(module, CRT_P_VIGNETTE, p->vignette, d->vignette, only_if_default);
}

static inline int
crt_amp_active_vals(float rgb_bw, float lines, float scan_str, uint32_t ht)
{
  const int need_prefilter = (lines >= 60.0f) && (scan_str > 0.0001f) && ((float)ht > lines * 1.35f);
  return (rgb_bw < 0.999f) || need_prefilter;
}

static inline int
crt_amp_active(dt_module_t *module)
{
  return crt_amp_active_vals(
      dt_module_param_float(module, CRT_P_RGB_BW)[0],
      dt_module_param_float(module, CRT_P_LINES)[0],
      dt_module_param_float(module, CRT_P_SCAN_STR)[0],
      module->connector[0].roi.ht);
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

  const uint32_t ht = module->connector[0].roi.ht;
  const int was_amp = crt_amp_active_vals(
      parid == CRT_P_RGB_BW   ? *(float *)oldval : dt_module_param_float(module, CRT_P_RGB_BW)[0],
      parid == CRT_P_LINES    ? *(float *)oldval : dt_module_param_float(module, CRT_P_LINES)[0],
      parid == CRT_P_SCAN_STR ? *(float *)oldval : dt_module_param_float(module, CRT_P_SCAN_STR)[0],
      ht);

  if(parid >= CRT_P_LINES)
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

  if(was_amp != crt_amp_active(module))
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

  const int   use_amp   = crt_amp_active(module);
  const float hal_amt   = dt_module_param_float(module, CRT_P_HAL_AMT)[0];
  const float hal_sz    = fmaxf(dt_module_param_float(module, CRT_P_HAL_SZ)[0], 0.05f);
  const int   use_glass = hal_amt > 0.0f;

  const dt_token_t in_chan = module->connector[0].chan;
  const dt_token_t in_fmt  = module->connector[0].format;
  const uint32_t   wd      = module->connector[0].roi.wd;
  const uint32_t   ht      = module->connector[0].roi.ht;

  int id_amp = -1;
  if(use_amp)
  {
    id_amp = dt_node_add(graph, module, "crt", "amp", wd, ht, 1, 0, 0, 2,
        "input", "read",  "*",    "*",   dt_no_roi,
        "amp",   "write", "rgba", "f16", &module->connector[1].roi);
    dt_connector_copy(graph, module, 0, id_amp, 0);
  }

  const int id_tube = dt_node_add(graph, module, "crt", "tube", wd, ht, 1, 0, 0, 2,
      "input",  "read",  "*",    "*",   dt_no_roi,
      "output", "write", "rgba", "f16", &module->connector[1].roi);
  if(use_amp)
    CONN(dt_node_connect(graph, id_amp, 1, id_tube, 0));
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
