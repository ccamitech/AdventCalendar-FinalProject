#include <cstdio>
#include <cstdlib>

#include "HomeScreen.cpp"
#include "Wordle.cpp"
#include "WordleScreen.cpp"


using namespace std;


int main() {


    // Wordle w = Wordle(); // if you want to test backend
    // w.RunGame(); // Run one game of wordle; if you want to run more, run through a loop


#ifdef __linux__
    // raylib needs a display. In a plain terminal DISPLAY is empty and raylib
    // would crash (segfault) -- run this from the noVNC desktop terminal instead.
    if (getenv("DISPLAY") == nullptr || getenv("DISPLAY")[0] == '\0') {
        fprintf(stderr, "ERROR: no display found (DISPLAY is not set).\n"
                        "Run this from a terminal INSIDE the noVNC desktop, or set DISPLAY (e.g. export DISPLAY=:0).\n");
        return 1;
    }
#endif

    HomeScreen homescreen;

    homescreen.CreateHomeScreen();

    // NOTE: the old console test (Wordle wordle; wordle.RunGame();) was removed.
    // It ran AFTER the window closed and sat waiting for typing in the terminal
    // (cin), so the program looked frozen / never exited.

    return 0;
}