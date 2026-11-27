// Dylan Krecker - Assignment #2 - CIS 142 - 11/9/2026
// dylan_krecker_cis142_assignment2_guessing.cpp
// This assignment is a program based on the code in the assignment that I was
// assigned to modify. It is a guessing game where you guess a number between
// one and one hundred.

#include <iostream>
#include <stdlib.h>
#include <time.h>
using namespace std;

// Random number
// Looping
// if-else construct
// cout/cin

int main() {
  int number{0};
  int user_answer;
  bool not_guessed = true;

  cout << "Welcome to the guessing game..." << endl;

  // Have the computer gneerate a random number from 1 - 100
  /* initialize random seed: */
  srand(int(time(NULL)));

  // Generate the random number
  number = rand() % 100 + 1;

  // LEAVE THIS COMMENTED, THIS IS FOR TESTING!
  // cout << "This is the number generated: " << number << endl;

  do {
    // Prompt the user to guess the number
    cout << "What is your guess? ";
    // Make sure the input is correct
    if (cin >> user_answer) {
      // Check if it is the correct number
      if (user_answer == number) {
        cout << "You guessed the number correctly!" << endl;
        not_guessed = false;
        // If it isn't, we give the user feedback.
      } else if (user_answer < number) {
        cout << "You guessed too low!" << endl;
      } else if (user_answer > number) {
        cout << "You guessed too high!" << endl;
      }
      // If the user gives an invalid input (not a number), they will recieve an
      // error and be told to try again.
    } else {
      cerr << "Invalid input! Try typing in a number from one to one-hundred"
           << endl;
    }
  } while (not_guessed);
  return 0;
}
