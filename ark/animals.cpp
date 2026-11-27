#include <cstdlib>
#include <memory>
#include <string>

#include "animals.hpp"

using namespace std;

// This function randomly determines whether a new animal will be a male or
gender get_random_gender() { return rand() % 2 == 1 ? male : female; }

// The animal class does not do much outside of its abstract functions.
animal::animal(int new_age, gender new_gender)
    : animal_gender(new_gender), age(new_age) {};
gender animal::get_gender() { return animal_gender; }
void animal::increment_age() { age++; };
int animal::get_age() { return age; };

// All the species and species type information exists in the header file, all
// these implementations do is allow information of an individual object to be
// found.

mammal::mammal(int age, gender new_gender) : animal(age, new_gender) {}
int mammal::get_heat_time() const { return 12; };
string mammal::get_species_type() const { return "mammal"; }

cat::cat(int age, gender new_gender) : mammal(age, new_gender) {}
string cat::get_species_name() const { return "cat"; }
unique_ptr<animal> cat::give_birth() {
  return make_unique<cat>(0, get_random_gender());
}

dog::dog(int age, gender new_gender) : mammal(age, new_gender) {}
string dog::get_species_name() const { return "dog"; }
unique_ptr<animal> dog::give_birth() {
  return make_unique<dog>(0, get_random_gender());
}

bird::bird(int age, gender new_gender) : animal(age, new_gender) {}
int bird::get_heat_time() const { return 9; };
string bird::get_species_type() const { return "bird"; }

parakeet::parakeet(int age, gender new_gender) : bird(age, new_gender) {}
string parakeet::get_species_name() const { return "parakeet"; }
unique_ptr<animal> parakeet::give_birth() {
  return make_unique<parakeet>(0, get_random_gender());
}

eagle::eagle(int age, gender new_gender) : bird(age, new_gender) {}
string eagle::get_species_name() const { return "eagle"; }
unique_ptr<animal> eagle::give_birth() {
  return make_unique<eagle>(0, get_random_gender());
}

fish::fish(int age, gender new_gender) : animal(age, new_gender) {}
int fish::get_heat_time() const { return 6; };
string fish::get_species_type() const { return "fish"; }

shark::shark(int age, gender new_gender) : fish(age, new_gender) {}
string shark::get_species_name() const { return "shark"; }
unique_ptr<animal> shark::give_birth() {
  return make_unique<shark>(0, get_random_gender());
}

goldfish::goldfish(int age, gender new_gender) : fish(age, new_gender) {}
string goldfish::get_species_name() const { return "goldfish"; }
unique_ptr<animal> goldfish::give_birth() {
  return make_unique<goldfish>(0, get_random_gender());
}
