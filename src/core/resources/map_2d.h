#pragma once
#include <cstdint>
#include <raylib.h>
#include <stdexcept>
#include <string>
#include <vector>

struct Map2D {
  int width = 0;
  int height = 0;
  std::vector<uint8_t> cells;

  int GetCell(int x, int y) const {
    if (x < 0 || y < 0 || x >= width || y >= height)
      return 1; // fora do mapa = parede
    return cells[y * width +
                 x]; // como se estivesse acessando uma matriz com x e y
  }
};

inline Map2D loadMapFromImage(const std::string &path) {
  Image img = LoadImage(path.c_str());
  if (img.data == nullptr) {
    throw std::runtime_error("falha ao carregar: " + path);
  }

  Color *pixels = LoadImageColors(img);

  Map2D map;
  map.width = img.width;
  map.height = img.height;
  map.cells.resize(static_cast<size_t>(img.width) * img.height);

  for (int i = 0; i < img.width * img.height; ++i) {
    map.cells[i] =
        pixels[i].r == 0 ? 1 : 0; // armazena num vetor de 1 dimensao, mas no
                                  // getcell tem como acessar por coordenada
  }

  UnloadImageColors(pixels);
  UnloadImage(img);
  return map;
}
