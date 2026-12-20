#include "raylib.h"
#include "raymath.h"
#define obstnumber 5

enum GameState
{
    MENU, PLAYING, GAME_OVER
};

int main()
{

    InitWindow(1280, 720, "Restart everything");

    SetTargetFPS(60);

    Vector2 playerPosition{550.0f, 550.0f};

    const float playerWidth = 100.0f;
    const float playerHeight = 100.0f;

    const float speed = 350.0f;

    //Rectangle obstacle = {900.0f, 0.0f, 120.0f, 120.0f};
    Rectangle obstacle[obstnumber] = {
        {800.0f, -120.0f, 100.0f, 120.0f,},
        {300.0f, -400.0f, 10.0f, 150.0f},
        {500.0f, -700.0f, 120.0f, 20.0f},
        {1000.0f, -1500.0f, 150.0f, 300.0f},
        {100.0f, -200.0f, 400.0f, 80.0f}
    };

    const float InitObstacleSpeed = 250.0f; 

    float obstacleSpeed = 0.0f;

    Color obstacleColors[obstnumber] ={
        RED, GREEN, ORANGE, BLACK, VIOLET
    };

    float survivalTime = 0.0f;

    int score = 0;

    bool gameOver = false;

    while(!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
            
        Rectangle playerRectangle{playerPosition.x, playerPosition.y, playerWidth, playerHeight};

        if(!gameOver)
        {
            survivalTime += deltaTime;

            score = (int)(survivalTime * 100);

            obstacleSpeed = InitObstacleSpeed + (survivalTime * 10.0f);

            obstacleSpeed = Clamp(obstacleSpeed, InitObstacleSpeed, 600);
            
            for(int i = 0; i < obstnumber; i++)
            {
                obstacle[i].y += obstacleSpeed * deltaTime;

                if(obstacle[i].y > GetScreenHeight())
                {
                    //obstacle.y = 0.0f;
                    obstacle[i].y = -obstacle[i].height;

                    obstacle[i].x = GetRandomValue(0, GetScreenWidth() - (int)obstacle[i].width);
                }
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

            playerRectangle.x = playerPosition.x;

            playerRectangle.y = playerPosition.y;

            for(int i=0; i<obstnumber; i++)
            {
                if(CheckCollisionRecs(playerRectangle, obstacle[i]))
                {
                    gameOver = true;
                    break;
                }
            }
        }        

        BeginDrawing();

        ClearBackground(BLUE);

        DrawText(TextFormat("Time: %.1f", survivalTime), 20, 60, 25, WHITE);//optional

        DrawText(TextFormat("Score: %d", score), 20, 90, 25, WHITE);

        DrawRectangleRec(playerRectangle, DARKBLUE);

        for(int i = 0 ; i < obstnumber; i++)
        {
            DrawRectangleRec(obstacle[i], obstacleColors[i]);
        }

        if(gameOver)
        {
            DrawText("GAME OVER!", 500, 300, 40, WHITE);
            DrawText("Press R to restart the GAME...", 350, 350, 40, WHITE);
            DrawText("Press Q to quit the GAME...", 380, 400, 40, WHITE);

            if(IsKeyPressed(KEY_Q))
            {
                break;
            }

            if(IsKeyPressed(KEY_R))
            {
                gameOver=false;

                survivalTime = 0.0f;
                score = 0;

                obstacleSpeed = InitObstacleSpeed;
                
                playerPosition = {550.0f, 550.0f};

                obstacle[0] = {800.0f, -120.0f, 100.0f, 120.0f,};
                obstacle[1] = {300.0f, -400.0f, 10.0f, 150.0f};
                obstacle[2] = {500.0f, -900.0f, 120.0f, 20.0f};
                obstacle[3] = {500.0f, -700.0f, 120.0f, 20.0f};
                obstacle[4] = {100.0f, -800.0f, 400.0f, 80.0f};
            }
        }

        DrawText("Use WASD/ARROW keys to move", 20, 20, 25, WHITE);

        EndDrawing();
 
    }

    CloseWindow();

    return 0;
}