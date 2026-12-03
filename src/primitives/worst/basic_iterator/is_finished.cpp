#include "../../../../headers/primitives/worst.hpp"

bool WordSet::iterator::is_finished() {
  return _large_ == -1;
}
