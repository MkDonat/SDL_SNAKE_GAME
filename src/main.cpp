// SDL3
#define SDL_MAIN_USE_CALLBACKS 1
// #include <SDL3/SDL_rect.h>
// #include <SDL3/SDL_render.h>
// #include <SDL3/SDL_stdinc.h>
// #include <SDL3/SDL_video.h>
// #include <SDL3/SDL.h>
// #include <SDL3/SDL_main.h>
// #include <SDL3/SDL_timer.h>
// #include <SDL3/SDL_keycode.h>
// CXX
#include <cmath>
// #include <vector>
// #include <string>
// #include <cmath>
// APP
#include "appstate.hpp"

#define RENDER_GRID 1
#define SHOW_INPUTS 0


Uint32 GameUpdateTimerTimeOut(
  void *userdata,
  SDL_TimerID timerID,
  Uint32 interval
){
  APPSTATE* app_state = {
    static_cast<APPSTATE *>(userdata)
  };
  app_state->bPerformAnUpdate={true};
  return interval;
}

SDL_AppResult SDL_AppInit(
  void **appstate, int argc, char *argv[]
){

  APPSTATE *app_state = new APPSTATE();
  *appstate = static_cast<void *>(app_state);

  // SDL_Log("RENDERERS LIST:");
  // for(int i = 0; i<=SDL_GetNumRenderDrivers()-1; i++){
  //     SDL_Log("%d- %s",i,SDL_GetRenderDriver(i));
  // }

#ifdef SDL_PLATFORM_VITA
  SDL_SetHint(SDL_HINT_VITA_RESOLUTION, "720");
  SDL_SetHint(SDL_HINT_VITA_PVR_OPENGL, "1");
  SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
  SDL_SetHint(SDL_HINT_VITA_ENABLE_FRONT_TOUCH, "0");
  SDL_SetHint(SDL_HINT_VITA_ENABLE_BACK_TOUCH, "0");
#endif

  if(!SDL_Init(SDL_INIT_VIDEO)){
    SDL_SetError(
      "VIDEO INIT FAILED: %s", 
      SDL_GetError()
    );
  }

	if(!SDL_Init(SDL_INIT_GAMEPAD)){
    SDL_SetError(
      "GAMEPAD INIT FAILLED: %s", 
      SDL_GetError()
    );
	}

  if(
     !SDL_SetAppMetadata(
	    app_state->appname.c_str(),
	    app_state->appversion.c_str(),
	    app_state->appidentifier.c_str()
     )
  ){
	  SDL_Log(
	    "SET METADATA FAILED: %s", 
	    SDL_GetError()
	  );
	}

  //WINDOW
  app_state->window = SDL_CreateWindow(
    app_state-> title.c_str(),
    app_state->width,
    app_state->height,
    //SDL_WINDOW_MAXIMIZED
    SDL_WINDOW_RESIZABLE
    |SDL_WINDOW_ALWAYS_ON_TOP
    //|SDL_WINDOW_BORDERLESS
  );
  if(app_state->window==NULL){
    SDL_Log(
      "WINDOW CREATION FAILED: %s",
      SDL_GetError()
    );
  }

  //RENDERER
  app_state-> renderer = SDL_CreateRenderer(
    app_state-> window,
    app_state-> renderer_backend_name
  );
  if(app_state->renderer==NULL){
    SDL_Log(
      "RENDERER CREATION FAILLED: %s", 
      SDL_GetError()
    );
  }

  // Backend name
  SDL_Log(
    "RENDERER: %s", 
    SDL_GetRendererName(
      app_state->renderer
    )
  );

  // iBuffer init
  app_state->iBuffer.reserve(
    app_state->iBuffer_max_size
  );
  app_state->iBuffer.resize(
    app_state->iBuffer_max_size
  );

  // Grid init
  app_state->GridCellWidth = {
    static_cast<float>(app_state->width) *
    app_state->GridPortionX/100.0f 
  };
  app_state->GridCellWidth =
    std::trunc(app_state->GridCellWidth);
  
    app_state->GridCellHeight = {
    static_cast<float>(app_state->height) *
    app_state->GridPortionY/100.0f 
  };
  app_state->GridCellHeight = 
    std::trunc(app_state->GridCellHeight);

  app_state->GridNbrX = {
    app_state->width /
    static_cast<int>(app_state->GridCellWidth)
  };
  app_state->GridNbrY = {
    app_state->height /
    static_cast<int>(app_state->GridCellHeight)
  };

  app_state->GridOffset.x = {
    static_cast<float>(
      app_state->width) - 
      app_state->GridNbrX * 
      app_state->GridCellWidth
  };
  app_state->GridOffset.y = {
    static_cast<float>(
      app_state->height) - 
      app_state->GridNbrY * 
      app_state->GridCellHeight
  };

  // Frect init
  app_state->frect.w = app_state->GridCellWidth;
  app_state->frect.h = app_state->GridCellHeight;
  
  // Game update timer init
  SDL_AddTimer(
    app_state->GameUpdateTimerTimeOutPeriod,
    GameUpdateTimerTimeOut,
    app_state
  );

  // Snake default points init
  app_state->snake_points.push_back(
    (SDL_FPoint){2.0f,0.0f}
  );
  app_state->snake_points.push_back(
    (SDL_FPoint){1.0f,0.0f}
  );
  app_state->snake_points.push_back(
    (SDL_FPoint){0.0f,0.0f}
  );

  // Direction init
  app_state->iBuffer[0] = {
    app_state->RIGHT
  };
  app_state->iBuffer[1] = {
    app_state->RIGHT
  };


  return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppEvent(
  void *appstate, SDL_Event *event
){

  APPSTATE *app_state{
    static_cast<APPSTATE*>(appstate)
  };

  switch(event->type){
    case SDL_EVENT_GAMEPAD_ADDED:
      SDL_Log("GAMEPAD REMOVED");
    break;
    case SDL_EVENT_GAMEPAD_REMOVED:
      SDL_Log("GAMEPAD REMOVED");
    break;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
      // XBOX CONTROLLER
    break;
    case SDL_EVENT_GAMEPAD_BUTTON_UP:
      // XBOX CONTROLLER
    break;
    case SDL_EVENT_KEY_DOWN:
      if(event->key.key == SDLK_ESCAPE){
        return SDL_APP_SUCCESS;
      }
      if(
        app_state->iBuffer.size() <
        app_state->iBuffer_max_size + 1
      ){
        SDL_Keycode Key{event->key.key};
        app_state->ValidateInputkey(Key);
        app_state->iBuffer.push_back(
          Key
        );
      }
    break;
    case SDL_EVENT_KEY_UP:
    break;
    case SDL_EVENT_QUIT:
    return SDL_APP_SUCCESS;
    break;
    default:
    break;
  }

	return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppIterate(void *appstate){

  APPSTATE *app_state{
    static_cast<APPSTATE*>(appstate)
  };
  // GAME UPDATES
  // delta time calculations
  // app_state->last = app_state->now;
  // app_state->now = SDL_GetPerformanceCounter();
  // app_state->deltaTime = {
  //   static_cast<double>(
  //     (app_state->now - app_state->last) * 1.0 \
  //     / SDL_GetPerformanceFrequency()
  //   )
  // };
  // Auto scale
  SDL_SetRenderLogicalPresentation(
    app_state->renderer, 
    app_state->width, 
    app_state->height, 
    SDL_LOGICAL_PRESENTATION_LETTERBOX
  );
  // Grid Varriables update
  float GridCellWidth = app_state->GridCellWidth;
  float GridCellHeight = app_state->GridCellHeight;
  float GridOffsetX = app_state->GridOffset.x/2.0f;
  float GridOffsetY = app_state->GridOffset.y/2.0f;
  int GridNbrX = app_state->GridNbrX;
  int GridNbrY = app_state->GridNbrY;
  // Retrieve inputs and convert
  Uint32 cmd{
    app_state->iBuffer[0]
  };
  app_state->InputToDirection(
    cmd,
    app_state->snake_direction  
  );
#if SHOW_INPUTS
  std::string cmd_str{""};
  if(cmd==app_state->UP){cmd_str = "UP";}
  if(cmd==app_state->DOWN){cmd_str = "DOWN";}
  if(cmd==app_state->LEFT){cmd_str = "LEFT";}
  if(cmd==app_state->RIGHT){cmd_str = "RIGHT";}
  SDL_Log("Last Input : %s", cmd_str.c_str());
#endif
  // Other game updates
  app_state->GameUpdates(
    app_state->bPerformAnUpdate
  );
  // GAME RENDERS
#if RENDER_GRID
  SDL_SetRenderDrawColor(
    app_state->renderer,
    50, 50, 50, 1
  );
  for( // Render Verticale Lines
    auto m{0}; 
    m <= GridNbrX; 
    m++
  ){
    SDL_RenderLine( 
      app_state->renderer, 
      m*GridCellWidth+GridOffsetX, GridOffsetY, 
      m*GridCellWidth+GridOffsetX, GridOffsetY + GridNbrY*GridCellHeight
    );
  }
  for( // Render Horizontal Lines
    auto m{0}; 
    m <= GridNbrY;
    m++
  ){
    SDL_RenderLine( 
      app_state->renderer, 
      GridOffsetX, m*GridCellHeight+GridOffsetY, 
      GridOffsetX + GridNbrX*GridCellWidth, m*GridCellHeight+GridOffsetY
    );
  }
#endif
  // Render Snake
  int compteur{0};
  for( 
    auto game_position:
    app_state->snake_points
  ){
    SDL_FPoint global_position{
      app_state->GameToGlobalPosition(
        game_position
      )
    };
    if(compteur==0){ // color for the top
      SDL_SetRenderDrawColor(
        app_state->renderer, 
        120, 115, 15, 
        1
      );
    }else{ // color for the rest
      SDL_SetRenderDrawColor(
        app_state->renderer, 
        50, 130, 15, 
        1
      );
    }
    app_state->frect.x = global_position.x;
    app_state->frect.y = global_position.y;
    SDL_RenderFillRect(
      app_state->renderer, 
      &app_state->frect
    );
    compteur++;
  }
  // Render Bonnus
   // TODO -----
  // Show the result
  SDL_RenderPresent(
    app_state->renderer
  );
  // Clear the renderer
  SDL_SetRenderDrawColor(
    app_state->renderer,
    0, 0, 0, 1
  );
  SDL_RenderClear(
    app_state->renderer
  );
  return SDL_APP_CONTINUE;
}


void SDL_AppQuit(
  void *appstate, SDL_AppResult result
){
  APPSTATE *app_state{
    static_cast<APPSTATE*>(appstate)
  };
  if(app_state->renderer!=NULL){
    SDL_DestroyRenderer(
      app_state->renderer
    );
  }
  if(app_state->window!=NULL){
    SDL_DestroyWindow(app_state->window);
  }
  SDL_Log("clean exit");
}