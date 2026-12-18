#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "Wordle.h"
using namespace std;


Wordle::Wordle(){
    gameOver = false;
    won = false;
    guesses.clear();
    GetAllowedWords();
    WordsToList(); // open input file and put into a vector
}


void Wordle::RunGame(){
    if (possible_words.size() > 0){
        GetWord();
        while (currentGuess != answer && guesses.size() < MAX_ATTEMPTS) {
            SubmitGuess();
            CheckGuess();
            AlphabetsAccessed();
        }  
        if (currentGuess == answer) {
            cout << "You Win" << endl;
            cout << "You won in: " << guesses.size() << "/" << MAX_ATTEMPTS << endl;
            won = true;
            wins++;
        } else if (guesses.size() == MAX_ATTEMPTS) {
            cout << "You Lost" << endl;
            cout << "The answer was: " << answer << endl;
        }
        gameOver = true;
    }
}


int Wordle::GetAllowedWords(){
    ifstream inFS;
    string word;
    
    // 12/16/26 Found this link for all the words in the text file 
    // https://github.com/tabatkins/wordle-list/blob/main/words
    inFS.open("allowedwords.txt");
    if (!inFS.is_open()) {
        cout << "Could not open file." << endl;
        return 1;
    }
    while (!inFS.fail()) {
        inFS >> word;
        for (int i = 0; i < word.length(); i++){
            word.at(i) = toupper(word.at(i));
        }
        allowed_words += " " + word;
    }
    inFS.close();


    return 0;
}


int Wordle::WordsToList(){ // gets words from the txt file into a vector
    ifstream inFS;
    string word;
    
    inFS.open("words.txt");
    if (!inFS.is_open()) {
        cout << "Could not open file." << endl;
        return 1;
    }
    while (!inFS.fail()) {
        inFS >> word;
        possible_words.push_back(word);
    }
    inFS.close();


    return 0;
} 


// Prints out all the possible words in the vector (for testing purposes)
void Wordle::GetWords(){
    for (int i = 0 ; i < possible_words.size(); i++){
        cout << possible_words.at(i) << endl;
    }
}


// Chooses a word from the vector and removes it from the vector
string Wordle::GetWord(){ 
    srand(time(0)); // current time is seed
    int random = rand() % possible_words.size();
    answer = possible_words.at(random);


    // 12/11/26 11:38 AM - used this resource for erase https://www.geeksforgeeks.org/cpp/vector-erase-in-cpp-stl/
    possible_words.erase(possible_words.begin() + random);


    return answer;
}


void Wordle::SubmitGuess(){
    string input;
    cin >> input;
    while (input.length() != WORD_LENGTH || allowed_words.find(input) == string::npos){
        if (input.length() > WORD_LENGTH){
            cout << "Word is too long." << endl; // on the UI it won't print, it will just stop showing up on the screen at 5 letters
        } else if (input.length() < WORD_LENGTH){
            cout << "Word is too short." << endl;
        } else if (allowed_words.find(input) == string::npos){
            cout << "Not a word." << endl;
        }
        cin >> input;
    }
    for (int i = 0; i < input.size(); i++){ // Make all letters caps
        // 12/11/26 12:32 AM - used this resource https://www.geeksforgeeks.org/cpp/toupper-in-cpp/
        input.at(i) = toupper(input.at(i));
    }


    currentGuess = input;
    guesses.push_back(currentGuess);
}


vector<string> Wordle::CheckGuess(){
    // First Check - determines the initial color of the letter based on the answer
    // green = correct place, red = in word, different place, gray = not in word
    for (int i = 0; i < WORD_LENGTH; i++){
        if (answer.at(i) == currentGuess.at(i)){
            color_score.at(i) = "green"; // if matches
        } else {
            color_score.at(i) = "gray"; // if not in word at all
            for (int j = 0; j < WORD_LENGTH; j++){
                if (currentGuess.at(i) == answer.at(j)){
                    color_score.at(i) = "red"; // if in word but not at that index
                }
            }
        }
    }


    /*  Second Check - if two of the letters in guess are the same and only one of them is in the actual word,
        change this conditional so that if one is green, change the one not green to gray
        or if both aren't the green placement, change the later instance of the letter to gray */
    for (int i = 0; i < WORD_LENGTH - 1; i++){
        for (int j = i + 1; j < WORD_LENGTH; j++) {
            string sol = answer; 
            char letter = currentGuess.at(i);
            
            if ((currentGuess.at(i) == currentGuess.at(j)) && (sol.find(letter) != string::npos)){  // if same letter in guess
                sol.at(answer.find(letter)) = '-'; // replace first instance of letter with '-'


                if (sol.find(letter) == string::npos){ // check if any repeats in local copy of answer
                    if (color_score.at(i) == "green" || (color_score.at(i) == "red" && color_score.at(j) == "red")){
                        color_score.at(j) = "gray";
                    } else if (color_score.at(j) == "green") {
                        color_score.at(i) = "gray";
                    }
                }
            }
        }
    }


    for (int i = 0; i < color_score.size(); i++){
        cout << color_score.at(i) << " ";
    }
    cout << endl;


    for (int i = 0; i < currentGuess.length(); i++){
        int alphabet_index = currentGuess.at(i) - 65;
        if (alphabet_status.at(alphabet_index) == "white" || alphabet_status.at(alphabet_index) == "red") {
            alphabet_status.at(alphabet_index) = color_score.at(i);
        }
    }


    return color_score; // will tell the UI the colors
}


int Wordle::GetScore(){
    if (guesses.size() < MAX_ATTEMPTS){
        return guesses.size();
    }
    return -1; // -1 means they did not solve it in the game
}


string Wordle::GetAnswer(){
    return answer;
}


bool Wordle::WonGame(){
    return won;
}


bool Wordle::GameEnded(){
    return gameOver;
}


int Wordle::GetWinCount(){
    return wins;
}


vector<string> Wordle::AlphabetsAccessed() {
    // printing out alphabet status
    for (int i = 0; i < 26; i++){
        cout << alphabet.at(i) << " " << alphabet_status.at(i) << " | ";
        if ((i+1) % 13 == 0){
            cout << endl;
        }
    }
    cout << endl;


    return alphabet_status;
}


// Cami added this 
vector<string> Wordle::PlayGuess(const string& input) {

    string guess = input;

    if (guess.length() != 5 ||
        allowed_words.find(guess) == string::npos) {
        return {};
    }

    currentGuess = guess;
    guesses.push_back(currentGuess);

    vector<string> result = CheckGuess();

    if (currentGuess == answer) {
        won = true;
        gameOver = true;
        wins++;
    }
    else if (guesses.size() >= MAX_ATTEMPTS) {
        gameOver = true;
    }

    return result;
}

