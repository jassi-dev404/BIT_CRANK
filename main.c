#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>

Font silly;

bool timer(float seconds) {
    static float t = 0.0f;
    if (seconds < 0.0f) { t = 0.0f; return false; }
    t += GetFrameTime();
    if (t >= seconds) {
        t = 0.0f;
        return true;
    }
    return false;
}

int main (void) {
  int screen_w = 960;
  int screen_h = 540;
  int game_w = 720;
  int game_h = 540;
  bool flag_invert = false;
  Color a = { 11, 25, 87, 255 };
  Color b = { 125, 249, 255, 255 };
  InitWindow(screen_w, screen_h, "CRANK_11");
  silly = LoadFontEx("assets/augiepixel.ttf", 96, 0, 0);
  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    if (flag_invert == true) {
      a = (Color){ 125, 249, 255, 255 };
      b = (Color){ 11, 25, 87, 255 };
    }
    else {
      a = (Color){ 11, 25, 87, 255 };
      b = (Color){ 125, 249, 255, 255 };
    }
    if (IsKeyDown(KEY_SPACE)) {
      if (timer(0.05)) {
        if (IsKeyDown(KEY_SPACE)) {
          if (flag_invert == false) {
            flag_invert = true;
          }
          else {
            flag_invert = false;
          }
        }
      }
    }
    BeginDrawing();
    ClearBackground(b);
    EndDrawing();
  }
  UnloadFont(silly);
  CloseWindow();
}
