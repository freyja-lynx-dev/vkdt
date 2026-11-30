// SPDX-License-Identifier: BSD-2-Clause
// Signal pipeline and VHS artifact design inspired by ntsc-rs by valadaptive
// (https://github.com/valadaptive/ntsc-rs, https://ntsc.rs/).

#include "modules/api.h"
#include "constants.h"
#include <math.h>

typedef struct ntsc_preset_t
{
  float comp;
  float comb;
  float luma_mhz;
  float chrm_mhz;
  float ringing;
  float lines;
  float sharpen;
  float v_blend;
  float edge_wv;
  float head_sw;
  float chrm_sat;
  float y_noise;
  float c_noise;
  float c_phase;
  float snow;
} ntsc_preset_t;

// Preset indices 1..5 stored at 0..4 (index 0 matches `params` file defaults: vhs sp).
static const ntsc_preset_t ntsc_presets[5] = {
  // 1: vhs sp
  {
    .comp = 0.65f, .comb = 0.45f, .luma_mhz = 2.50f, .chrm_mhz = 0.48f,
    .ringing = 0.25f, .lines = 480.0f,
    .sharpen = 0.55f, .v_blend = 0.50f, .edge_wv = 0.15f, .head_sw = 0.35f, .chrm_sat = 1.00f,
    .y_noise = 0.12f, .c_noise = 0.25f, .c_phase = 0.15f, .snow = 0.10f,
  },
  // 2: vhs lp
  {
    .comp = 0.80f, .comb = 0.30f, .luma_mhz = 1.90f, .chrm_mhz = 0.34f,
    .ringing = 0.40f, .lines = 480.0f,
    .sharpen = 0.80f, .v_blend = 0.72f, .edge_wv = 0.35f, .head_sw = 0.55f, .chrm_sat = 1.05f,
    .y_noise = 0.24f, .c_noise = 0.45f, .c_phase = 0.30f, .snow = 0.25f,
  },
  // 3: vhs ep
  {
    .comp = 0.92f, .comb = 0.15f, .luma_mhz = 1.35f, .chrm_mhz = 0.23f,
    .ringing = 0.55f, .lines = 480.0f,
    .sharpen = 1.05f, .v_blend = 0.90f, .edge_wv = 0.60f, .head_sw = 0.80f, .chrm_sat = 1.10f,
    .y_noise = 0.38f, .c_noise = 0.70f, .c_phase = 0.48f, .snow = 0.48f,
  },
  // 4: broadcast
  {
    .comp = 0.95f, .comb = 0.20f, .luma_mhz = 3.80f, .chrm_mhz = 1.15f,
    .ringing = 0.15f, .lines = 480.0f,
    .sharpen = 0.10f, .v_blend = 0.00f, .edge_wv = 0.05f, .head_sw = 0.00f, .chrm_sat = 1.00f,
    .y_noise = 0.10f, .c_noise = 0.10f, .c_phase = 0.05f, .snow = 0.18f,
  },
  // 5: s-video
  {
    .comp = 0.00f, .comb = 0.85f, .luma_mhz = 3.20f, .chrm_mhz = 0.85f,
    .ringing = 0.10f, .lines = 480.0f,
    .sharpen = 0.25f, .v_blend = 0.15f, .edge_wv = 0.00f, .head_sw = 0.00f, .chrm_sat = 1.02f,
    .y_noise = 0.04f, .c_noise = 0.06f, .c_phase = 0.03f, .snow = 0.00f,
  },
};

static inline void
ntsc_set_f(dt_module_t *module, int parid, float val, float defval, int only_if_default)
{
  float *p = (float *)dt_module_param_float(module, parid);
  if(!only_if_default || fabsf(p[0] - defval) < 1e-6f) p[0] = val;
}

static void
ntsc_apply_preset(dt_module_t *module, int preset, int only_if_default)
{
  if(preset < 1 || preset >= NTSC_NUM_PRESETS) return;
  const ntsc_preset_t *d = &ntsc_presets[0];
  const ntsc_preset_t *p = &ntsc_presets[preset - 1];
  ntsc_set_f(module, NTSC_P_COMP,     p->comp,     d->comp,     only_if_default);
  ntsc_set_f(module, NTSC_P_COMB,     p->comb,     d->comb,     only_if_default);
  ntsc_set_f(module, NTSC_P_LUMA_MHZ, p->luma_mhz, d->luma_mhz, only_if_default);
  ntsc_set_f(module, NTSC_P_CHRM_MHZ, p->chrm_mhz, d->chrm_mhz, only_if_default);
  ntsc_set_f(module, NTSC_P_RINGING,  p->ringing,  d->ringing,  only_if_default);
  ntsc_set_f(module, NTSC_P_LINES,    p->lines,    d->lines,    only_if_default);
  ntsc_set_f(module, NTSC_P_SHARPEN,  p->sharpen,  d->sharpen,  only_if_default);
  ntsc_set_f(module, NTSC_P_V_BLEND,  p->v_blend,  d->v_blend,  only_if_default);
  ntsc_set_f(module, NTSC_P_EDGE_WV,  p->edge_wv,  d->edge_wv,  only_if_default);
  ntsc_set_f(module, NTSC_P_HEAD_SW,  p->head_sw,  d->head_sw,  only_if_default);
  ntsc_set_f(module, NTSC_P_CHRM_SAT, p->chrm_sat, d->chrm_sat, only_if_default);
  ntsc_set_f(module, NTSC_P_Y_NOISE,  p->y_noise,  d->y_noise,  only_if_default);
  ntsc_set_f(module, NTSC_P_C_NOISE,  p->c_noise,  d->c_noise,  only_if_default);
  ntsc_set_f(module, NTSC_P_C_PHASE,  p->c_phase,  d->c_phase,  only_if_default);
  ntsc_set_f(module, NTSC_P_SNOW,     p->snow,     d->snow,     only_if_default);
}

