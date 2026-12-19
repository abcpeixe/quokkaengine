#include "core/nodes/raycasting_camera.h"
#include "core/nodes/node.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>

void RaycastingCamera::RayCasting(Vector2 resolution) {
  const int screenW = resolution.x;
  const int screenH = resolution.y;
  const int halfH = (screenH / 2);

  const Vector2 camPosition = GetGlobalPosition();
  const float camAngle = GetGlobalRotation() * DEG2RAD;
  const float fovRad = fov * DEG2RAD;
  const float increment = fovRad / static_cast<float>(screenW);

  constexpr int maxSteps = 4096;

  float rayAngle = camAngle - fovRad / 2.0f;
  for (int x = 0; x < screenW; ++x, rayAngle += increment) {
    const float stepX = std::cos(rayAngle) / precision;
    const float stepY = std::sin(rayAngle) / precision;

    Vector2 ray = camPosition;
    int wall = 0;
    for (int i = 0; i < maxSteps && wall == 0; ++i) {
      ray.x += stepX;
      ray.y += stepY;
      wall = map->GetCell(static_cast<int>(std::floor(ray.x)),
                          static_cast<int>(std::floor(ray.y)));
    }
    if (wall == 0)
      continue; // pula a coluna inteira caso não encontre parede, o que não
                // acontece nem fora do mapa porque getcell retorna 1 fora da
                // imagem map

    float distance = std::hypot(ray.x - camPosition.x, ray.y - camPosition.y);
    distance *= std::cos(rayAngle - camAngle); // fisheye correction

    const int wallH = static_cast<int>(std::min(
        static_cast<float>(halfH), static_cast<float>(halfH) / distance));

    DrawLine(x, 0, x, halfH - wallH + yShearingOffset, BLACK); // teto
    DrawLine(x, halfH - wallH + yShearingOffset, x, halfH + wallH,
             ColorBrightness(
                 RED, -std::clamp(distance / 12.0f, 0.0f, 1.0f))); // parede
    DrawLine(x, halfH + wallH + yShearingOffset, x, screenH, DARKGREEN);
  }
}

void RaycastingCamera::InputUpdate(Input &input) {
  yShearingOffset -= input.look.y;
};
