#include "raylib.h"

int main()
{
    InitWindow(1280, 720, "Learning 2D Coordinates");

    SetTargetFPS(60);

    while(!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(BLACK);

        DrawRectangle(300, 200, 100, 80, GREEN);

        DrawCircle(800, 400, 60, PINK);

        DrawText("Rectangle", 300, 175, 20, WHITE);

        DrawText("Circle", 755, 310, 30, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
