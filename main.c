#include "raylib.h"
#include "raymath.h"
#include "rlTPCamera.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void makeMap(int ws, float lo, float hi);
float getY(float x, float z, int ws);
void drawMap(int cx, int cz, int r, int ws, Color col);
float getAng(Vector3 pv, Vector3 cu, float ang);
void stepCol(rlTPCamera *c, Vector3 pv, Vector3 *sq, int n, int ws, bool *j, int *ti, float *jh);
void initMini(void);
void renderMini(rlTPCamera *c, Model m, float ang, int ws, Vector3 *sq, int n, Vector3 en, Color bg, Color fg, Color cc, Color ec);
void drawMini(void);
void freeMini(void);

Font silly;

bool timer(float seconds) {
  static float t = 0.0f; // remembers t value between frames
  if (seconds < 0.0f) {  // negative value resets the timer
    t = 0.0f;
    return false;
  }
  t = t + GetFrameTime(); // adds last frame's time
  if (t >= seconds) {
    t = 0.0f;
    return true;
  }
  return false;
}

int main(void) {
  srand(time(NULL)); // seeds random at launch
  int screen_w = 960;
  int screen_h = 540;
  int game_w = 720;
  int game_h = 540;
  int i = 0;
  int magnify = 0;
  int world_size = 300; // map runs -300 to +300
  int drawRadius = 40;  // tiles drawn around player
  Vector3 square_loc[9999] = {0};
  Vector3 enemy_loc[9999] = {0};
  int square_loc_helper = 0;
  float terrainMinY = -5.0f;
  float terrainMaxY = 8.0f;
  float jumpHeight = 0.0f; // height above where we jumped from
  float playerFacingAngle = 180.0f;
  Vector3 wall_1Pos = {(float)world_size, 0.0f, 0.0f};
  Vector3 wall_2Pos = {(float)-world_size, 0.0f, 0.0f};
  Vector3 wall_3Pos = {0.0f, 0.0f, (float)world_size};
  Vector3 wall_4Pos = {0.0f, 0.0f, (float)-world_size};
  bool jumping = false;
  bool flag_invert = false;
  Color a = {11, 25, 87, 255};
  Color b = {125, 249, 255, 255};
  Color c = {120, 240, 250, 255};
  Color d = {100, 150, 200, 255};
  int rng[999] = {};
  rng[0] = rand() % 245; // starting color offsets
  rng[1] = rand() % 231;
  rng[2] = rand() % 169;
  rng[3] = rand() % 131;
  rng[4] = rand() % 7;

  makeMap(world_size, terrainMinY, terrainMaxY);

  for (int x = 0; x <= world_size * 2; x = x + 1) {
    for (int z = 0; z <= world_size * 2; z = z + 1) {
      rng[5] = rand() % 5000;
      if (rng[5] == 1 && square_loc_helper < 9999) {
        float xf = (float)(x - world_size);
        float zf = (float)(z - world_size);
        square_loc[square_loc_helper] = (Vector3){xf, -2.0f, zf};
        square_loc_helper = square_loc_helper + 1;
      }
    }
  }

  InitWindow(screen_w, screen_h, "BIT_CRANK");
  silly = LoadFontEx("assets/augiepixel.ttf", 96, 0, 0);
  Model model = LoadModel("assets/model.obj");

  rlTPCamera camera = {0};
  rlTPCameraInit(&camera, 45.0f,
                 (Vector3){0.0f, getY(0.0f, 0.0f, world_size), 0.0f});
  camera.ViewAngles.y = -45.0f * DEG2RAD;
  camera.MoveSpeed = (Vector3){10.0f, 10.0f, 10.0f};
  enemy_loc[0] = (Vector3){10.0f, getY(10.0f, 5.0f, world_size) + 1.0f, 5.0f};
  initMini();

  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    Vector3 prevPlayerPos = camera.CameraPosition;
    rlTPCameraUpdate(&camera);
    playerFacingAngle = getAng(prevPlayerPos, camera.CameraPosition, playerFacingAngle);

    if (flag_invert == true) {
      a = (Color){11 + rng[3], 25 + rng[4], 255, 255};
      b = (Color){87 + rng[0], 125 + rng[1], 249 + rng[2], 255};
    } else {
      b = (Color){11 + rng[3], 25 + rng[4], 255, 255};
      a = (Color){87 + rng[0], 125 + rng[1], 249 + rng[2], 255};
    }

    if (b.r + b.g + b.b > 250) {
      c = (Color){b.r / 2, b.g / 2, b.b / 2, 255};
    } else {
      c = (Color){(b.r + 255) / 2, (b.g + 255) / 2, (b.b + 255) / 2, 255};
    }

    Vector3 hsv_a = ColorToHSV(a);
    Vector3 hsv_b = ColorToHSV(b);

    float low = hsv_a.x;
    float high = hsv_b.x;
    if (low > high) {
      low = hsv_b.x;
      high = hsv_a.x;
    }

    float gap = high - low;
    float d_hue = 0.0f;
    if (gap > 180.0f) {
      d_hue = low + (gap / 2.0f);
    } else {
      d_hue = high + ((360.0f - gap) / 2.0f);
      if (d_hue >= 360.0f) {
        d_hue = d_hue - 360.0f;
      }
    }

    d = ColorFromHSV(d_hue, 1.0f, 1.0f);

    if (IsKeyPressed(KEY_I)) { // fires only once per tap
      rng[0] = rand() % 245;
      rng[1] = rand() % 231;
      rng[2] = rand() % 169;
      rng[3] = rand() % 131;
      rng[4] = rand() % 7;
      if (flag_invert == false) {
        flag_invert = true;
      } else {
        flag_invert = false;
      }
    }

    if (IsKeyDown(KEY_SPACE) && jumping == false) {
      jumping = true;
      i = 0;
      timer(-1.0f); // reset timer for jump
    }

    if (jumping == true && timer(0.01f)) {
      if (i < 20) { // go up 6 units in 20 ticks
        jumpHeight = jumpHeight + (6.0f / 20.0f);
      } else { // fall down until hitting ground or a cube
        jumpHeight = jumpHeight - (6.0f / 24.0f);
      }

      i = i + 1;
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

    stepCol(&camera, prevPlayerPos, square_loc, square_loc_helper, world_size,
            &jumping, &i, &jumpHeight);

    float enemy_dist = Vector3Distance(enemy_loc[0], camera.CameraPosition);
    if (enemy_dist > 2.0f && enemy_dist < 40.0f) {
      float x_dif = camera.CameraPosition.x - enemy_loc[0].x;
      bool x_neg = false;
      if (x_dif < 0.0f) {
        x_dif = x_dif * -1.0f;
        x_neg = true;
      }
      float y_dif = camera.CameraPosition.y - enemy_loc[0].y;
      bool y_neg = false;
      if (y_dif < 0.0f) {
        y_dif = y_dif * -1.0f;
        y_neg = true;
      }
      float z_dif = camera.CameraPosition.z - enemy_loc[0].z;
      bool z_neg = false;
      if (z_dif < 0.0f) {
        z_dif = z_dif * -1.0f;
        z_neg = true;
      }

      if (x_dif > y_dif) {
        if (z_dif > x_dif) {
          if (z_neg == false) {
            enemy_loc[0].z = enemy_loc[0].z + 0.2f;
          } else {
            enemy_loc[0].z = enemy_loc[0].z - 0.2f;
          }
        } else {
          if (x_neg == false) {
            enemy_loc[0].x = enemy_loc[0].x + 0.2f;
          } else {
            enemy_loc[0].x = enemy_loc[0].x - 0.2f;
          }
        }
      } else {
        if (z_dif > y_dif) {
          if (z_neg == false) {
            enemy_loc[0].z = enemy_loc[0].z + 0.2f;
          } else {
            enemy_loc[0].z = enemy_loc[0].z - 0.2f;
          }
        } else {
          if (y_neg == false) {
            enemy_loc[0].y = enemy_loc[0].y + 0.2f;
          } else {
            enemy_loc[0].y = enemy_loc[0].y - 0.2f;
          }
        }
      }
    }

    renderMini(&camera, model, playerFacingAngle, world_size, square_loc,
               square_loc_helper, enemy_loc[0], a, b, c, d);

    int playerGridX = (int)camera.CameraPosition.x;
    int playerGridZ = (int)camera.CameraPosition.z;

    BeginDrawing();
    ClearBackground(BLACK);
    DrawRectangle((screen_w - game_w) / 2, (screen_h - game_h) / 2, game_w,
                  game_h, a);
    BeginScissorMode((screen_w - game_w) / 2, (screen_h - game_h) / 2, game_w,
                     game_h); // clip drawing to game box
    rlTPCameraBeginMode3D(&camera);
    drawMap(playerGridX, playerGridZ, drawRadius, world_size, b);
    for (int s = 0; s < square_loc_helper; s = s + 1) {
      float sx = square_loc[s].x;
      float sz = square_loc[s].z;

      if (sx >= playerGridX - drawRadius && sx <= playerGridX + drawRadius &&
          sz >= playerGridZ - drawRadius && sz <= playerGridZ + drawRadius) {
        float sy = getY(sx, sz, world_size);
        DrawCube((Vector3){sx, sy + 0.5f, sz}, 10.0f, 6.0f, 10.0f, c);
        DrawCubeWires((Vector3){sx, sy + 0.5f, sz}, 10.06f, 6.06f, 10.06f, a);
      }
    }
    DrawCube(enemy_loc[0], 5.0f, 2.0f, 5.0f, d);
    DrawCubeWires(enemy_loc[0], 5.05f, 2.05f, 5.05f, a);
    DrawModelEx(model,
                (Vector3){camera.CameraPosition.x, camera.CameraPosition.y,
                          camera.CameraPosition.z},
                (Vector3){0.0f, 1.0f, 0.0f}, playerFacingAngle,
                (Vector3){1.0f, 1.0f, 1.0f}, b);
    DrawModelWiresEx(model,
                     (Vector3){camera.CameraPosition.x, camera.CameraPosition.y,
                               camera.CameraPosition.z},
                     (Vector3){0.0f, 1.0f, 0.0f}, playerFacingAngle,
                     (Vector3){1.01f, 1.01f, 1.01f},
                     a); // tiny scale stops flicker
    rlTPCameraEndMode3D();
    EndScissorMode();
    drawMini();
    EndDrawing();
  }

  freeMini();
  UnloadModel(model);
  UnloadFont(silly);
  CloseWindow();
}
