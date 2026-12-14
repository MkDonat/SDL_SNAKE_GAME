// SDL3
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_keycode.h>
// CXX
#include <vector>
#include <string>

// #include "commun.hpp"

struct APPSTATE{
  // App Meta-datas
  std::string appname{"snake"};
  std::string appversion{"0.0.1"};
  std::string appidentifier{"game.snake.cm"};

  // Delta Time
  Uint64 now{SDL_GetPerformanceCounter()};
  Uint64 last{0U};
  double deltaTime{0.0f};

  // Window
  SDL_Window *window = NULL;
  std::string title = "Snake";
  int width = 959; // default: 720U - psvita: 960
  int height = 544;// default: 468U - psvita: 544

  // Renderer
  SDL_Renderer *renderer = NULL;
  const char *renderer_backend_name = NULL;

  // Game
  bool bPerformAnUpdate{false};

  // Game commands
  uint32_t UP{SDLK_W};
  uint32_t DOWN{SDLK_S};
  uint32_t LEFT{SDLK_A};
  uint32_t RIGHT{SDLK_D};
  uint32_t PAUSE{SDLK_P};

  // Game rules
  Uint32 GameUpdateTimerTimeOutPeriod{170};//ms

  // Input Buffer
  std::vector<SDL_Keycode> iBuffer{};
  int iBuffer_max_size{2}; // 2 is good
  // Snake
  std::vector<SDL_FPoint>snake_points{};
  SDL_FPoint snake_direction{.0,.0};

  // Frect
  SDL_FRect frect{};

  // Grid
  float GridPortionX{7}; // %
  float GridPortionY{
    GridPortionX * 1.5f
  }; // %
  float GridCellWidth{};
  float GridCellHeight{};
  SDL_FPoint GridOffset{
    .0f,.0f
  };
  int GridNbrX{};
  int GridNbrY{};

  // functions
  void InputToDirection(
    SDL_Keycode key,
    SDL_FPoint &direction
  );

  void ValidateInputkey(
    SDL_Keycode &key
  );

  SDL_FPoint GameToGlobalPosition(
    SDL_FPoint game_position
  );

  void SnakeNextPosition(
    std::vector<SDL_FPoint> &points
  );

  void GameUpdates(bool &condition);
};