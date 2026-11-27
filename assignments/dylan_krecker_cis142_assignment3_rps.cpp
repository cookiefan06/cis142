// Dylan Krecker - Assignment #3 - CIS 142 - 11/9/2026
// dylan_krecker_cis142_assignment3_rps.cpp
// This program has the user play rock-paper-scissors with a computer.
// It uses an int to represent the three possible user choices, and a `while`
// loop to simulate a best-of-one game between the user and an RNG (Random
// Number Generator) powered CPU.

#include <iostream>
#include <string>

using namespace std;

string move_to_string(int move) {
  switch (move) {
  case 1:
    return "rock";
  case 2:
    return "paper";
  case 3:
    return "scissors";
  }
  return "bad case";
}

int main() {
  // First we have to initialize the data and give the random number generator a
  // seed.
  srand(int(time(NULL)));
  cout << "Let's play Rock Paper Scissors!" << endl;
  bool game_running = true;
  // The game runs in a `while` loop until either the user or the CPU
  // win.
  while (game_running) {
    cout << "Enter 1 for rock, 2 for paper, 3 for scissors:" << endl;
    int player_move;
    // If you enter a valid input, the game will start. Otherwise, it will error
    // out and try again.
    if ((cin >> player_move) && player_move >= 1 && player_move <= 3) {
      // The program converts your input (a number 1 through 3) into a possible
      // move.
      cout << "You chose " << move_to_string(player_move) << "!" << endl;
      // it also generates a random number to simulate the computer picking a
      // move.
      int cpu_move = rand() % 3 + 1;
      cout << "The CPU chose " << move_to_string(cpu_move) << "!" << endl;
      // If both players pick the same move, the game is tied.
      if (cpu_move == player_move) {
        cout << "It was a tie!" << endl;
        // If your move (paper beating rock, scissors beating paper, and rock
        // beating scissors) wins, then the game will end with you winning.
      } else if ((cpu_move == 1 && player_move == 2) ||
                 (cpu_move == 2 && player_move == 3) ||
                 (cpu_move == 3 && player_move == 1)) {
        cout << "You won." << endl;
        game_running = false;
        // Since there are only three possible endings to a round, and the first
        // two (a player win and a tie) are already accounted for, the final
        // possibility that is unaccounted for is the CPU winning.
      } else {
        cout << "The cpu won." << endl;
        game_running = false;
      }
      // If the input is invalid, you will try again.
    } else {
      cerr << "Invalid input..." << endl;
    }
  }
  return 0;
}
