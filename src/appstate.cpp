#include "appstate.hpp"
#include <SDL3/SDL_rect.h>


void APPSTATE::InputToDirection(
  SDL_Keycode key,
  SDL_FPoint &direction
){
  if(key == UP){
    direction = (SDL_FPoint){.0,-1.0};
  }
  if(key == DOWN){
    direction = (SDL_FPoint){.0,1.0};
  }
  if(key == LEFT){
  direction = (SDL_FPoint){-1.0,.0};
  }
  if(key == RIGHT){
    direction = (SDL_FPoint){1.0,.0};
  }
}

void APPSTATE::ValidateInputkey(
  SDL_Keycode &key
){
  SDL_Keycode LastKey{iBuffer[iBuffer.size()-1]};
  if(key==LEFT){
    key = (LastKey!=RIGHT)? key:LastKey;
  }
  if(key==RIGHT){
    key = (LastKey!=LEFT)? key:LastKey;
  }
  if(key==UP){
    key = (LastKey!=DOWN)? key:LastKey;
  }
  if(key==DOWN){
    key = (LastKey!=UP)? key:LastKey;
  }
}


SDL_FPoint APPSTATE::GameToGlobalPosition(
   SDL_FPoint game_position
){
  SDL_FPoint global_position{};
  global_position.x = {
    game_position.x *
    GridCellWidth + GridOffset.x/2.0f
  };
  global_position.y = {
    game_position.y *
    GridCellHeight + GridOffset.y/2.0f
  };

  return global_position;
}

void APPSTATE::SnakeNextPosition(
  std::vector<SDL_FPoint> &points
){
  for(
    auto i{(int)points.size()-1};
    i>=0;
    i--
  ){
    if(i==0){ // Move the top...
      points[i].x += snake_direction.x;
      points[i].y += snake_direction.y;
      // Clamp snake on screen
      if(points[i].x>GridNbrX-1.f){points[i].x=0.0f;}
      if(points[i].x<0.0f){points[i].x=GridNbrX-1.f;}
      if(points[i].y>GridNbrY-1.f){points[i].y=0.0f;}
      if(points[i].y<0.0f){points[i].y=GridNbrY-1.0f;}
    }else{ // The body follows
      points[i].x = points[i-1].x;
      points[i].y = points[i-1].y;   
    }
  }
}

void APPSTATE::GameUpdates(bool &condition){
  if(condition){
    // Update Input Buffer
    if(iBuffer.size()>1){
      iBuffer.erase(
        iBuffer.begin()
      );
    }
    // Move the snake
    SnakeNextPosition(
      snake_points
    );
  }
  condition=false;
}