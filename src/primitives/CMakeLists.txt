file(GLOB_RECURSE FILES_OPR_PRIM "operations/*.cpp")
file(GLOB_RECURSE FILES_FP "file_processing/*.cpp")
file(GLOB_RECURSE FILES_GLY "glyph_system/*.cpp")
file(GLOB_RECURSE FILES_BOL "bool_matrix/*.cpp")
file(GLOB_RECURSE FILES_ARE "arena/*.cpp")
file(GLOB_RECURSE FILES_RAS "rasterizer/*.cpp")
file(GLOB_RECURSE FILES_MAT "math/*.cpp")
file(GLOB_RECURSE FILES_PIP "pipelines/*.cpp")
file(GLOB_RECURSE FILES_VLK "vulkan/*.cpp")
file(GLOB_RECURSE FILES_WST "worst/*.cpp")

add_library (objsrc_primitives OBJECT)
target_include_directories (objsrc_primitives PUBLIC ${CMAKE_SOURCE_DIR}/headers)
target_sources (objsrc_primitives PRIVATE 
  ${FILES_OPR_PRIM} ${FILES_FP} ${FILES_GLY} ${FILES_BOL} ${FILES_RAS} 
  ${FILES_MAT} ${FILES_ARE} ${FILES_PIP} ${FILES_VLK} ${FILES_WST}
)
