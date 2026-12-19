#include <iostream>
#include <string>
#include <vector>
#include "WordleScreen.h"

#include "raylib.h"


using namespace std;


class HomeScreen {
   public:
       //HomeScreen();
       void CreateHomeScreen();
       void GoToWordle();
       void CheckOffBox(int i);
       void HighlightBox(int i);
       void ResultScreen();
       void UpdateStats(bool wonGame);


   private:
       int gamesPlayed = 0;
       int numWins = 0;
       int winPercent;


       bool enterPressed = true;


       string stringGamesPlayed;
       string stringNumWins;
       string stringWinPercent;
  
       vector<Rectangle> giftArea = {
           // 1
           {35, 78, 115, 122},
           {180, 75, 115, 122},
           {305, 92, 105, 122},
           {428, 80, 115, 122},
           {565, 80, 115, 122},


           // 2
           {35, 228, 115, 112},
           {170, 225, 95, 102},
           {275, 242, 125, 92},
           {418, 220, 115, 122},
           {540, 230, 115, 112},


           // 3
           {35, 358, 115, 112},
           {170, 355, 95, 102},
           {305, 362, 95, 132},
           {418, 350, 115, 122},
           {540, 360, 115, 112},


           // 4
           {35, 478, 115, 122},
           {180, 475, 115, 122},
           {305, 492, 105, 122},
           {428, 480, 115, 122},
           {565, 480, 115, 122},


           // 5
           {35, 628, 115, 112},
           {170, 625, 95, 102},
           {275, 642, 125, 92},
           {418, 620, 115, 122},
           {540, 630, 115, 112}


       };


       // creating a size 25 vector filled with false bools --> will update to true if an item clicked
       // if true, then the user can't click that gift again
       vector<bool> giftClicked {false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false};
};


void HomeScreen::CreateHomeScreen() {
   InitWindow(1440, 745, "homescreen");
   SetTargetFPS(30);


   // 2 photos, one for home screen, one for checked box
   Texture2D homePhoto = LoadTexture("homescreen.jpg");
   Texture2D checkPhoto = LoadTexture("check.jpg");


   while (!WindowShouldClose()) {
       BeginDrawing();
       ClearBackground(BLACK);


       if (enterPressed) {
           Rectangle source = { 0, 0, (float)homePhoto.width, (float)homePhoto.height };
           Rectangle dest   = { 0, 0, 1440, 745 };


           // creating predrawn advent calender screen
           DrawTexturePro(homePhoto, source, dest, {0, 0}, 0.0f, WHITE);


           // once a user clicks a box/gift, sends user to associated wordle
           GoToWordle();


           // for whatever position in vector that turns to true when clicked, will create an "x" over that box so it notifies user already clicked
           for (int i = 0; i < 25; ++i) {


               if (giftClicked.at(i)) {
                   Rectangle source1 = { 0, 0, (float)checkPhoto.width, (float)checkPhoto.height };
                   Rectangle dest1   = giftArea.at(i);


                   DrawTexturePro(checkPhoto, source1, dest1, {0, 0}, 0.0f, WHITE);
              
               }


           }
       }
       else {
           ResultScreen();
       }


       EndDrawing();


   }


   UnloadTexture(homePhoto);
   UnloadTexture(checkPhoto);
   CloseWindow();
}

// =================================================
// Cami changed this
// ==============================================================
void HomeScreen::GoToWordle() {



    for (int i = 0; i < 25; ++i) {


    // draws associated rectangle if mouse is over that rectangle
       if (CheckCollisionPointRec(GetMousePosition(), giftArea.at(i))) {
           HighlightBox(i);

           // once box clicked, sends to wordle screen
           if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !giftClicked.at(i)) {

               //TODO: WordleFunction at the i position
               //cout << "Gift " << i + 1 << endl;
               // Opens the Wordle game for the selected calendar day
                WordleScreen wordle;

                wordle.Start(i + 1);

                while (!WindowShouldClose() && !wordle.IsFinished()) {
                    wordle.Update();
                    BeginDrawing();
                    wordle.Draw();
                    EndDrawing();
                }

               // should only count the game if the player actually played it (not if the word files failed to load or the window was closed).
               if (wordle.IsFinished() && wordle.GuessesUsed() > 0) {
                   UpdateStats(wordle.Won()); // games played + wins
                   CheckOffBox(i); // lock this day so it can't be replayed
                   enterPressed = false; // show the statistics screen
               }

                break;
             }
         }
     }



}

void HomeScreen::CheckOffBox(int i) {
   giftClicked.at(i) = true;


}

void HomeScreen::HighlightBox(int i) {
   DrawRectangleLinesEx(giftArea.at(i), 3, MAROON);
}

void HomeScreen::ResultScreen() {
   ClearBackground(WHITE);
  
   stringGamesPlayed = to_string(gamesPlayed);
   stringNumWins = to_string(numWins);
   stringWinPercent = to_string(winPercent) + "%";


   DrawText("Statistics ", 300, 200, 70, BLACK);
 
   DrawText("Games Played: ", 300, 300, 50, BLACK);
   DrawText(stringGamesPlayed.c_str(), 800, 300, 50, BLACK);


   DrawText("Number of Wins: ", 300, 350, 50, BLACK);
   DrawText(stringNumWins.c_str(), 800, 350, 50, BLACK);


   DrawText("Win Percentage: ", 300, 400, 50, BLACK);
   DrawText(stringWinPercent.c_str(), 800, 400, 50, BLACK);


   DrawText("Please click ENTER to return to the home screen", 200, 550, 40, DARKGRAY);
   if (IsKeyPressed(KEY_ENTER)) {
       enterPressed = true;
   }


   for (int i = 1; i < 24; ++i) {
       int x = i * 10;


       DrawCircle(x + (x * 5), 0, 30, MAROON);
       DrawCircle(x + (x * 5), 745, 30, MAROON);
   }


   for (int i = 1; i < 12; ++i) {
       int y = i * 10;


       DrawCircle(0, y + (y * 5), 30, DARKGREEN);
       DrawCircle(1440, y + (y * 5), 30, DARKGREEN);
   }


}


void HomeScreen::UpdateStats(bool wonGame) {
   gamesPlayed++;


   if (wonGame) {
       numWins++;
   }


   winPercent = ( (numWins * 1.0) / (gamesPlayed * 1.0) ) * 100.0;


}

