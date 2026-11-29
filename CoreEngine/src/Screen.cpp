#include "Screen.h"
#include "iostream"
#include "math_structs.h"
#include<EngineContext.h>

//Init the Screen System
void Screen_System::Init(){
   selected_size=0;
   full_screenX=0;
   full_screenY=0;
   On_fullScreen=false;
   int32_t h_win,w_win;
   bool size_found=false;
   SDL_GetWindowSize(EngineContext::get().get_drawContext().get_win(),&w_win,&h_win);
   uint16_t Count{SDL_GetNumDisplayModes(0)};
   SDL_DisplayMode Mode;
   SDL_DisplayMode desktop_Mode;
   if(SDL_GetDesktopDisplayMode(0,&desktop_Mode)!=0){
      return;
   }
   for (uint16_t i{0}; i<Count; ++i) {
        SDL_GetDisplayMode(0, i, &Mode);
        if(Mode.w<desktop_Mode.w && Mode.h<desktop_Mode.h){
            if(Mode.w==w_win && Mode.h==h_win && size_found==false){
               selected_size=list_modes.size();
               size_found=true;
            }
            list_modes.push_back(Mode);
        }
        else if(Mode.w==desktop_Mode.w && Mode.h==desktop_Mode.h){
            full_screenX=Mode.w;
            full_screenY=Mode.h;
        }

   }


}


//Set the Size of Screen
void Screen_System::set_size(int8_t target){
  if(target<0 || target>=list_modes.size()){
      return;
  }
  selected_size=target;
  uint16_t new_w=list_modes[target].w;
  uint16_t new_h=list_modes[target].h;
  if(new_w==full_screenX && new_h==full_screenY){
      On_fullScreen=true;
  }
  else{
    On_fullScreen=false;
  }
  SDL_Window* win_ptr=EngineContext::get().get_drawContext().get_win();
  SDL_SetWindowSize(win_ptr,new_w,new_h);

}

//get the Size of Active Screen Size
std::vector<uint16_t> Screen_System::get_ActiveSize(){
   std::vector<uint16_t> res={0,0};
   if(selected_size<list_modes.size()){
       res[0]=list_modes[selected_size].w;
       res[1]=list_modes[selected_size].h;
   }
   return res;
}
