#include "animals.hpp"
#include <memory>
#include <vector>

using namespace std;

// An  enumerator for possible game states.
enum state {
  running,
  failed,
  lost,
  won,
};

class game final {
public:
  // The game object starts by creating 2 of each animal, starting at age 0.
  game();

  // Prints a numbered list of all animals currently on the ark.
  void print_info();

  // Letting a month pass in the game allows animals to grow older, and if they
  // can, go into heat and make new animals.
  void let_month_pass();

  // Returns the number of months that have passed.
  int get_month();

  // `new_state` checks if there is a win or loss, otherwise allows
  // continuation.
  state new_state();

private:
  vector<unique_ptr<animal>> data;
  int months{0};
};