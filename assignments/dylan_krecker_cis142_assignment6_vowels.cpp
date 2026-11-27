// Dylan Krecker - Assignment #6 - CIS 142 - 11/2/2026
// dylan_krecker_cis142_vowels.cpp
// A function `count_vowels` that takes a string and returns an integer, the
// number of vowels in that string.

#include <string>

using namespace std;

int count_vowels(string s) {
  // `count` is a variable that counts the number of vowels found within the
  // string
  int count{0};
  // Now we iterate over the length of the string,
  for (size_t i{0}; i < s.length(); i++) {
    // if the current character iteration is a vowel, we increment the count
    switch (s[i]) {
    case 'a':
    case 'e':
    case 'i':
    case 'o':
    case 'u':
    case 'A':
    case 'E':
    case 'I':
    case 'O':
    case 'U':
      count++;
    }
  }
  // and return the final count
  return count;
}

// IGNORE `main()`!
// This line exists b/c it is the only way I can compile the code w/ my CIS142
// builds
// Please ignore from grading if possible
int main() { return 0; }
