#include "raylib.h"

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif


const int screenWidth = 800;
const int screenHeight = 500;


Vector2 ballPosition = { 400, 225 };
Vector2 ballSpeed = { 5, 4 };
float ballRadius = 10;

Rectangle player1 = { 50, 200, 20, 80 };
Rectangle player2 = { 740, 200, 20, 80 };
float paddleSpeed = 6;

int score1 = 0;
int score2 = 0;

 

static void UpdateDrawFrame(void); 

int main(void)
{
    InitWindow(screenWidth, screenHeight, "PONG - Raylib");

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateDrawFrame, 60, 1);
#else
    SetTargetFPS(60);
    while (!WindowShouldClose()) UpdateDrawFrame();
#endif

    CloseWindow();
    return 0;
}


static void UpdateDrawFrame(void)
{
    if (IsKeyDown(KEY_W) && player1.y > 0) player1.y -= paddleSpeed;
    if (IsKeyDown(KEY_S) && player1.y + player1.height < screenHeight) player1.y += paddleSpeed;

    if (IsKeyDown(KEY_UP) && player2.y > 0) player2.y -= paddleSpeed;
    if (IsKeyDown(KEY_DOWN) && player2.y + player2.height < screenHeight) player2.y += paddleSpeed;

    ballPosition.x += ballSpeed.x;
    ballPosition.y += ballSpeed.y;

    if (ballPosition.y - ballRadius <= 0 || ballPosition.y + ballRadius >= screenHeight)
        ballSpeed.y *= -1;

    if (CheckCollisionCircleRec(ballPosition, ballRadius, player1) && ballSpeed.x < 0)
        ballSpeed.x *= -1;
    if (CheckCollisionCircleRec(ballPosition, ballRadius, player2) && ballSpeed.x > 0)
        ballSpeed.x *= -1;

    if (ballPosition.x - ballRadius <= 0) {
        score2++;
        ballPosition = (Vector2){ screenWidth / 2, screenHeight / 2 };
        ballSpeed.x = -ballSpeed.x;
    }
    if (ballPosition.x + ballRadius >= screenWidth) {
        score1++;
        ballPosition = (Vector2){ screenWidth / 2, screenHeight / 2 };
        ballSpeed.x = -ballSpeed.x;
    }

    BeginDrawing();
        ClearBackground(BLACK);

        DrawCircleV(ballPosition, ballRadius, WHITE);
        DrawRectangleRec(player1, PURPLE);
        DrawRectangleRec(player2, GREEN);

        DrawText(TextFormat("%i", score1), 5, 20, 40, LIGHTGRAY);                   
        DrawText(TextFormat("%i", score2), screenWidth -20, 20, 40, LIGHTGRAY);     

    EndDrawing();
}