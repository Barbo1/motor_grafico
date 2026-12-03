#include "../../headers/primitives/arena.hpp"
#include <iostream>
#include <cassert>

int main () {
  Arena arena = Arena(20);
  std::byte* a = arena.allocd(10);
  std::byte* b = arena.allocd(21);
  std::byte* c = arena.allocd(2);
  std::byte* d = arena.allocd(8);
  std::byte* e = arena.allocd(1);

  assert(a != nullptr);

  assert(b == nullptr);

  assert(c != nullptr);
  assert(a + 10 == c);

  assert(d != nullptr);
  assert(c + 2 == d);

  assert(e == nullptr);

  std::cout << "all right :)" << std::endl;

  return 0;
}
