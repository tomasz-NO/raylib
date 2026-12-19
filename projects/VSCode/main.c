#include "raylib.h"

int main() {

InitWindow(400, 240, "3DS Pong - Top Screen");
SetExitKey(KEY_START);
SetTargetFPS(60);
//ball
float ball_x = 200.0f;
float ball_y = 120.0f;
float ball_hspeed = 4.0f;
float ball_vspeed = 2.0f;

//Paddles
float paddle_x = 15.0f;
float paddle_y = 90.0f;
float paddle_width = 10.0f;
float paddle_height = 60.0f;
float paddle_vspeed = 4.0f;
float ai_paddle_x = 375.0f;
float ai_paddle_y = 90.0f;
float ai_paddle_vspeed = 2.4f;
int ai_score = 0;
int player_score = 0;

while (!WindowShouldClose()) {
    //Updates
    ball_x += ball_hspeed;
    ball_y += ball_vspeed;
    if (IsKeyDown(KEY_UP) && paddle_y > 0) {
        paddle_y -= paddle_vspeed;
    } else if (IsKeyDown(KEY_DOWN) && paddle_y < 240 - paddle_height) {
        paddle_y += paddle_vspeed;
    } 
    if (ai_paddle_y + paddle_height / 2 < ball_y && ai_paddle_y < 240 - paddle_height) {
        ai_paddle_y += ai_paddle_vspeed;
    } 
    else if (ai_paddle_y + paddle_height / 2 > ball_y && ai_paddle_y > 0) {
        ai_paddle_y -= ai_paddle_vspeed;
    }
    //Checks
    if (ball_y <= 0 || ball_y >= 240) {
        ball_vspeed *= -1;
    } if (ball_x >= 400) {
        ball_x = 200.0f;
        ball_y = 120.0f;
        ball_hspeed = 4.0f;
        ball_vspeed = 2.0f;
        ai_score += 1;
    } else if (ball_x <= 0) {
        ball_x = 200.0f;
        ball_y = 120.0f;
        ball_hspeed = 4.0f;
        ball_vspeed = 2.0f;
        player_score += 1;
    } if (CheckCollisionCircleRec({ ball_x, ball_y }, 5.0f, { paddle_x, paddle_y, paddle_width, paddle_height })) {
        ball_hspeed *= -1;
        ball_hspeed *= 1.02f;
        ball_vspeed *= 1.02f;
    } if (CheckCollisionCircleRec({ ball_x, ball_y }, 5.0f, { ai_paddle_x, ai_paddle_y, paddle_width, paddle_height })) {
        ball_hspeed *= -1;
        ball_hspeed *= 1.02f;
        ball_vspeed *= 1.02f;
    }
    //Graphics
    BeginDrawing();
        ClearBackground(BLACK);
        DrawCircle((int)ball_x, (int)ball_y, 5.0f, WHITE);
        DrawRectangle((int)paddle_x, (int)paddle_y, (int)paddle_width, (int)paddle_height, WHITE);
        DrawRectangle((int)ai_paddle_x, (int)ai_paddle_y, (int)paddle_width, (int)paddle_height, WHITE);
        DrawLine(200, 0, 200, 240, DARKGRAY);
        DrawText(TextFormat("%i", player_score), 160, 20, 30, WHITE);
        DrawText(TextFormat("%i", ai_score), 225, 20, 30, WHITE);
    EndDrawing();
}
CloseWindow();
return 0;
}
