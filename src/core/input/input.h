#pragma once
#include <raylib.h>
#include <string>
#include <unordered_map>
#include <vector>

struct ActionState {
  bool pressed = false;
  bool justPressed = false;
  bool justReleased = false;
};

class Input {
public:
  Input();
  void Update();
  bool mouseCaptured = false;
  Vector2 look = {0.0f, 0.0f};

  bool IsActionPressed(const std::string &action) {
    return actions[action].pressed;
  };
  bool IsActionJustPressed(const std::string &action) {
    return actions[action].justPressed;
  };
  bool IsActionJustReleased(const std::string &action) {
    return actions[action].justReleased;
  };

  float GetAxis(const std::string &negativeAction,
                const std::string &positiveAction);

  Vector2 GetVector(const std::string &negativeX, const std::string &positiveX,
                    const std::string &negativeY, const std::string &positiveY);

  void CaptureMouse();
  void ReleaseMouse();

private:
  void HandleMouse();
  void HandleActions();
  std::unordered_map<std::string, std::vector<int>> bindings;
  std::unordered_map<std::string, ActionState> actions;
  bool wasCaptured = false;
  int ignoreFrames = 0;
};
