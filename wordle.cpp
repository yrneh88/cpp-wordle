/* @file    wordle.cpp
 * @author  Henry Otto
 * @version 5.15
 * 
 * This program is my own version of Wordle.
 * The main difference between my version and standard Wordle is my list of possible words
 * contains all 5 letter words in the Scrabble dictionary and also A, I, & O
 */

#include <windows.h> // allows me to use \u2588 ('█')    //
#include <iostream> // I don't need to explain this one //
#include <fstream> // required to import wordlist.txt  //
#include <random> // required to randomly pick a word //

// this constant is the # of words in the Scrabble dictionary + 3 because 'A' 'I' 'O' are words but they aren't included in the Scrabble dictionary
const int WORD_COUNT = 178694;

int main() {
	SetConsoleOutputCP(CP_UTF8); // changes the terminal output to utf-8, allowing the use of \u2588
	std::cout << "\033c"; // clears the console
  int guesses = 10;
  std::string guess = "";
	
	// this definitely won't work when I put it on GitHub, but I don't know how to fix it and don't care to fix it
	// at first I just had it as file("dictionary.txt") but it didn't work for some reason
	std::ifstream file("C:\\Users\\yrneh\\dictionary.txt");
	std::string* wordList = new std::string[WORD_COUNT];
	std::string line;
	int i = 0;
	while(getline(file, line)) {
		wordList[i++] = line;
	}
	file.close();
	
	// From here...
	static std::random_device r;
	static std::mt19937 gen(r());
	std::uniform_int_distribution<>dist(0, WORD_COUNT - 1);
	std::string word = wordList[dist(gen)];
	//          ...to here is not my code, I barely have a vague idea of how this works
	
	int score[word.length()];
	std::cout << "The word is " << word.length() << " letters long\nGuess /info for information\n";
	
  while(guesses != 0) {
		// this loop works because when the guess is invalid, it clears the guess variable
    while(guess == "") {
      std::cout << "Guesses left: " << guesses << "\nYour guess: ";
      std::cin >> guess;
			std::cin.ignore(100, '\n');
			
			// the list of words is in all caps, so I capitalize the user's guess to match
			for(int i = 0; i < guess.length(); i++) {
				if(guess[i] > 'Z' && guess[i] != '/') {
					guess[i] -= 32;
				}
			}
			
			if(guess == "DROWSAPP") { // for testing (PASSWORD backwards)
				std::cout << word << "\n";
				guess = "";
			} else if(guess == "/INFO") {
				std::cout << "\nWordle is a game where you have 6 attempts to guess a five letter word\nWhen you guess a word, you are shown how close your guess was to the word\n\033[38;2;80;140;80mgreen\033[m   right letter  right spot\n\033[38;2;180;160;60myellow\033[m  right letter  wrong spot\n\033[38;2;60;60;60mgrey\033[m    wrong letter\nUse this information to improve your next guess\n\nMy version is a little bit different\nInstead of five letter words, the word can be any word in the Scrabble dictionary (in addition to a, i, and o)\n\n";
				guess = "";
			} else if(guess.length() != word.length()) {
        std::cout << "Your guess must be " << word.length() << " letters\n\n";
        guess = "";
			} else {
				for(int i = 0; i < word.length(); i++) {
					if(!isalpha(guess[i])) {
						std::cout << "Your guess must only contain letters\n\n";
						guess = "";
						break;
					}
				}
			}
    }
    std::cout << "\n";
		
		// compares the guess to the word
		std::cout << word << '\n' << guess << '\n';
    for(int i = 0; i < word.length(); i++) {
      if(guess[i] == word[i]) {
        score[i] = 2;
      } else {
				score[i] = 0;
				for(int j = 0; j < word.length(); j++) {
					if(guess[i] == word[j]) {
						score[i] = 1;
					}
				}
			}
    }
		for(int x : score) {
			std::cout << x << ' ';
		}
		std::cout << '\n';
   
    /* The follwing for loops output colored boxes showing the user how correct their guess is
		 * 
     * \033[38;2;r;g;bm  colors text
     * \033[7m           swaps the text color and highlight color
     * \033[m            tells it to stop
     * \u2588            is this █ character
     */
    for(int i = 0; i < 3; i++) {
      for(int j = 0; j < word.length(); j++) {
        if(score[j] == 2) {
          std::cout << "\033[38;2;80;140;80m\u2588\u2588\u2588";
          if(i == 1) {
            std::cout << "\033[7m" << guess[j] << "\033[m\033[38;2;80;140;80m";
          } else {
            std::cout << "\u2588";
          }
          std::cout << "\u2588\u2588\u2588\033[m ";
        } else if(score[j] == 1) {
          std::cout << "\033[38;2;180;160;60m\u2588\u2588\u2588";
          if(i == 1) {
            std::cout << "\033[7m" << guess[j] << "\033[m\033[38;2;180;160;60m";
          } else {
            std::cout << "\u2588";
          }
          std::cout << "\u2588\u2588\u2588\033[m ";
        } else {
          std::cout << "\033[38;2;60;60;60m\u2588\u2588\u2588";
          if(i == 1) {
            std::cout << "\033[7m" << guess[j] << "\033[m\033[38;2;60;60;60m";
          } else {
            std::cout << "\u2588";
          }
          std::cout << "\u2588\u2588\u2588\033[m ";
        }
      }
      std::cout << "\n";
    }
    std::cout << "\n";
   
    if(guess == word) {
      break;
    } else {
      guesses--;
      guess = "";
    }
  }
 
  if(guess == word) {
    std::cout << "You win!\n";
  } else {
    std::cout << "You lose...\n\nThe word was\n\n";
    for(int i = 0; i < 3; i++) {
      for(int j = 0; j < word.length(); j++) {
        std::cout << "\033[38;2;80;140;80m\u2588\u2588\u2588";
        if(i == 1) {
          std::cout << "\033[7m" << word[j] << "\033[m\033[38;2;80;140;80m";
        } else {
          std::cout << "\u2588";
        }
        std::cout << "\u2588\u2588\u2588\033[m ";
      }
      std::cout << "\n";
    }
    std::cout << "\n";
  }

  return 0;
}