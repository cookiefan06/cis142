// Dylan Krecker - Assignment #4 - CIS 142 - 11/4/2026
// dylan_krecker_cis142_assignment4_leap_year.cpp
// This program takes a single number x as input and determines if the year
// represented by the number x is a leap year or not. It also handles the
// condition of invalid user input.

#include <iostream>

using namespace std;

int main() {
  // First, the user is prompted to enter a year.
  cout << "Enter a year: ";
  int year;
  // If the input is valid, it proceeds to calculate and tell the user if the
  // year is a leap year.
  if (cin >> year)
    // The algorithm checks if the year is divisble by for AND not divisble by
    // 100. If this check does not hold, it checks whether the year is
    // divisble by 400.
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
      cout << year << " is a leap year." << endl;
    else
      cout << year << " is not a leap year." << endl;
  // If the input is invalid, the program exits.
  else
    cerr << "Invalid input! enter a number." << endl;
  cout << "Exiting………" << endl;
  return 0;
}
