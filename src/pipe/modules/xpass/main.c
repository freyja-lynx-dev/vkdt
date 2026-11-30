// SPDX-License-Identifier: BSD-2-Clause

#include "modules/api.h"
#include "constants.h"

dt_graph_run_t
check_params(
    dt_module_t *module,
    uint32_t     parid,
    uint32_t     num,
    void        *oldval)
{
  if(parid == 7) // strength: only zero <-> positive changes graph topology
  {
    const float o = *(float*)oldval;
    const float n = dt_module_param_float(module, 7)[0];
    if((o <= 0.0f) != (n <= 0.0f)) return s_graph_run_all;
  }
  return s_graph_run_record_cmd_buf;
}

void
create_nodes(
    dt_graph_t  *graph,
    dt_module_t *module)
{
  const float strength = dt_module_param_float(module, 7)[0];
  if(strength <= 0.0f)
  {
    dt_connector_bypass(graph, module, 0, 1);
    return;
  }

  const uint32_t wd = module->connector[0].roi.wd;
  const uint32_t ht = module->connector[0].roi.ht;

  dt_roi_t roi_prep = (dt_roi_t){
    .full_wd = XPASS_PREP_FLOATS, .full_ht = 1,
    .wd = XPASS_PREP_FLOATS, .ht = 1,
  };
  const int id_setup = dt_node_add(graph, module, "xpass", "setup", 1, 1, 1, 0, 0, 2,
      "spectra", "read",  "*",    "*",   dt_no_roi,
      "prep",    "write", "ssbo", "f32", &roi_prep);
  dt_connector_copy(graph, module, 2, id_setup, 0);

  const int id_main = dt_node_add(graph, module, "xpass", "main", wd, ht, 1, 0, 0, 4,
      "input",   "read",  "*",    "*",   dt_no_roi,
      "output",  "write", "rgba", "f16", &module->connector[1].roi,
      "spectra", "read",  "*",    "*",   dt_no_roi,
      "prep",    "read",  "*",    "*",   dt_no_roi);

  graph->node[id_main].connector[1].chan   = module->connector[0].chan;
  graph->node[id_main].connector[1].format = module->connector[0].format;

  dt_connector_copy(graph, module, 0, id_main, 0);
  dt_connector_copy(graph, module, 1, id_main, 1);
  dt_connector_copy(graph, module, 2, id_main, 2);
  CONN(dt_node_connect_named(graph, id_setup, "prep", id_main, "prep"));
}
