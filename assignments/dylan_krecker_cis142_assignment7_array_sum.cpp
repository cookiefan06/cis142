// Dylan Krecker - Assignment #7 - CIS 142 - 11/2/2026
// dylan_krecker_cis142_assignment7_array_sum.cpp
// A function `array_sum` taking a vector of integers returning a 2-entry long
// array of integers, where the former entry is the sum of all even numbers and
// the latter the sum of all odd numbers.

#include <array>
#include <vector>

using namespace std;

array<int, 2> array_sum(vector<int> const &operand) {
  // The sum array is added to over the course of the function
  array<int, 2> sum{0, 0};
  // And then the operand is iterated over.
  for (int i : operand)
    // if the current entry is even, it is added to the even sum
    if (i % 2 == 0)
      sum[0] += i;
    // otherwise it goes into the odd sum.
    else
      sum[1] += i;
  // and then the result is returned.
  return sum;
}

// IGNORE `main()`!
// This line exists b/c it is the only way I can compile the code w/ my CIS142
// builds
// Please ignore from grading if possible
int main() { return 0; }
