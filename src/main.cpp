#include "raylib.h"
#include "raymath.h"
#define obstnumber 5

enum GameState
{
    MENU,
    PLAYING, 
    COUNTDOWN,
    GAME_OVER
};

int main()
{

    InitWindow(1280, 720, "First EVER GAME?");

    SetTargetFPS(60);

    GameState currentState = MENU;

    Vector2 playerPosition{550.0f, 550.0f};

    const float playerWidth = 100.0f;
    const float playerHeight = 100.0f;

    Rectangle playerRectangle{playerPosition.x, playerPosition.y, playerWidth, playerHeight};   

    const float speed = 400.0f;

    //Rectangle obstacle = {900.0f, 0.0f, 120.0f, 120.0f};
    Rectangle obstacle[obstnumber] = {
        {800.0f, -300.0f, 100.0f, 120.0f,},
        {300.0f, -550.0f, 10.0f, 150.0f},
        {500.0f, -750.0f, 120.0f, 20.0f},
        {1000.0f, -950.0f, 150.0f, 300.0f},
        {100.0f, -1250.0f, 400.0f, 80.0f}
    };

    const float InitObstacleSpeed = 180.0f; 

    float obstacleSpeed = 0.0f;

    Color obstacleColors[obstnumber] ={
        RED, GREEN, ORANGE, BLACK, VIOLET
    };

    float survivalTime = 0.0f;

    float countdown = 3.0f;

    int score = 0;

    int highScore = 0;

    while(!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        if(currentState == MENU)
        {
            if(IsKeyPressed(KEY_ENTER))
            {
                currentState = COUNTDOWN;
                countdown = 3.0f;
            }
        }

        else if(currentState == COUNTDOWN)
        {
            countdown -= deltaTime;
                
            if(countdown <= 0.0f)
            {
                countdown = 0.0f;
                currentState = PLAYING;
            }
        }

        else if(currentState == PLAYING)
        {         
            survivalTime += deltaTime;

            score = (int)(survivalTime * 100);

            if(score > highScore)
            {
                highScore = score;
            }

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
                    currentState = GAME_OVER;
                    break;
                }
            }     
        }
            
        BeginDrawing();

        ClearBackground(BLUE);

        //DrawText(TextFormat("Time: %.1f", survivalTime), 20, 60, 25, WHITE);//optional

        if(currentState == MENU)
        {
            DrawText("DODGE THE BLOCKS", 350, 300, 50, WHITE);
            DrawText("Press ENTER to play", 460, 400, 30, WHITE);        
        }

        else if(currentState == COUNTDOWN)
        {                
            DrawText("Use WASD/ARROW keys to move", 10, 20, 25, WHITE);
            DrawText(TextFormat("%d", (int)ceilf(countdown)), 610, 300, 80, WHITE);
        }

        else if(currentState == PLAYING)
        {
            DrawText("Use WASD/ARROW keys to move", 10, 20, 25, WHITE);

            DrawText(TextFormat("High Score: %d", highScore), 10, 60, 30, GOLD);

            DrawText(TextFormat("Score: %d", score), 10, 90, 30, WHITE);

            DrawRectangleRec(playerRectangle, DARKBLUE);

            for(int i = 0 ; i < obstnumber; i++)
            {
                DrawRectangleRec(obstacle[i], obstacleColors[i]);
            }
        }

        else
        {
            DrawText(TextFormat("HIGH SCORE: %d", highScore), 445, 170, 42, ORANGE);
            DrawText(TextFormat("SCORE: %d", score), 507, 250, 40, GOLD);
            DrawText("GAME OVER!", 505, 320, 40, WHITE);
            DrawText("Press R to restart the GAME...", 450, 400, 25, WHITE);
            DrawText("Press Q to quit the GAME...", 480, 430, 25, WHITE);

            if(IsKeyPressed(KEY_Q))
            {
                break;
            }

            if(IsKeyPressed(KEY_R))
            {
                currentState = COUNTDOWN;
                countdown = 3.0f;

                survivalTime = 0.0f;
                score = 0;

                obstacleSpeed = InitObstacleSpeed;
                
                playerPosition = {550.0f, 550.0f};

                playerRectangle.x = playerPosition.x;
                playerRectangle.y =  playerPosition.y;

                obstacle[0] = {800.0f, -300.0f, 100.0f, 120.0f,};
                obstacle[1] = {300.0f, -550.0f, 10.0f, 150.0f};
                obstacle[2] = {500.0f, -750.0f, 120.0f, 20.0f};
                obstacle[3] = {1000.0f, -950.0f, 150.0f, 300.0f};
                obstacle[4] = {100.0f, -1250.0f, 400.0f, 80.0f};
            }
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}