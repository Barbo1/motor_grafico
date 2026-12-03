#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_stdinc.h>

#include "../primitives/types_definition.hpp"
#include "../primitives/vectors.hpp"
#include "../primitives/arena.hpp"

#define BUCKET_LINES_ESTIMATED_PARTITIONS 32

/**************************/
/*       Light Math       */
/**************************/

/* Generate a covering view over the segments passed in 'segments', meaning that 
 * it will return the ones that can be "viewed" from the position or through a 
 * direction. The main difference between the position's and direction's versions 
 * is that this one make a covering resembling a parallel view.
 * */
MaskObjectList generate_view_covering (
  Arena& arena,
  DynamicalArena& darena,
  const MaskObjectList& segments, 
  const Dir2& position, 
  ViewGeneration by_what
);

/* Reduce the segments so that they get inside the physical bound of the light in 
 * the screen. The ones that doesn't pass the test are filtered away.
 * */
MaskObjectList filter_segments_point_view (
  DynamicalArena& darena,
  const MaskObjectList& segments,
  const Light& light, 
  const Dir2 screen_dims
);

/* Reduce the segments so that they get inside the focal bound of the light in 
 * the screen. The ones that doesn't pass the test are filtered away.
 * Precondition: light.type == LT_FOCALIZED
 * */
MaskObjectList filter_segments_focal_view (
  DynamicalArena& darena,
  const MaskObjectList& segments,
  const Light& light
);
