#include <iostream>
#include "editor/editor.h"
#include "raylib.h"
#include <raylib.h>
#include <rlImGui.h>

int main() {

  InitWindow(800, 800, "quokka engine");
  SetTargetFPS(60);
  rlImGuiSetup(true);
  Editor editor;

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(DARKGRAY);
    rlImGuiBegin();
    editor.Draw();
    rlImGuiEnd();
    EndDrawing();
  };
  CloseWindow();

  return 0;
}
