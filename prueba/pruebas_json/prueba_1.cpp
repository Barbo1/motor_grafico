#include "../../headers/primitives/file_processing.hpp"
#include <cassert>
#include <iostream>

int main () {
  DynamicalArena darena(1024 * 50);
  int error;
  
  JSONParser jparser_1 ("../prueba/pruebas_json/prueba_1_1.json", &darena, &error);
  jparser_1.begin_reading();
  assert(error == 0);
  assert(jparser_1.get_type() == 0);

  JSONParser jparser_2 ("../prueba/pruebas_json/prueba_1_2.json", &darena, &error);
  jparser_2.begin_reading();
  assert(error == 0);
  assert(jparser_2.get_type() == 1);
  assert(jparser_2.get_bool());
  
  JSONParser jparser_3 ("../prueba/pruebas_json/prueba_1_3.json", &darena, &error);
  jparser_3.begin_reading();
  assert(error == 0);
  assert(jparser_3.get_type() == 1);
  assert(!jparser_3.get_bool());

  std::cout << "all right :)" << std::endl;

  return 0;
}
