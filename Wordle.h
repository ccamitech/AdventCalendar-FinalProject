// Jolie’s wordle.h file; should probably rename them later…it’s lowk lowercase rn (also delete this when combining the code later this is just for communicating reference)
#ifndef WORDLE_H
#define WORDLE_H
#include <string>
#include <vector>
using namespace std;


class Wordle {
    friend class WordleFrontEnd;
    private:
        static const int WORD_LENGTH = 5;
        static const int MAX_ATTEMPTS = 6;
        string answer;
        string currentGuess;


        // Getting the words
        string allowed_words;
        vector<string> possible_words; 


        // Manages the interaction values
        vector<string> guesses; // keeps track of the 6 guesses
        vector<vector<int>> results; // results
        vector<char> guess; // for each letter of player's guess
        vector<string> color_score {5, ""}; // to match with the guess letters


        // Manages Keyboard
        // https://stackoverflow.com/questions/49210366/vector-initialization-in-cpp 
        const vector<char> alphabet {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};
        vector<string> alphabet_status {26, "white"};


        bool gameOver;
        bool won;
        int wins = 0; // number of wins
    public:

    // Cami Added this 
    vector<string> PlayGuess(const string& input);
    
        Wordle(); // constructor


        // --- Functions to run game ---
        void RunGame(); // one game of wordle
        int GetAllowedWords();
        int WordsToList(); // gets words from the txt file into a vector
        void GetWords();
        string GetWord(); // chooses a word from the txt file
        void SubmitGuess();
        vector<string> CheckGuess(); // returns the resulting colors


        // --- Functions to access game information ---
        int GetScore();
        string GetAnswer();
        int GetWinCount();
        bool WonGame();
        bool GameEnded();
        vector<string> AlphabetsAccessed();

        // Cami added 
        //bool HasWords() const;
        //void SetGuess(const string& w);

};


#endif
