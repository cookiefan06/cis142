#include <memory>
#include <string>

using namespace std;

// This enumerator makes it easy to tell whether an animal is a male or female.
enum gender { female, male };

// This function randomly determines whether a new animal will be a male or
// female.
gender get_random_gender();

// The animal class does not do much outside of its abstract functions.
class animal {
public:
  animal() = delete;
  // Constructing an animal requires the age (random in the game initalization,
  // otherwise 0) and gender (random) of the animal
  animal(int new_age, gender new_gender);
  virtual ~animal() = default;
  // Getter to get the gender of the animal.
  gender get_gender();
  // The game requires a setter to increment the ages of each animal
  void increment_age();
  // There is also a getter for the age value.
  int get_age();
  // There are also virtual functions implemented by types and species of
  // animals. The overload for the heat time and species type is determined by
  // the species type class, which inherits `animal`.
  virtual int get_heat_time() const = 0;
  virtual string get_species_type() const = 0;
  // The name of the species, and the function that gives birth to its
  // descendents is determined by the species class, inherited from the species
  // type class.
  virtual unique_ptr<animal> give_birth() = 0;
  virtual string get_species_name() const = 0;

private:
  // A `gender` value is used for the gender of the animal
  gender animal_gender;
  // age increases by one every month
  int age;
};

// The classes of animal types (`mammal`, `bird`, and `fish`) have not much
// unique to them, and serve as abstract classes with heat time and name
// insformation

class mammal : public animal {
public:
  // they add on to the default constructor, but are still a virtual class
  mammal(int age, gender new_gender);
  virtual ~mammal() = default;
  int get_heat_time() const override;
  string get_species_type() const override;
};

// There are two of each animal type. For `mammal`, we have `cat` and `dog`.
// Mammals take 12 months to go into heat.

class cat final : public mammal {
public:
  cat(int age, gender new_gender);
  ~cat() = default;
  unique_ptr<animal> give_birth() override;
  string get_species_name() const override;
};

class dog final : public mammal {
public:
  dog(int age, gender new_gender);
  ~dog() = default;
  unique_ptr<animal> give_birth() override;
  string get_species_name() const override;
};

// There are two types of birds. `parakeet`s and `eagles`. They take 9 months to
// give birth.
class bird : public animal {
public:
  bird(int age, gender new_gender);
  ~bird() = default;
  int get_heat_time() const override;
  string get_species_type() const override;
};

class parakeet final : public bird {
public:
  parakeet(int age, gender new_gender);
  ~parakeet() = default;
  unique_ptr<animal> give_birth() override;
  string get_species_name() const override;
};

class eagle final : public bird {
public:
  eagle(int age, gender new_gender);
  ~eagle() = default;
  unique_ptr<animal> give_birth() override;
  string get_species_name() const override;
};

// `fish` is the final kind of animal, and they take 6 months to give birth.
// There are goldfishes and sharks.

class fish : public animal {
public:
  fish(int age, gender new_gender);
  virtual ~fish() = default;
  int get_heat_time() const override;
  string get_species_type() const override;
};

class goldfish final : public fish {
public:
  goldfish(int age, gender new_gender);
  ~goldfish() = default;
  unique_ptr<animal> give_birth() override;
  string get_species_name() const override;
};

class shark final : public fish {
public:
  shark(int age, gender new_gender);
  ~shark() = default;
  unique_ptr<animal> give_birth() override;
  string get_species_name() const override;
};
