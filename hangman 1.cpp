#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

struct Hangman {
    int tries;
    string message;
    string country;
    string hidden_country;

    void hang_man(char state) const {
        string head_string = "|";
        string stage = "=========";
        if (state == 'f') {
            head_string = " ";
        } else if (state == 'h') {
            stage = "         ";
        }
        cout << "\t\t\t\t  _____" << endl;
        cout << "\t\t\t\t        " << head_string << "   |" << endl;
        cout << "\t\t\t\t        O   |" << endl;
        cout << "\t\t\t\t       / \\  |" << "\t " << message << endl;
        cout << "\t\t\t\t        |   |" << "\t  " << endl;
        cout << "\t\t\t\t       / \\  |         " << endl;
        cout << "\t\t\t\t  " << stage << " |    " << endl;
        cout << "\t\t\t\t    |     | |          " << endl;
        cout << "\t\t\t\t    |     |            " << endl;
        cout << "\t\t\t\t================================" << endl;
    }

    int checkGuess(char guess) {
        int matches = 0;
        int len = country.length();
        for (int i = 0; i < len; i++) {
            if (guess == hidden_country[i]) {
                return 0; 
            }
            if (guess == country[i]) {
                hidden_country[i] = guess;
                matches++;
            }
        }
        return matches;
    }

//public:
    Hangman() : tries(4), message("You have 4 chances!") {
        string countrys[] = {
            "pakistan", "china", "switzerland", "afghanistan", "iran", "palestine",
             "india", "malaysia", "america", "turkey"
        };

        srand(time(NULL));
        int country_number = rand() % 10;
        country = countrys[country_number];
        hidden_country = string(country.length(), 'X');
    }

    void play() {
       system("cls");

        while (tries > 0) {
            hang_man('n');
            cout << "       Lives: " << tries << endl;
            cout << "       Hint (country name)";
            cout << "       " << hidden_country << endl;
            cout << "       Guess a letter: ";
            char letter;
            cin >> letter;

            system("cls");

            if (checkGuess(letter) == 0) {
                message = "Incorrect letter!";
                tries--;
            } else {
                message = "wonderful! Correct guess.";
            }

            if (hidden_country == country) {
                message = "You are free!";
                hang_man('f');
                cout << "      Congratulations! you won..... "  << endl;
                cout << "      The country is: " << country << endl;
                return;
            }
        }

        if (tries == 0) {
            message = "You are hanged!";
            hang_man('h');
            cout << "        Lives: " << tries << endl;
            cout << "        The COUNTRY was: " << country << endl;
        }
    }
};
int main() {
    Hangman game;
    game.play();
    return 0;
}