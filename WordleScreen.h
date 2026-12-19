#ifndef WORDLE_SCREEN_H
#define WORDLE_SCREEN_H

#include <memory>
#include <string>
#include <vector>
#include "raylib.h"

using namespace std;

class Wordle;

class WordleScreen {
public:
    static constexpr int WORD_LENGTH  = 5;
    static constexpr int MAX_ATTEMPTS = 6;


    WordleScreen();
    ~WordleScreen();
    WordleScreen(const WordleScreen&) = delete;
    WordleScreen& operator=(const WordleScreen&) = delete;


    // should a fresh puzzle for calendar day 1-25 (picks a random answer).
    void Start(int day);


    // should handles typing, clicks and animation timers.
    void Update();


    // calls once per frame between BeginDrawing()/EndDrawing().
    void Draw() const;


    // True once the player has finished (won or lost) AND pressed ENTER/Continue. Also true if the word files could not be loaded and the player pressed ENTER.
    bool IsFinished() const { return finished_; }


    bool Won() const { return won_; }


    int GuessesUsed() const { return static_cast<int>(submitted_.size()); }
    int Day() const { return day_; }
    string Answer() const;


// ===========================================================================
//===========================================================================


private:
    enum class State { Idle, Playing, Revealing, Won, Lost, Error };
    enum class KeyAction { Letter, Enter, Delete };


    struct Key {
        Rectangle rect;
        string label;
        KeyAction action;
        char letter; 
    };

    void HandleKeyboardInput();
    void HandleMouseInput();
    void TypeLetter(char letter);
    void Backspace();
    void SubmitCurrentGuess();
    void FinishReveal();
    void ShowMessage(const string& text, double seconds);

    vector<Key> BuildKeyboard() const;
    void DrawBorder() const;
    void DrawHeader() const;
    void DrawGrid() const;
    void DrawToast() const;
    void DrawKeyboard() const;
    void DrawResultPanel() const;
    void DrawErrorScreen() const;
    
    unique_ptr<Wordle> game_; // Learned from:
    // https://www.geeksforgeeks.org/cpp/unique_ptr-in-cpp/
    // and
    // https://stackoverflow.com/questions/16894400/how-to-declare-stdunique-ptr-and-what-is-the-use-of-it
    // Accessed 12/18/2026
    State state_;
    int day_;
    bool won_;
    bool finished_;

    string current_; // letters typed so far
    vector<string> submitted_; // accepted guesses
    vector<vector<string>> scores_; // "green"/"red"/"gray" per tile
    vector<string> keyStatus_; // 26 entries shown on the keyboard
    vector<string> pendingKeyStatus_; // applied after the flip

    double revealStart_;
    double shakeStart_;
    double inputUnlockTime_; // ignores the click that opened this screen, very important
    string message_;
    double messageUntil_;
};


#endif