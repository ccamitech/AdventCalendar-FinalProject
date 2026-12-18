
#ifndef WORDLESCREEN_H
#define WORDLESCREEN_H

#include "raylib.h"
#include "Wordle.h"

#include <string>
#include <vector>

using namespace std;

const int WORD_LENGTH = 5;
const int MAX_ATTEMPTS = 6;

class WordleScreen {
public:
    WordleScreen();

    void Reset();
    bool UpdateAndDraw(Wordle& game);

private:
    string currentInput;
    string message;

    vector<string> displayedGuesses;
    vector<vector<string>> displayedResults;
    vector<string> keyboardStatus;

    bool finished;
    bool won;

    void ReadKeyboard(Wordle& game);
    void SubmitCurrentGuess(Wordle& game);

    void DrawHeader() const;
    void DrawBoard() const;
    void DrawKeyboard() const;
    void DrawMessage() const;

    Color GetTileColor(const string& status) const;
    Color GetKeyColor(const string& status) const;

    void UpdateKeyboard(
        const string& guess,
        const vector<string>& result
    );
};

#endif
