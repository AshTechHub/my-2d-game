#include "raylib.h"

int main()
{
    InitWindow(1280, 720, "My First 2D Game");

    SetTargetFPS(60);

    while(!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(BLACK);

        DrawText("Congrats! Your first game window!", 480, 365, 20, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
