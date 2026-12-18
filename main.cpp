#include "raylib.h"
#include "WordleScreen.h"

int main() {
    InitWindow(800, 800, "Holiday Wordle");
    SetTargetFPS(60);

    Wordle game;
    WordleScreen screen;

    while (!WindowShouldClose()) {
        bool goBack = screen.UpdateAndDraw(game);

        if (goBack) {
            break;
        }
    }

    CloseWindow();
    return 0;
}