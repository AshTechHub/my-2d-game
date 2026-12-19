#include "raylib.h"

int main()
{
    InitWindow(1280,720,"First movable object!");

    SetTargetFPS(60);

    int playerX=300;
    int playerY=400;

    while(!WindowShouldClose())
    {
        if(IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
        {
            playerY-=10;
        }

        if(IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        {
            playerY+=10;
        }

        if(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        {
            playerX-=10;
        }

        if(IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
        {
            playerX+=10;
        }

        BeginDrawing();

        ClearBackground(SKYBLUE);

        DrawRectangle(playerX,playerY,200,100,DARKBLUE);

        DrawText("Use Arrow/WASD Keys to move the rectangle", 20,20,25,BLACK);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}