#include "raylib.h"
#include "rlTPCamera.h"
#include <stdbool.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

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

float getHeight(float x, float z, float minY, float maxY) {
    float h = (sinf(x * 0.15f) * cosf(z * 0.15f) + 0.5f * sinf(x * 0.37f + z * 0.23f)) / 1.5f;
    return minY + (h + 1.0f) * 0.5f * (maxY - minY);
}

void drawGround(int px, int pz, int view, int world_size, float min_y, float max_y, Color b) {
    for (int x = px - view; x <= px + view; x++) {
        for (int z = pz - view; z <= pz + view; z++) {
            if (x < -world_size || x > world_size || z < -world_size || z > world_size) continue;
            float y = getHeight(x, z, min_y, max_y);
            if (x < world_size) DrawLine3D((Vector3){ x, y, z }, (Vector3){ x + 1, getHeight(x + 1, z, min_y, max_y), z }, b);
            if (z < world_size) DrawLine3D((Vector3){ x, y, z }, (Vector3){ x, getHeight(x, z + 1, min_y, max_y), z + 1 }, b);
        }
    }
}

int main (void) {
  srand(time(NULL));
  int screen_w = 960;
  int screen_h = 540;
  int game_w = 720;
  int game_h = 540;
  int i = 0;
  int magnify = 0;
  int world_size = 300;
  int view = 40;
  float min_y = -5.0f;
  float max_y = 8.0f;
  float jumpOffset = 0.0f;
  float modelAngle = 180.0f;
  Vector3 wall_1Pos = { (float)world_size, 0.0f, 0.0f };
  Vector3 wall_2Pos = { (float)-world_size, 0.0f, 0.0f };
  Vector3 wall_3Pos = { 0.0f, 0.0f, (float)world_size };
  Vector3 wall_4Pos = { 0.0f, 0.0f, (float)-world_size };
  bool jumping = false;
  bool flag_invert = false;
  Color a = { 11, 25, 87, 255 };
  Color b = { 125, 249, 255, 255 };
  int rng[999] = {};
  rng[0] = rand() % 245;
  rng[1] = rand() % 231;
  rng[2] = rand() % 169;
  rng[3] = rand() % 131;
  rng[4] = rand() % 7;
  InitWindow(screen_w, screen_h, "BIT_CRANK");
  silly = LoadFontEx("assets/augiepixel.ttf", 96, 0, 0);
  Model model = LoadModel("assets/model.obj");

  rlTPCamera camera = { 0 };
  rlTPCameraInit(&camera, 45.0f, (Vector3){ 0.0f, getHeight(0.0f, 0.0f, min_y, max_y), 0.0f });
  camera.ViewAngles.y = -45.0f * DEG2RAD;
  camera.MoveSpeed = (Vector3){ 10.0f, 10.0f, 10.0f };

  Camera3D cam2 = { {0, 15, 15}, {0, 0, 0}, {0, 1, 0}, 45, CAMERA_PERSPECTIVE };
  RenderTexture2D feed = LoadRenderTexture(100, 100);

  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    Vector3 oldPos = camera.CameraPosition;
    rlTPCameraUpdate(&camera);

    float moveX = camera.CameraPosition.x - oldPos.x;
    float moveZ = camera.CameraPosition.z - oldPos.z;
    if (moveX != 0.0f || moveZ != 0.0f) {
      modelAngle = atan2f(moveX, moveZ) * RAD2DEG;
    }

    if (flag_invert == true) {
      a = (Color){ rng[3], rng[4], 255, 255 };
      b = (Color){ rng[0], rng[1], rng[2], 255 };
    }
    else {
      b = (Color){ rng[3], rng[4], 255, 255 };
      a = (Color){ rng[0], rng[1], rng[2], 255 };
    }

    if (IsKeyPressed(KEY_I)) {
      rng[0] = rand() % 245;
      rng[1] = rand() % 231;
      rng[2] = rand() % 169;
      rng[3] = rand() % 131;
      rng[4] = rand() % 7;
      if (flag_invert == false) {
        flag_invert = true;
      }
      else {
        flag_invert = false;
      }
    }

    if (IsKeyDown(KEY_SPACE) && !jumping) {
      jumping = true;
      i = 0;
      timer(-1.0f);
    }

    if (jumping && timer(0.01f)) {
      if (i < 20) {
        jumpOffset += 6.0f / 20.0f;
      } else {
        jumpOffset -= 6.0f / 24.0f;
      }

      i++;
      if (i == 44) {
        jumpOffset = 0.0f;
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

    float newY = getHeight(camera.CameraPosition.x, camera.CameraPosition.z, min_y, max_y) + jumpOffset;
    float dy = newY - camera.CameraPosition.y;
    camera.CameraPosition.y = newY;
    camera.ViewCamera.target.y += dy;
    camera.ViewCamera.position.y += dy;

    cam2.position = (Vector3){ camera.CameraPosition.x, camera.CameraPosition.y + 40.0f, camera.CameraPosition.z + 0.1f };
    cam2.target = camera.CameraPosition;

    int px = (int)camera.CameraPosition.x;
    int pz = (int)camera.CameraPosition.z;

    BeginTextureMode(feed);
    ClearBackground(a);
    BeginMode3D(cam2);
    drawGround(px, pz, 20, world_size, min_y, max_y, b);
    DrawModelEx(model, camera.CameraPosition, (Vector3){0.0f, 1.0f, 0.0f}, modelAngle, (Vector3){1.0f, 1.0f, 1.0f}, b);
    EndMode3D();
    EndTextureMode();

    BeginDrawing();
    ClearBackground(BLACK);
    DrawRectangle((screen_w - game_w) / 2, (screen_h - game_h) / 2, game_w, game_h, a);
    BeginScissorMode((screen_w - game_w) / 2, (screen_h - game_h) / 2, game_w, game_h);
    rlTPCameraBeginMode3D(&camera);
    drawGround(px, pz, view, world_size, min_y, max_y, b);
    DrawModelEx(model, (Vector3){camera.CameraPosition.x, camera.CameraPosition.y, camera.CameraPosition.z}, (Vector3){0.0f, 1.0f, 0.0f}, modelAngle, (Vector3){1.0f, 1.0f, 1.0f}, b);
    DrawModelWiresEx(model, (Vector3){camera.CameraPosition.x, camera.CameraPosition.y, camera.CameraPosition.z}, (Vector3){0.0f, 1.0f, 0.0f}, modelAngle, (Vector3){1.01f, 1.01f, 1.01f}, a);
    rlTPCameraEndMode3D();
    EndScissorMode();
    DrawTextureRec(feed.texture, (Rectangle){ 0, 0, 100, -100 }, (Vector2){ 10, 10 }, WHITE);
    EndDrawing();
  }

  UnloadRenderTexture(feed);
  UnloadModel(model);
  UnloadFont(silly);
  CloseWindow();
}
