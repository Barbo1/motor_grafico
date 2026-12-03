#include "../../headers/primitives/worst.hpp"
#include <cassert>
#include <string>
#include <iostream>

int main () {
  DynamicalArena darena(1024 * 50);
  WordSet ws(&darena);

  assert(ws.aggregate_word("hola") == 0);
  assert(ws.aggregate_word("hora") == 0);
  assert(ws.aggregate_word("como") == 0);
  assert(ws.aggregate_word("comodisimo") == 0);
  assert(ws.aggregate_word("garabato") == 0);
  assert(ws.aggregate_word("golondrina") == 0);
  assert(ws.aggregate_word("zangano") == 0);
  
  WordSet::iterator iter(ws);
  ++iter;
  ++iter;
  ++iter;
  ws.delete_word(iter);
  assert(iter.is_finished());

  std::vector<std::string> words = ws.ordered_by_length();
  assert(words.size() == 6);
  assert(words[0] == "hora");
  assert(words[1] == "hola");
  assert(words[2] == "como");
  assert(words[3] == "zangano");
  assert(words[4] == "garabato");
  assert(words[5] == "comodisimo");

  assert(ws.delete_word("garabato") == 0);
  std::vector<std::string> words_1 = ws.ordered_by_length();
  assert(words_1.size() == 5);
  assert(words_1[0] == "hora");
  assert(words_1[1] == "hola");
  assert(words_1[2] == "como");
  assert(words_1[3] == "zangano");
  assert(words_1[4] == "comodisimo");

  assert(ws.delete_word("garabato") < 0);
  assert(ws.delete_word("asperger") < 0);
  assert(ws.delete_word("embrollo") < 0);

  std::vector<std::string> words_2 = ws.ordered_by_length();
  assert(words_2.size() == 5);
  assert(words_2[0] == "hora");
  assert(words_2[1] == "hola");
  assert(words_2[2] == "como");
  assert(words_2[3] == "zangano");
  assert(words_2[4] == "comodisimo");

  std::cout << "all right :)" << std::endl;

  return 0;
}
