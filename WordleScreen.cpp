#include "WordleScreen.h"
#include <cctype>

namespace {
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 800;

    const Color BACKGROUND = { 18, 43, 36, 255 };
    const Color TILE_EMPTY = { 30, 65, 55, 255 };
    const Color TILE_BORDER = { 190, 165, 105, 255 };
    const Color TILE_GREEN = { 65, 135, 85, 255 };
    const Color TILE_YELLOW = { 190, 155, 55, 255 };
    const Color TILE_GRAY = { 85, 95, 90, 255 };
    const Color TEXT_COLOR = { 248, 241, 220, 255 };
    const Color KEY_DEFAULT = { 220, 215, 195, 255 };
    const Color KEY_TEXT = { 35, 45, 40, 255 };
}

WordleScreen::WordleScreen()
    : finished(false), won(false) {
    Reset();
}

void WordleScreen::Reset() {
    currentInput.clear();
    displayedGuesses.clear();
    displayedResults.clear();
    keyboardStatus.assign(26, "white");
    finished = false;
    won = false;
    message = "Guess the 5-letter holiday word!";
}

bool WordleScreen::UpdateAndDraw(Wordle& game) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        return true;
    }

    if (!finished) {
        ReadKeyboard(game);
    } else if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE)) {
        return true;
    }

    BeginDrawing();
    ClearBackground(BACKGROUND);

    DrawHeader();
    DrawBoard();
    DrawKeyboard();
    DrawMessage();

    EndDrawing();
    return false;
}

