#include "../../headers/primitives/worst.hpp"
#include <cassert>
#include <string>
#include <iostream>

int main () {
  DynamicalArena darena(1024 * 50);
  WordSet ws(&darena);
  assert(ws.aggregate_word("hola") == 0);
  assert(ws.is_word("hola") != 0);
  assert(ws.many_word() == 1);

  std::vector<std::string> a = ws.ordered_by_length();
  assert(a.size() == 1);
  assert(a[0] == "hola");
  
  std::cout << "all right :)" << std::endl;

  return 0;
}
