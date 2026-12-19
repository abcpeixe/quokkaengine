#include "core/input/input.h"
#include <raylib.h>
#include <raymath.h>
#include <string>

void Input::HandleMouse() {
  mouseCaptured = IsCursorHidden();
  if (!mouseCaptured && !wasCaptured)
    ignoreFrames = 6;
  wasCaptured = mouseCaptured;

  if (mouseCaptured && ignoreFrames == 0 && !IsWindowResized())
    look = GetMouseDelta();

  else {
    look = {0.0f, 0.0f};
  }

  if (ignoreFrames > 0)
    ignoreFrames--;
}

void UpdateAction(ActionState &action, bool isDown) {
  action.justPressed = isDown && !action.pressed;
  action.justReleased = !isDown && action.pressed;
  action.pressed = isDown;
}

Input::Input() {
  bindings["StrafeLeft"] = {KEY_A};
  bindings["StrafeRight"] = {KEY_D};
  bindings["MoveForward"] = {KEY_W, KEY_UP};
  bindings["MoveBack"] = {KEY_S, KEY_DOWN};
  bindings["TurnLeft"] = {KEY_LEFT};
  bindings["TurnRight"] = {KEY_RIGHT};
  bindings["Jump"] = {KEY_SPACE};
  bindings["Crouch"] = {KEY_LEFT_SHIFT};
  bindings["Sprint"] = {KEY_Q, KEY_LEFT_CONTROL};
  // editor
  bindings["PlayGame"] = {KEY_F5};
  bindings["PlayCurrentScene"] = {KEY_F6};
  bindings["StopRuntime"] = {KEY_F8};
}

void Input::Update() {
  HandleMouse();
  HandleActions();
}

void Input::HandleActions() {
  for (const auto &[name, keys] : bindings) {
    bool isDown = false;

    for (int key : keys) {
      if (IsKeyDown(key)) {
        isDown = true;
      }
    }

    UpdateAction(actions[name], isDown);
  }
}

float Input::GetAxis(const std::string &negativeAction,
                     const std::string &positiveAction) {
  return IsActionPressed(positiveAction) - IsActionPressed(negativeAction);
}

Vector2 Input::GetVector(const std::string &negativeX,
                         const std::string &positiveX,
                         const std::string &negativeY,
                         const std::string &positiveY) {
  return Vector2Normalize(
      {GetAxis(negativeX, positiveX), GetAxis(negativeY, positiveY)});
}
