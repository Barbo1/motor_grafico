add_executable (fin ./pruebas_json/prueba_2.cpp)
target_include_directories (fin PRIVATE ${CMAKE_SOURCE_DIR}/headers)
target_link_libraries (fin PRIVATE 
  objsrc_primitives
  objsrc_concepts
  objsrc_pr_objects
  objsrc_sp_objects
  SDL2::SDL2
  Vulkan::Vulkan
)
