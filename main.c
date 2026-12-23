#include "raylib.h"
#include "rlTPCamera.h"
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
  int i = 0;
  int magnify = 0;
  Vector3 wall_1Pos = { 50.0f, 0.0f, 0.0f };
  Vector3 wall_2Pos = { -50.0f, 0.0f, 0.0f };
  Vector3 wall_3Pos = { 0.0f, 0.0f, 50.0f };
  Vector3 wall_4Pos = { 0.0f, 0.0f, -50.0f };
  bool jumping = false;
  bool flag_invert = false;
  Color a = { 11, 25, 87, 255 };
  Color b = { 125, 249, 255, 255 };
  InitWindow(screen_w, screen_h, "BIT_CRANK");
  silly = LoadFontEx("assets/augiepixel.ttf", 96, 0, 0);
  Model model = LoadModel("assets/model.obj");

  rlTPCamera camera = { 0 };
  rlTPCameraInit(&camera, 45.0f, (Vector3){ 0.0f, 0.0f, 0.0f });
  camera.ViewAngles.y = -45.0f * DEG2RAD;
  camera.MoveSpeed = (Vector3){ 10.0f, 10.0f, 10.0f };

  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    rlTPCameraUpdate(&camera);
    float camAngleDeg = camera.ViewAngles.x * RAD2DEG;

    if (flag_invert == true) {
      a = (Color){ 125, 249, 255, 255 };
      b = (Color){ 11, 25, 87, 255 };
    }
    else {
      a = (Color){ 11, 25, 87, 255 };
      b = (Color){ 125, 249, 255, 255 };
    }

    if (IsKeyDown(KEY_I)) {
      if (timer(0.05)) {
        if (IsKeyDown(KEY_I)) {
          if (flag_invert == false) {
            flag_invert = true;
          }
          else {
            flag_invert = false;
          }
        }
      }
    }

    if (IsKeyDown(KEY_SPACE) && !jumping) {
      jumping = true;
      i = 0;
      timer(-1.0f);
    }

    if (jumping && timer(0.01f)) {
      if (i < 18) {
        camera.CameraPosition.y += 3.0f / 18.0f;
      } else {
        camera.CameraPosition.y -= 3.0f / 18.0f;
      }

      i++;
      if (i == 36) {
        camera.CameraPosition.y = 0.0f;
        jumping = false;
      }
    }

    magnify = magnify + GetMouseWheelMove();
    if (magnify < 5) {
      magnify = 5;
    }
    if (magnify > 10) {
      magnify = 10;
    }
    camera.CameraPullbackDistance = magnify;

    if (camera.CameraPosition.x > wall_1Pos.x) {
      camera.CameraPosition.x = wall_1Pos.x - 2;
    }
    if (camera.CameraPosition.x < wall_2Pos.x) {
      camera.CameraPosition.x = wall_2Pos.x + 2;
    }
    if (camera.CameraPosition.z > wall_3Pos.z) {
      camera.CameraPosition.z = wall_3Pos.z - 2;
    }
    if (camera.CameraPosition.z < wall_4Pos.z) {
      camera.CameraPosition.z = wall_4Pos.z + 2;
    }

    BeginDrawing();
    ClearBackground(BLACK);
    DrawRectangle((screen_w - game_w) / 2, (screen_h - game_h) / 2, game_w, game_h, a);
    BeginScissorMode((screen_w - game_w) / 2, (screen_h - game_h) / 2, game_w, game_h);
    rlTPCameraBeginMode3D(&camera);
    DrawGrid(100, 1.0f);
    DrawModelEx(model, (Vector3){camera.CameraPosition.x, camera.CameraPosition.y, camera.CameraPosition.z}, (Vector3){0.0f, 1.0f, 0.0f}, camAngleDeg + 180.0f, (Vector3){1.0f, 1.0f, 1.0f}, b);
    DrawModelWiresEx(model, (Vector3){camera.CameraPosition.x, camera.CameraPosition.y, camera.CameraPosition.z}, (Vector3){0.0f, 1.0f, 0.0f}, camAngleDeg + 180.0f, (Vector3){1.01f, 1.01f, 1.01f}, a);
    rlTPCameraEndMode3D();
    EndScissorMode();
    EndDrawing();
  }

  UnloadModel(model);
  UnloadFont(silly);
  CloseWindow();
}
