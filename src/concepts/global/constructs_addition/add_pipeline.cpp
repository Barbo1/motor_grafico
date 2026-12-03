#include "../../../../headers/concepts/global.hpp"

void Global::add_pipeline (pipeline_func pipeline, int* error) {
  VSPipelineState pipstate;
  pipeline (
    this->device, 
    this->swap_chain_info, 
    pipstate.pipeline, 
    pipstate.pipeline_layout,
    pipstate.layout_for_descriptor,
    pipstate.viewport,
    pipstate.scissor,
    error
  );
  if (*error == 0) {
    this->pipeline.push_back(pipstate);
  }
}