void
commit_params(
    dt_graph_t  *graph,
    dt_module_t *module)
{
  const int preset = dt_module_param_int(module, NTSC_P_PRESET)[0];
  if(preset >= 1 && preset < NTSC_NUM_PRESETS)
    ntsc_apply_preset(module, preset, 1);
}

dt_graph_run_t
check_params(
    dt_module_t *module,
    uint32_t     parid,
    uint32_t     num,
    void        *oldval)
{
  if(parid == NTSC_P_PRESET)
  {
    const int   o         = *(int *)oldval;
    const int   n         = dt_module_param_int(module, NTSC_P_PRESET)[0];
    const float old_lines = dt_module_param_float(module, NTSC_P_LINES)[0];
    if(n != o && n >= 1 && n < NTSC_NUM_PRESETS)
    {
      ntsc_apply_preset(module, n, 0);
      if(fabsf(dt_module_param_float(module, NTSC_P_LINES)[0] - old_lines) > 0.5f)
        return s_graph_run_all;
      return s_graph_run_record_cmd_buf;
    }
    return s_graph_run_record_cmd_buf;
  }

  if(parid == NTSC_P_TABS)
    return s_graph_run_record_cmd_buf;

  if(parid >= NTSC_P_COMP && parid != NTSC_P_SEED)
  {
    int *preset = (int *)dt_module_param_int(module, NTSC_P_PRESET);
    if(*preset != NTSC_PRESET_CUSTOM)
      *preset = NTSC_PRESET_CUSTOM;
  }

  if(parid == NTSC_P_STRENGTH)
  {
    const float o = *(float *)oldval;
    const float n = dt_module_param_float(module, NTSC_P_STRENGTH)[0];
    if((o <= 0.0f) != (n <= 0.0f)) return s_graph_run_all;
    return s_graph_run_record_cmd_buf;
  }

  if(parid == NTSC_P_LINES)
  {
    const uint32_t old_nht = (uint32_t)CLAMP(lroundf(*(float *)oldval), 240, 576);
    const uint32_t new_nht = (uint32_t)CLAMP(lroundf(dt_module_param_float(module, NTSC_P_LINES)[0]), 240, 576);
    if(old_nht != new_nht) return s_graph_run_all;
    return s_graph_run_record_cmd_buf;
  }

  return s_graph_run_record_cmd_buf;
}

void
create_nodes(
    dt_graph_t  *graph,
    dt_module_t *module)
{
  const int preset = dt_module_param_int(module, NTSC_P_PRESET)[0];
  if(preset >= 1 && preset < NTSC_NUM_PRESETS)
    ntsc_apply_preset(module, preset, 1);

  const float strength = dt_module_param_float(module, NTSC_P_STRENGTH)[0];
  if(strength <= 0.0f)
  {
    dt_connector_bypass(graph, module, 0, 1);
    return;
  }

  const uint32_t wd     = module->connector[0].roi.wd;
  const uint32_t ht     = module->connector[0].roi.ht;
  const float    aspect = (float)wd / fmaxf((float)ht, 1.0f);
  const float    lines  = dt_module_param_float(module, NTSC_P_LINES)[0];

  const uint32_t nht = (uint32_t)CLAMP(lroundf(lines), 240, 576);
  uint32_t       nwd = (uint32_t)CLAMP(lroundf((float)nht * aspect * 1.18f), 384, 1024);
  nwd = (nwd + 3u) & ~3u; // align to 4 * f_sc subcarrier samples

  dt_roi_t roi_ntsc = (dt_roi_t){
    .full_wd = nwd, .full_ht = nht,
    .wd = nwd, .ht = nht,
  };

  const int id_prep = dt_node_add(graph, module, "ntsc", "prep", nwd, nht, 1, 0, 0, 2,
      "input", "read",  "*",    "*",   dt_no_roi,
      "yiq0",  "write", "rgba", "f32", &roi_ntsc);
  dt_connector_copy(graph, module, 0, id_prep, 0);

  // 1D per-scanline causal IIR passes: one invocation per virtual scanline y in [0, nht).
  const int id_comp = dt_node_add(graph, module, "ntsc", "comp", 1, nht, 1, 0, 0, 2,
      "yiq0", "read",  "*",    "*",   dt_no_roi,
      "comp", "write", "rgba", "f32", &roi_ntsc);
  CONN(dt_node_connect(graph, id_prep, 1, id_comp, 0));

  const int id_tape = dt_node_add(graph, module, "ntsc", "tape", 1, nht, 1, 0, 0, 2,
      "comp", "read",  "*",    "*",   dt_no_roi,
      "sig",  "write", "rgba", "f32", &roi_ntsc);
  CONN(dt_node_connect(graph, id_comp, 1, id_tape, 0));

  const int id_out = dt_node_add(graph, module, "ntsc", "out", wd, ht, 1, 0, 0, 3,
      "input",  "read",  "*",    "*",   dt_no_roi,
      "sig",    "read",  "*",    "*",   dt_no_roi,
      "output", "write", "rgba", "f16", &module->connector[1].roi);
  graph->node[id_out].connector[2].chan   = module->connector[0].chan;
  graph->node[id_out].connector[2].format = module->connector[0].format;

  dt_connector_copy(graph, module, 0, id_out, 0);
  CONN(dt_node_connect(graph, id_tape, 1, id_out, 1));
  dt_connector_copy(graph, module, 1, id_out, 2);
}
