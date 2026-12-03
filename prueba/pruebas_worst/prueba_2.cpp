#include "../../headers/primitives/worst.hpp"
#include <cassert>
#include <string>
#include <iostream>

int main () {
  DynamicalArena darena(1024 * 50);
  WordSet ws(&darena);

  assert(ws.aggregate_word("hola") == 0);
  assert(ws.aggregate_word("hora") == 0);
  assert(ws.is_word("hola") != 0);
  assert(ws.is_word("hora") != 0);
  assert(ws.many_word() == 2);
  assert(ws.size() == 7);

  assert(ws.aggregate_word("como") == 0);
  assert(ws.is_word("hora") != 0);
  assert(ws.is_word("hola") != 0);
  assert(ws.is_word("como") != 0);
  assert(ws.many_word() == 3);
  assert(ws.size() == 11);

  assert(ws.aggregate_word("comodisimo") == 0);
  assert(ws.is_word("hora") != 0);
  assert(ws.is_word("hola") != 0);
  assert(ws.is_word("como") != 0);
  assert(ws.is_word("comodisimo") != 0);
  assert(ws.many_word() == 4);
  assert(ws.size() == 17);

  assert(ws.aggregate_word("garabato") == 0);
  assert(ws.is_word("hora") != 0);
  assert(ws.is_word("hola") != 0);
  assert(ws.is_word("como") != 0);
  assert(ws.is_word("comodisimo") != 0);
  assert(ws.is_word("garabato") != 0);
  assert(ws.many_word() == 5);
  assert(ws.size() == 25);

  assert(ws.aggregate_word("golondrina") == 0);
  assert(ws.is_word("hora") != 0);
  assert(ws.is_word("hola") != 0);
  assert(ws.is_word("como") != 0);
  assert(ws.is_word("comodisimo") != 0);
  assert(ws.is_word("garabato") != 0);
  assert(ws.is_word("golondrina") != 0);
  assert(ws.many_word() == 6);
  assert(ws.size() == 34);

  assert(ws.aggregate_word("zangano") == 0);
  assert(ws.is_word("golondrina") != 0);
  assert(ws.is_word("como") != 0);
  assert(ws.is_word("garabato") != 0);
  assert(ws.is_word("hora") != 0);
  assert(ws.is_word("hola") != 0);
  assert(ws.is_word("zangano") != 0);
  assert(ws.is_word("comodisimo") != 0);
  assert(ws.many_word() == 7);
  assert(ws.size() == 41);

  std::vector<std::string> words = ws.ordered_by_length();
  assert(words.size() == 7);
  assert(words[0] == "hora");
  assert(words[1] == "hola");
  assert(words[2] == "como");
  assert(words[3] == "zangano");
  assert(words[4] == "garabato");
  assert(words[5] == "golondrina");
  assert(words[6] == "comodisimo");

  WordSet::iterator iter(ws);
  assert(*(iter) == "como");
  assert(*(++iter) == "comodisimo");
  assert(*(++iter) == "garabato");
  assert(*(++iter) == "golondrina");
  assert(*(++iter) == "hola");
  assert(*(++iter) == "hora");
  assert(*(++iter) == "zangano");
  assert((++iter).is_finished());

  std::cout << "all right :)" << std::endl;

  return 0;
}
