#include "core/runtime/runtime.h"
#include "SDL3/SDL_error.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_oldnames.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_stdinc.h"
#include "SDL3/SDL_video.h"
#include "core/input/input.h"
#include "core/nodes/viewport.h"
#include "raylib.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <exception>

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

static int Init(const char *title, int w, int h) {
  int ret = SDL_Init(SDL_INIT_VIDEO);
  if (ret < 0) {
    SDL_Log("SDL_Init() Error: %s", SDL_GetError());
    return -1;
  }

  window = SDL_CreateWindow(title, w, h, 0);
  if (!window) {
    SDL_Log("SDL_CreateWindow() Error: %s", SDL_GetError());
    return -1;
  }

  renderer = SDL_CreateRenderer(window, NULL);
  if (!renderer) {
    SDL_Log("SDL_CreateRenderer() Error: %s", SDL_GetError());
    return -1;
  }

  return 0;
}

static void Start() {
  SDL_Event event;
  bool running = true;

  while (running) {
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT:
        running = false;
        break;
      case SDL_EVENT_KEY_DOWN:
        if (event.key.key == SDLK_ESCAPE) {
          running = false;
          break;
        }
      }
    }
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
  }
}

static void Terminate() {
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

void Runtime::Start(const Scene &scene, Viewport &viewport) {
  runtimeScene = scene.GetRoot();
  mainView = &viewport;
}

void Runtime::BeginWindow(int width, int height, std::string title,
                          int targetFPS) {
  int ret = Init(title.c_str(), width, height);
}

void Runtime::Run() {
  float delta = GetFrameTime();
  input.Update();
  runtimeScene->InputUpdateTree(input);
  runtimeScene->UpdateTree(delta);
};

RenderTexture2D Runtime::RunEmbedded(float delta, int viewX, int viewY) {
  input.Update();
  runtimeScene->InputUpdateTree(input);
  runtimeScene->UpdateTree(delta);
  mainView->Resize(viewX, viewY);
  mainView->BeginRenderView();
  runtimeScene->DrawTree();
  mainView->EndRenderView();
  return mainView->GetRenderTexture();
}

void Runtime::Shutdown() { Terminate(); }
