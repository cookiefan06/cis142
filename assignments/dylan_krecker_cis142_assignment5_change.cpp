// Dylan Krecker - Assignment #5 - CIS 142 - 11/2/2026
// dylan_krecker_cis142_assignment5_change.cpp
// A function `make_change` takes a float containing a dollar amount, and
// prints the change that could be made from that amount.

#include <cmath>
#include <iostream>

using namespace std;

void make_change(float amount) {
  // First the function will round the amount of pennies to the nearest cent.
  int pennies = static_cast<int>(round(amount * 100));
  // And then it will initialize the amounts of other coins
  int quarters;
  int dimes;
  int nickels;

  // First, the program counts how many single dollar bills can be made, and
  // counts the amount of quarters that can be made out of that.
  quarters = (pennies / 100) * 4;
  pennies %= 100;

  // Next, as long as there are enough pennies left to make dimes, the function
  // will add to the `dimes` variable the quotient of `pennies` and ten (the
  // value of a quarter in pennies), and it will set pennies equal to the
  // remainder of `pennies` and ten.
  dimes = pennies / 10;
  pennies %= 10;

  // It will do the same for nickels.
  nickels = pennies / 5;
  pennies %= 5;

  // Whatever is left over will be used as pennies.
  // The program will finally make its output.
  cout << "There are " << quarters << " quarters, " << dimes << " dimes, "
       << nickels << " nickels, " << pennies << " pennies. In $"
       << round(amount * 100) / 100 << "." << endl;
}

// IGNORE `main()`!
// This line exists b/c it is the only way I can compile the code w/ my CIS142
// builds
// Please ignore from grading if possible
int main() {
  make_change(5.23);
  make_change(12.47);
  return 0;
}
