#include "raylib.h"
#include "rlTPCamera.h"
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

static float t[601][601];
static Camera3D mc;
static RenderTexture2D mt;
static float foot = 0; static bool gotF = false;

void makeMap(int ws, float lo, float hi) {
  for (int x = 0; x <= ws * 2; x++) for (int z = 0; z <= ws * 2; z++)
    t[x][z] = lo + ((rand() % 101) / 100.0f) * (hi - lo);
  for (int p = 0; p < 4; p++) for (int x = 1; x < ws * 2; x++) for (int z = 1; z < ws * 2; z++)
    t[x][z] = (t[x][z] + t[x+1][z] + t[x-1][z] + t[x][z+1] + t[x][z-1]) / 5.0f;
}

float getY(float x, float z, int ws) {
  int gx = (int)x + ws, gz = (int)z + ws, m = ws * 2;
  gx = gx < 0 ? 0 : (gx > m ? m : gx);
  gz = gz < 0 ? 0 : (gz > m ? m : gz);
  return t[gx][gz];
}

void drawMap(int cx, int cz, int r, int ws, Color col) {
  for (int x = cx - r; x <= cx + r; x++) for (int z = cz - r; z <= cz + r; z++) {
    if (x < -ws || x > ws || z < -ws || z > ws) continue;
    float y = getY((float)x, (float)z, ws);
    if (x < ws) DrawLine3D((Vector3){x, y, z}, (Vector3){x + 1, getY((float)(x + 1), (float)z, ws), z}, col);
    if (z < ws) DrawLine3D((Vector3){x, y, z}, (Vector3){x, getY((float)x, (float)(z + 1), ws), z + 1}, col);
  }
}

float getAng(Vector3 pv, Vector3 cu, float ang) {
  float dx = cu.x - pv.x, dz = cu.z - pv.z;
  return (dx || dz) ? atan2f(dx, dz) * RAD2DEG : ang;
}

void stepCol(rlTPCamera *c, Vector3 pv, Vector3 *sq, int n, int ws, bool *j, int *ti, float *jh) {
  static bool wj = false; static float jsy = 0;
  float bx = c->CameraPosition.x, bz = c->CameraPosition.z, e = 6.0f, ct = -9999.0f;
  for (int s = 0; s < n; s++) {
    float sx = sq[s].x, sz = sq[s].z, top = getY(sx, sz, ws) + 3.5f + foot;
    if (c->CameraPosition.x > sx - e && c->CameraPosition.x < sx + e &&
        c->CameraPosition.z > sz - e && c->CameraPosition.z < sz + e) {
      if (pv.y >= top - 0.1f) { if (top > ct) ct = top; }
      else if (pv.x <= sx - e) c->CameraPosition.x = sx - e;
      else if (pv.x >= sx + e) c->CameraPosition.x = sx + e;
      else if (pv.z <= sz - e) c->CameraPosition.z = sz - e;
      else if (pv.z >= sz + e) c->CameraPosition.z = sz + e;
      else c->CameraPosition.x = sx - e;
    }
  }
  float px = c->CameraPosition.x - bx, pz = c->CameraPosition.z - bz;
  c->ViewCamera.target.x += px; c->ViewCamera.position.x += px;
  c->ViewCamera.target.z += pz; c->ViewCamera.position.z += pz;
  float fy = getY(c->CameraPosition.x, c->CameraPosition.z, ws);
  if (ct > fy) fy = ct;
  if (!*j && c->CameraPosition.y > fy + 1.0f) { *j = true; *ti = 20; *jh = 0; jsy = c->CameraPosition.y; }
  else if (*j && !wj) jsy = c->CameraPosition.y;
  float ty = fy;
  if (*j) {
    ty = jsy + *jh;
    if (ty <= fy) { ty = fy; if (*ti >= 20) { *jh = 0; *j = false; } }
  }
  float dy = ty - c->CameraPosition.y;
  c->CameraPosition.y = ty;
  c->ViewCamera.target.y += dy; c->ViewCamera.position.y += dy;
  wj = *j;
}

void initMini(void) {
  mc = (Camera3D){{0, 15, 15}, {0, 0, 0}, {0, 1, 0}, 45, CAMERA_PERSPECTIVE};
  mt = LoadRenderTexture(100, 100);
}

void renderMini(rlTPCamera *c, Model m, float ang, int ws, Vector3 *sq, int n, Vector3 en, Color bg, Color fg, Color cc, Color ec) {
  if (!gotF) { float mby = -GetModelBoundingBox(m).min.y; foot = mby > 0 ? mby : 0; gotF = true; }
  Vector3 p = c->CameraPosition;
  mc.position = (Vector3){p.x, p.y + 40.0f, p.z + 0.1f};
  mc.target = p;
  BeginTextureMode(mt); ClearBackground(bg); BeginMode3D(mc);
  drawMap((int)p.x, (int)p.z, 20, ws, fg);
  for (int s = 0; s < n; s++) {
    float sx = sq[s].x, sz = sq[s].z;
    if (sx >= p.x - 20 && sx <= p.x + 20 && sz >= p.z - 20 && sz <= p.z + 20) {
      Vector3 cp = {sx, getY(sx, sz, ws) + 0.5f, sz};
      DrawCube(cp, 10.0f, 6.0f, 10.0f, cc);
      DrawCubeWires(cp, 10.06f, 6.06f, 10.06f, bg);
    }
  }
  if (en.x >= p.x - 20 && en.x <= p.x + 20 && en.z >= p.z - 20 && en.z <= p.z + 20) {
    DrawCube(en, 5.0f, 2.0f, 5.0f, ec);
    DrawCubeWires(en, 5.05f, 2.05f, 5.05f, bg);
  }
  DrawModelEx(m, p, (Vector3){0, 1, 0}, ang, (Vector3){1, 1, 1}, fg);
  EndMode3D(); EndTextureMode();
}

void drawMini(void) { DrawTextureRec(mt.texture, (Rectangle){0, 0, 100, -100}, (Vector2){10, 10}, WHITE); }
void freeMini(void) { UnloadRenderTexture(mt); }
