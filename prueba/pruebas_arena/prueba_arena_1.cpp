#include "../../headers/primitives/arena.hpp"
#include <cassert>
#include <iostream>

int main () {
  Arena arena = Arena(20000);
  std::byte* a = arena.atalloc<std::byte>(10);
  std::byte* b = arena.allocd(21, 4);
  std::byte* c = arena.allocd(2);

  assert(a + 12 == b);
  assert(b + 21 == c);

  arena.restart();

  std::byte* d = arena.allocd(7);
  std::byte* e = arena.allocd(7);

  assert(d == a);
  assert(d + 7 == e);

  std::cout << "all right :)" << std::endl;

  return 0;
}
