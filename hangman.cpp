#include <algorithm>
#include <bits/stdc++.h> 
#include <conio.h>  // support for user-defined guess word     

#include <cstddef>
#include <fstream>
#include <iostream>

#include <random>
#include <stdexcept>
#include <string>

#include <vector>

using namespace std;

bool win(vector<char> v_char,
         string word) { // check if every if every charater matches secret
  string temp;
  if (v_char.size() != word.size()) {
    return false;
  } else {
    string temp(v_char.begin(), v_char.end());
    if (temp == word) {
      return true;
    }
  }
  if (temp == word) {
    return true;
  }

  return false;
}
/*
 * Picks a random integer in [lower, upper] and returns that line
 * (0-indexed) from `filename`.
 */
string randword(int lower, int upper, const string &filename) {
  if (lower > upper)
    swap(lower, upper);

  // Seed the RNG once per call
  random_device rd;
  mt19937 gen(rd());
  uniform_int_distribution<int> dist(lower, upper);
  const int targetLine = dist(gen);
  // try block for open file operation
  ifstream file(filename);
  if (!file.is_open()) {

    throw runtime_error("Could not open file: " + filename);
    return "error";
  }
  string line;
  int currentLine = 0;
  while (getline(file, line)) {
    if (currentLine == targetLine)
      return line;
    ++currentLine;
  }

  throw out_of_range("File has fewer than " + to_string(targetLine + 1) +
                     " lines.");
}
bool continueplaying(bool &b) {
  string choice;
  cout
      << " Press [y] if you want to play on OR  any other character(s) to stop: ";
  cin >> choice;
  cout << endl;
  if (choice == "y" || choice == "Y") {
    return true;
  } else {
    return false;
  }
}

template <class T> void printvector(vector<T> array) {
  int len = array.size();
  for (int i = 0; i < len; i++) {
    cout << array[i] << " ";
  }
}
template <typename T, size_t N> void printarray(T (&arr)[N]) {
  for (size_t i = 0; i < N; ++i) {
    cout << arr[i];
    if (i + 1 < N)
      cout << ' ';
  }
  cout << '\n';
}

// print empty spaces
void printspaces(int sp) {
  for (int i = 0; i < sp; i++) {
    cout << "_ ";
  }
  return;
}
void askguess(char &ch) {
  cout << " enter your guess: ";
  cin >> ch;
}
void attemptsremain(int x) {
  if (x <= 0)
    cout << "Last Round" << endl;
  cout << "Number fo Guesses: " << x << endl;
}

void congratulations(bool won) {
  if (won) {
    cout << "\n Congratulations for winning the game" << endl;
  } else {
    cout << " Better Luck next time!" << endl;
  }
}

int main() {
  const char *correct_password = "hangman";
  string prompt = "Guess a character: ";
  bool playon = true;
  while (playon) {
    // initialization
    string password = randword(0, 7895, "englishdictionary.txt");
    int N = password.length();
    int trials = 6; // most common number of guesses available
    printspaces(N);
    cout << "Number fo Guesses: " << trials << endl;
    bool correct_guess; // checking if a character is a correct guess
    vector<char> bad_guess; // stores the bad guesses
    char mychar;
    bool correct_position[N]; // stores correct positions of a correct character guess
    vector<char> vurrent_guess(N, 'x'); // stores the current word guess as game progresses
    //initialize to false 
    for (int i = 0; i < N; i++) {
      correct_position[i] = false;
    }
    // game loop
    while (trials > 0) {
      correct_guess = false;
      askguess(mychar);
      for (int i = 0; i < N; i++) { // check if mychar is in secretword
        if (vurrent_guess[i] == mychar) {
          trials++;
          cout << "You already guessed this character"<<endl ;
          break;
        }
        if (password[i] == mychar) {
          vurrent_guess.at(i) = mychar;
      
          correct_position[i] = true;
          correct_guess = true;
        }
      }
      // adds correct character guesses to current guess
      if (correct_guess) {
        for (int i = 0; i < N; i++) {
          if (correct_position[i]) {
            cout << vurrent_guess[i] << " ";
          } else {
            cout << " _ ";
          }
        }
        // bad guesses go here
      } else {
        bad_guess.push_back(mychar);
        trials--;
      }
      bool won = win(vurrent_guess, password); // win check 
      if (won) {
        congratulations(true);
        break;
      }
      attemptsremain(trials); //prints remaining attempts
    } 
    cout << "\n Bad guesses :";
    printvector(bad_guess);
    cout << "\n your guess was ";
    printvector(vurrent_guess);
    cout << endl << "correct word was " << password << endl;
    if (!continueplaying(playon)){
      cout<< endl << " THANKS FOR PLAYING <3 !!!"<<endl;
      break;
    }
  }
  return 0;
}