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

  // n_defined

  WordSet ws_1(ws.n_defined(1, 'c'));
  std::vector<std::string> words_1 = ws_1.ordered_by_length();
  assert(words_1.size() == 2);
  assert(words_1[0] == "como");
  assert(words_1[1] == "comodisimo");

  WordSet ws_2(ws_1.n_defined(4, 'o'));
  std::vector<std::string> words_2 = ws_2.ordered_by_length();
  assert(words_2.size() == 2);
  assert(words_2[0] == "como");
  assert(words_2[1] == "comodisimo");

  WordSet ws_3(ws.n_defined(8, 'i'));
  std::vector<std::string> words_3 = ws_3.ordered_by_length();
  assert(words_3.size() == 2);
  assert(words_3[0] == "golondrina");
  assert(words_3[1] == "comodisimo");

  // lesser

  WordSet ws_4(ws < 8);
  std::vector<std::string> words_4 = ws_4.ordered_by_length();
  assert(words_4.size() == 4);
  assert(words_4[0] == "hora");
  assert(words_4[1] == "hola");
  assert(words_4[2] == "como");
  assert(words_4[3] == "zangano");

  WordSet ws_5(ws < 7);
  std::vector<std::string> words_5 = ws_5.ordered_by_length();
  assert(words_5.size() == 3);
  assert(words_5[0] == "hora");
  assert(words_5[1] == "hola");
  assert(words_5[2] == "como");

  // greater

  WordSet ws_6(ws > 3);
  std::vector<std::string> words_6 = ws_6.ordered_by_length();
  assert(words_6.size() == 7);
  assert(words_6[0] == "hora");
  assert(words_6[1] == "hola");
  assert(words_6[2] == "como");
  assert(words_6[3] == "zangano");
  assert(words_6[4] == "garabato");
  assert(words_6[5] == "golondrina");
  assert(words_6[6] == "comodisimo");

  WordSet ws_7(ws > 4);
  std::vector<std::string> words_7 = ws_7.ordered_by_length();
  assert(words_7.size() == 4);
  assert(words_7[0] == "zangano");
  assert(words_7[1] == "garabato");
  assert(words_7[2] == "golondrina");
  assert(words_7[3] == "comodisimo");

  // subword

  WordSet ws_8 = ws.find_subword("ga");
  std::vector<std::string> words_8 = ws_8.ordered_by_length();
  assert(words_8.size() == 2);
  assert(words_8[0] == "zangano");
  assert(words_8[1] == "garabato");

  ws.aggregate_word("con");
  ws.aggregate_word("moco");
  WordSet ws_9 = ws.find_subword("co");
  std::vector<std::string> words_9 = ws_9.ordered_by_length();
  assert(words_9.size() == 4);
  assert(words_9[0] == "con");
  assert(words_9[1] == "moco");
  assert(words_9[2] == "como");
  assert(words_9[3] == "comodisimo");

  std::cout << "all right :)" << std::endl;

  return 0;
}
