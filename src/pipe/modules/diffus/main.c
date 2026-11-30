// SPDX-License-Identifier: GPL-3.0-or-later
// Ported from spektrafilm (apply_diffusion_filter_um) by Andrea Volpato
// https://github.com/andreavolpato/spektrafilm (GPL-3.0-or-later)
// Modified 2026: GPU 16-tap Maxwell-Boltzmann Gaussian pyramid port for vkdt.

#include "modules/api.h"
#include "constants.h"
#include <math.h>

// Family base decay lambdas in image-plane micrometres (35mm reference).
static const float diffus_core_lam[DIFFUS_NUM_FAMILIES]  = {  10.0f,  16.0f,  14.0f,   20.0f };
static const float diffus_halo_lam[DIFFUS_NUM_FAMILIES]  = {  50.0f,  95.0f, 150.0f,  200.0f };
static const float diffus_bloom_lam[DIFFUS_NUM_FAMILIES] = { 260.0f, 380.0f, 650.0f, 1000.0f };

static inline void
diffus_sigma_range_um(
    int    family,
    float  scale,
    float  core_sz,
    float  halo_sz,
    float  blm_sz,
    float *s_min_um,
    float *s_max_um)
{
  const int f = CLAMP(family, 0, DIFFUS_NUM_FAMILIES - 1);
  const float sc = fmaxf(scale,   1e-6f);
  const float cs = fmaxf(core_sz, 1e-6f);
  const float hs = fmaxf(halo_sz, 1e-6f);
  const float bs = fmaxf(blm_sz,  1e-6f);

  const float c_lo = diffus_core_lam[f]  * cs / 1.5f;
  const float h_lo = diffus_halo_lam[f]  * hs / 2.0f;
  const float b_lo = diffus_bloom_lam[f] * bs / 2.5f;
  const float lam_min = fminf(c_lo, fminf(h_lo, b_lo));

  const float c_hi = diffus_core_lam[f]  * cs * 1.5f;
  const float h_hi = diffus_halo_lam[f]  * hs * 2.0f;
  const float b_hi = diffus_bloom_lam[f] * bs * 2.5f;
  const float lam_max = fmaxf(c_hi, fmaxf(h_hi, b_hi));

  *s_min_um = lam_min * sc * DIFFUS_SIGMA_MIN_MULT;
  *s_max_um = lam_max * sc * DIFFUS_SIGMA_MAX_MULT;
}

dt_graph_run_t
check_params(
    dt_module_t *module,
    uint32_t     parid,
    uint32_t     num,
    void        *oldval)
{
  if(parid == 1) // strength: only zero <-> positive changes graph topology
  {
    const float o = *(float*)oldval;
    const float n = dt_module_param_float(module, 1)[0];
    if((o <= 0.0f) != (n <= 0.0f)) return s_graph_run_all;
    return s_graph_run_record_cmd_buf;
  }
  // family (0), scale (2), core sz (5), halo sz (7), blm sz (9), frame mm (10)
  if(parid == 0 || parid == 2 || parid == 5 || parid == 7 || parid == 9 || parid == 10)
    return s_graph_run_all;
  return s_graph_run_record_cmd_buf;
}

void
create_nodes(
    dt_graph_t  *graph,
    dt_module_t *module)
{
  const int   family   = dt_module_param_int(module, 0)[0];
  const float strength = dt_module_param_float(module, 1)[0];
  const float scale    = dt_module_param_float(module, 2)[0];
  const float core_sz  = dt_module_param_float(module, 5)[0];
  const float halo_sz  = dt_module_param_float(module, 7)[0];
  const float blm_sz   = dt_module_param_float(module, 9)[0];
  const float frame_mm = dt_module_param_float(module, 10)[0];

  if(strength <= 0.0f || scale <= 0.0f)
  {
    dt_connector_bypass(graph, module, 0, 1);
    return;
  }

  const uint32_t wd = module->connector[0].roi.wd;
  const uint32_t ht = module->connector[0].roi.ht;
  const float pixel_size_um = (fmaxf(frame_mm, 1.0f) * 1000.0f) / fmaxf((float)MAX(wd, ht), 1.0f);

  float s_min_um = 1.0f, s_max_um = 1.0f;
  diffus_sigma_range_um(family, scale, core_sz, halo_sz, blm_sz, &s_min_um, &s_max_um);
  const float ratio = s_max_um / fmaxf(s_min_um, 1e-6f);

  dt_roi_t roi_prep = (dt_roi_t){
    .full_wd = DIFFUS_PREP_FLOATS, .full_ht = 1,
    .wd = DIFFUS_PREP_FLOATS, .ht = 1,
  };
  const int id_setup = dt_node_add(graph, module, "diffus", "setup", 1, 1, 1, 0, 0, 1,
      "prep", "write", "ssbo", "f32", &roi_prep);

  const int id_comb = dt_node_add(graph, module, "diffus", "combine", wd, ht, 1, 0, 0, 3 + DIFFUS_NUM_TAPS,
      "input",  "read",  "*",    "*",   dt_no_roi,
      "output", "write", "rgba", "f16", &module->connector[1].roi,
      "prep",   "read",  "*",    "*",   dt_no_roi,
      "b0",  "read", "*", "*", dt_no_roi,
      "b1",  "read", "*", "*", dt_no_roi,
      "b2",  "read", "*", "*", dt_no_roi,
      "b3",  "read", "*", "*", dt_no_roi,
      "b4",  "read", "*", "*", dt_no_roi,
      "b5",  "read", "*", "*", dt_no_roi,
      "b6",  "read", "*", "*", dt_no_roi,
      "b7",  "read", "*", "*", dt_no_roi,
      "b8",  "read", "*", "*", dt_no_roi,
      "b9",  "read", "*", "*", dt_no_roi,
      "b10", "read", "*", "*", dt_no_roi,
      "b11", "read", "*", "*", dt_no_roi,
      "b12", "read", "*", "*", dt_no_roi,
      "b13", "read", "*", "*", dt_no_roi,
      "b14", "read", "*", "*", dt_no_roi,
      "b15", "read", "*", "*", dt_no_roi);

  // Preserve input channel/format (e.g. f32 for PFM parity tests, f16 for normal pipelines).
  graph->node[id_comb].connector[1].chan   = module->connector[0].chan;
  graph->node[id_comb].connector[1].format = module->connector[0].format;

  dt_connector_copy(graph, module, 0, id_comb, 0);
  dt_connector_copy(graph, module, 1, id_comb, 1);
  CONN(dt_node_connect_named(graph, id_setup, "prep", id_comb, "prep"));

  for(int k = 0; k < DIFFUS_NUM_TAPS; k++)
  {
    const float t = (float)k / (float)(DIFFUS_NUM_TAPS - 1);
    const float sigma_um = s_min_um * powf(ratio, t);
    const float sigma_px = sigma_um / pixel_size_um;
    if(sigma_px < DIFFUS_SIGMA_NOOP_PX)
      dt_connector_copy(graph, module, 0, id_comb, 3 + k);
    else
    {
      int id_blur_in = -1;
      const int id_b = dt_api_blur(graph, module, -1, 0, &id_blur_in, 0, 2.0f * sigma_px);
      if(id_blur_in >= 0 && dt_cid_unset(graph->node[id_blur_in].connector[0].associated))
        dt_connector_copy(graph, module, 0, id_blur_in, 0);
      CONN(dt_node_connect(graph, id_b, 1, id_comb, 3 + k));
    }
  }
}