void WordleScreen::ReadKeyboard(Wordle& game) {
    int key = GetCharPressed();

    while (key > 0) {
        if ((key >= 'a' && key <= 'z') ||
            (key >= 'A' && key <= 'Z')) {
            if (currentInput.size() < WORD_LENGTH) {
                currentInput += static_cast<char>(std::toupper(key));
            }
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !currentInput.empty()) {
        currentInput.pop_back();
    }

    if (IsKeyPressed(KEY_ENTER)) {
        SubmitCurrentGuess(game);
    }
}

void WordleScreen::SubmitCurrentGuess(Wordle& game) {
    if (currentInput.size() != WORD_LENGTH) {
        message = "Your guess must contain 5 letters.";
        return;
    }

    // PlayGuess is a small backend interface addition described below.
    // It should return five statuses: "green", "red" (yellow), or "gray".
    std::vector<std::string> result = game.PlayGuess(currentInput);

    if (result.size() != WORD_LENGTH) {
        message = "That word is not accepted. Try another!";
        currentInput.clear();
        return;
    }

    displayedGuesses.push_back(currentInput);
    displayedResults.push_back(result);
    UpdateKeyboard(currentInput, result);
    currentInput.clear();

    if (game.WonGame()) {
        won = true;
        finished = true;
        message = "You got it! Press ENTER to return.";
    } else if (game.GameEnded()) {
        finished = true;
        message = "The word was " + game.GetAnswer() +
                  ". Press ENTER to return.";
    } else {
        message = "Keep going!";
    }
}

void WordleScreen::DrawHeader() const {
    const char* title = "HOLIDAY WORDLE";
    int titleWidth = MeasureText(title, 36);

    DrawText(title, (SCREEN_WIDTH - titleWidth) / 2, 28, 36, TEXT_COLOR);
    DrawText("Guess the five-letter word", 265, 75, 20, TEXT_COLOR);
}

void WordleScreen::DrawBoard() const {
    const int tileSize = 58;
    const int gap = 9;
    const int boardWidth = WORD_LENGTH * tileSize +
                           (WORD_LENGTH - 1) * gap;
    const int startX = (SCREEN_WIDTH - boardWidth) / 2;
    const int startY = 125;

    for (int row = 0; row < MAX_ATTEMPTS; row++) {
        for (int col = 0; col < WORD_LENGTH; col++) {
            int x = startX + col * (tileSize + gap);
            int y = startY + row * (tileSize + gap);

            Rectangle tile = {
                static_cast<float>(x),
                static_cast<float>(y),
                static_cast<float>(tileSize),
                static_cast<float>(tileSize)
            };

            Color fill = TILE_EMPTY;
            char letter = '\0';

            if (row < static_cast<int>(displayedGuesses.size())) {
                letter = displayedGuesses[row][col];
                fill = GetTileColor(displayedResults[row][col]);
            } else if (row == static_cast<int>(displayedGuesses.size()) &&
                       col < static_cast<int>(currentInput.size()) &&
                       !finished) {
                letter = currentInput[col];
            }

            DrawRectangleRec(tile, fill);
            DrawRectangleLinesEx(tile, 2, TILE_BORDER);

            if (letter != '\0') {
                char text[2] = { letter, '\0' };
                int textWidth = MeasureText(text, 30);
                DrawText(text, x + (tileSize - textWidth) / 2,
                         y + 13, 30, TEXT_COLOR);
            }
        }
    }
}

void WordleScreen::DrawKeyboard() const {
    const char* rows[] = { "QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM" };
    const int keyWidths[] = { 48, 48, 48 };
    const int keyHeight = 43;
    const int gap = 5;
    const int startY = 565;

    for (int row = 0; row < 3; row++) {
        int count = static_cast<int>(std::string(rows[row]).size());
        int rowWidth = count * keyWidths[row] + (count - 1) * gap;
        if (row == 2) rowWidth += 95 + gap; // room for ENTER/BACKSPACE
        int startX = (SCREEN_WIDTH - rowWidth) / 2;

        if (row == 2) {
            Rectangle enterKey = {
                static_cast<float>(startX), static_cast<float>(startY + row * 52),
                70, static_cast<float>(keyHeight)
            };
            DrawRectangleRounded(enterKey, 0.15f, 6, KEY_DEFAULT);
            DrawText("ENTER", startX + 7, startY + row * 52 + 14, 16, KEY_TEXT);
            startX += 75;
        }

        for (int col = 0; col < count; col++) {
            char letter = rows[row][col];
            int index = letter - 'A';
            int x = startX + col * (keyWidths[row] + gap);
            int y = startY + row * 52;

            Rectangle key = {
                static_cast<float>(x), static_cast<float>(y),
                static_cast<float>(keyWidths[row]),
                static_cast<float>(keyHeight)
            };

            DrawRectangleRounded(key, 0.15f, 6, GetKeyColor(keyboardStatus[index]));

            char text[2] = { letter, '\0' };
            int textWidth = MeasureText(text, 19);
            DrawText(text, x + (keyWidths[row] - textWidth) / 2,
                     y + 11, 19, KEY_TEXT);
        }

        if (row == 2) {
            int backX = startX + count * (keyWidths[row] + gap);
            Rectangle backKey = {
                static_cast<float>(backX), static_cast<float>(startY + row * 52),
                82, static_cast<float>(keyHeight)
            };
            DrawRectangleRounded(backKey, 0.15f, 6, KEY_DEFAULT);
            DrawText("DELETE", backX + 8, startY + row * 52 + 14, 16, KEY_TEXT);
        }
    }
}

void WordleScreen::DrawMessage() const {
    int width = MeasureText(message.c_str(), 20);
    DrawText(message.c_str(), (SCREEN_WIDTH - width) / 2, 750, 20, TEXT_COLOR);
}

Color WordleScreen::GetTileColor(const std::string& status) const {
    if (status == "green") return TILE_GREEN;
    if (status == "red" || status == "yellow") return TILE_YELLOW;
    if (status == "gray") return TILE_GRAY;
    return TILE_EMPTY;
}

Color WordleScreen::GetKeyColor(const std::string& status) const {
    if (status == "green") return TILE_GREEN;
    if (status == "red" || status == "yellow") return TILE_YELLOW;
    if (status == "gray") return TILE_GRAY;
    return KEY_DEFAULT;
}

void WordleScreen::UpdateKeyboard(
    const std::string& guess,
    const std::vector<std::string>& result) {

    for (int i = 0; i < WORD_LENGTH; i++) {
        int index = guess[i] - 'A';
        if (index < 0 || index >= 26) continue;

        // Keep the strongest status already found for each letter.
        if (result[i] == "green") {
            keyboardStatus[index] = "green";
        } else if (result[i] == "red" &&
                   keyboardStatus[index] != "green") {
            keyboardStatus[index] = "red";
        } else if (result[i] == "gray" &&
                   keyboardStatus[index] == "white") {
            keyboardStatus[index] = "gray";
        }
    }
}