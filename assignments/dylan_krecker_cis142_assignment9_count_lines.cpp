// Dylan Krecker - Assignment #9 - CIS 142 - 10/19/2026
// dylan_krecker_cis142_count_lines.cpp
// A single-use program that when run, queries the user for the name of a text
// file. It will then count both the number of lines and whitespace-separated
// words in the text file. The program does not handle punctuation, line ending
// conventions, or exact output wording.

#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

int
main () {
	// The program starts by asking the user which file it would like to open, and
	// gets the information from `cin`
	cout << "What file would you like to open" << endl;
	string filename;
	getline (cin, filename);
	ifstream f (filename);
	// If the requested file cannot be opened, the program will exit. Otherwise,
	// continue.
	if (!f.is_open ()) {
		cerr << "Could not open the file!" << endl;
		return 1;
	}
	int enumerate_lines = 0;
	int enumerate_words = 0;
	string current_line;
	// First, each line is iterated over in a while loop, using `getline`, such
	// that `enumerate_lines` increments.
	while (getline (f, current_line)) {
		enumerate_lines++;
		// And then we make a `stringstream` to count the words in this line.
		// `stringstream` extracts whitespace delimited tokens in the string
		stringstream words_in_line (current_line);
		string word;
		// The words will now be iterated over, incrementing the variable
		// `enumerate_words`.
		while (words_in_line >> word)
			enumerate_words++;
	}
	// Finally, the program will close the `ifstream` and tell the user the
	// found results.
	f.close ();
	cout << "There are " << enumerate_lines << " lines in the file." << endl;
	cout << "There are " << enumerate_words << " words in the file." << endl;
	return 0;
}
