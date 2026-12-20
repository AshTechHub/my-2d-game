#include "raylib.h"
#include "raymath.h"

int main()
{

    InitWindow(1280, 720, "Random X positon");

    SetTargetFPS(60);

    Vector2 playerPosition{550.0f, 550.0f};

    const float playerWidth = 200.0f;
    const float playerHeight = 100.0f;

    const float speed = 300.0f;

    Rectangle obstacle = {900.0f, 0.0f, 120.0f, 120.0f};

    float obstacleSpeed = 300.0f; 

    while(!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        obstacle.y += obstacleSpeed * deltaTime;

        if(obstacle.y > GetScreenHeight())
        {
            //obstacle.y = 0.0f;
            obstacle.y = -obstacle.height;

            obstacle.x = GetRandomValue(0, GetScreenWidth() - (int)obstacle.width);
        }
    
        Vector2 direction{0.0f, 0.0f};

        if(IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
        {
            direction.y -= 1.0f;
        }

        if(IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        {
            direction.y += 1.0f;
        }

        if(IsKeyDown(KEY_RIGHT)  || IsKeyDown(KEY_D))
        {
            direction.x += 1.0f;
        }
    
        if(IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        {
            direction.x -= 1.0f;
        }

        if(Vector2Length(direction) > 0.0f)
        {
            direction =  Vector2Normalize(direction);
        }

        Vector2 movement = Vector2Scale(direction, speed * deltaTime);

        playerPosition = Vector2Add(playerPosition, movement);

        playerPosition.x = Clamp(playerPosition.x, 0.0f, GetScreenWidth() - playerWidth);

        playerPosition.y = Clamp(playerPosition.y, 0.0f, GetScreenHeight() - playerHeight);

        BeginDrawing();

        ClearBackground(BLUE);

        Rectangle playerRectangle{playerPosition.x, playerPosition.y, playerWidth, playerHeight};

        DrawRectangleRec(playerRectangle, DARKBLUE);

        DrawRectangleRec(obstacle, RED);

        DrawText("Use WASD/ARROW keys to move", 20, 20, 20, BLACK);

        EndDrawing();
 
    }

    CloseWindow();

    return 0;
}