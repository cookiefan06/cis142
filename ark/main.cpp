// Dylan Krecker - Assignment #10 - CIS 142 - 11/11/2026
// dylan_krecker_cis142_assignment10_ark.cpp
// This program is a text-based interactive game simulating the story of "Noah's
// Ark". It uses while loops, pointers, and inheritance to have objects of
// various `animal` classes be managed in a single `game` class.

#include "main.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <memory>
#include <vector>

using namespace std;

// The game object starts by creating 2 of each animal, starting at age 0.
game::game() {
  data.reserve(12);
  data.push_back(make_unique<cat>(0, male));
  data.push_back(make_unique<cat>(0, female));
  data.push_back(make_unique<dog>(0, male));
  data.push_back(make_unique<dog>(0, female));
  data.push_back(make_unique<parakeet>(0, male));
  data.push_back(make_unique<parakeet>(0, female));
  data.push_back(make_unique<eagle>(0, male));
  data.push_back(make_unique<eagle>(0, female));
  data.push_back(make_unique<goldfish>(0, male));
  data.push_back(make_unique<goldfish>(0, female));
  data.push_back(make_unique<shark>(0, male));
  data.push_back(make_unique<shark>(0, female));
}

// Prints a numbered list of all animals currently on the ark.
void game::print_info() {
  size_t i{1};
  for (auto &animal : data) {
    cout << i << ". " << animal->get_age() / 12 << "y/o "
         << animal->get_age() % 12 << "m/o "
         << (animal->get_gender() == male ? "male" : "female") << " "
         << animal->get_species_name() << " (" << animal->get_species_type()
         << ")" << endl;
    i++;
  }
}

// Returns the number of months that have passed.
int game::get_month() { return months; }

// Letting a month pass in the game allows animals to grow older, and if they
// can, go into heat and make new animals.
void game::let_month_pass() {
  months++;
  // The nursery contains all the new animals that will be made.
  vector<unique_ptr<animal>> nursery{};
  // Check if any animals die of old age first, then age up survivors and handle
  // births.
  int death_count{};
  for (auto it = data.begin(); it != data.end();) {
    int death_chance = 10 * ((*it)->get_age() - (*it)->get_heat_time() * 2.4);
    if (rand() % 100 + 1 <= death_chance) {
      it = data.erase(it);
      death_count++;
    } else {
      ++it;
    }
  }
  for (auto &animal : data) {
    animal->increment_age();
    if (animal->get_gender() == female &&
        animal->get_age() % animal->get_heat_time() == 0 &&
        nursery.size() + data.size() < 50) {
      nursery.push_back(animal->give_birth());
    }
  }
  // The game also provides information about new births.
  if (nursery.size() != 0)
    cout << "There are " << nursery.size() << " new animals!" << endl;
  if (death_count > 0)
    cout << "There have been " << death_count << " deaths" << endl;
  // Finally, animals get moved into the database from the nursery.
  for (auto &animal : nursery) {
    data.push_back(std::move(animal));
  }
}

// `new_state` checks if there is a win or loss, otherwise allows continuation.
state game::new_state() {
  bool extinct = false;
  for (const auto *name :
       {"dog", "cat", "shark", "goldfish", "eagle", "parakeet"}) {
    bool found = false;
    for (const std::unique_ptr<animal> &a : data) {
      if (a && a->get_species_name() == name) {
        found = true;
        break; // Stop searching for this species once one is found
      }
    }
    if (!found) {
      extinct = true;
      break; // One extinct species is enough to lose
    }
  }

  if (months >= 36 && data.size() >= 12) {
    return won;
  } else if (extinct) {
    return lost;
  } else {
    return running;
  }
}

int main() {
  // The game loop starts by initializing the random number generator and loop
  // data.
  srand(int(time(NULL)));
  state game_state = running;
  game g{};
  while (game_state == running) {
    // While the game is running, it will display the time spent on the ark
    // and 3 menu choices:
    // - letting another month pass
    // - checking your inventory
    // - quitting
    cout << "You have been on the ark for " << g.get_month() / 12
         << " years and " << g.get_month() % 12
         << " months. Would you like to:" << endl;
    cout << "1 - Let another month pass" << endl;
    cout << "2 - Check inventory" << endl;
    cout << "3 - Quit" << endl;
    int code;
    // Process valid menu choices (1-3)
    if ((cin >> code) && code >= 1 && code <= 3) {
      switch (code) {
      case 1: {
        cout << "Letting a month pass..." << endl;
        g.let_month_pass();
        game_state = g.new_state();
      } break;
      case 2: {
        g.print_info();
      } break;
      case 3: {
        game_state = failed;
      } break;
      }
    } else if (cin.eof()) {
      game_state = failed;
    } else {
      // Otherwise, it will tell you and make you try again.
      cerr << "Invalid input!" << endl;
      std::cin.clear();
      cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
  }
  if (game_state == won) {
    cout << "YOU WON!" << endl;

  } else if (game_state == lost) {
    cout << "YOU LOST! :( TRY AGAIN!" << endl;
  }
}
