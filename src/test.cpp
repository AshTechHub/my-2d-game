#include "raylib.h"
#include "raymath.h"

enum GameState
{
    MENU,
    PLAYING,
    GAME_OVER
};

int main()
{
    InitWindow(1280, 720, "Game State");

    SetTargetFPS(60);

    GameState currentState = MENU;

    while(!WindowShouldClose())
    {
        if(currentState == MENU)
        {
            if(IsKeyPressed(KEY_ENTER))
            {
                currentState = PLAYING;
            }
        }

        BeginDrawing();
        
        ClearBackground(DARKBLUE);

        if(currentState == MENU)
        {
            DrawText("MAIN MENU", 500, 250, 40, WHITE);
            DrawText("Press ENTER to play", 440, 350, 30, WHITE);
        }

        if(currentState == PLAYING)
        {
            DrawText("Game Started!", 450, 300, 40, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}