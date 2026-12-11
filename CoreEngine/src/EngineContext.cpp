#include "EngineContext.h"

EngineContext* EngineContext::instance=NULL;
//Build the Singleton Engine Context
void EngineContext::init(){
  if(!instance){
    instance=new EngineContext();
    instance->finish_game=false;
    instance->pause_game=false;
  }
}

//get the Singleton of EngineContext
EngineContext& EngineContext::get(){
   return *instance;
}

//Set Pause State
void EngineContext:: set_pause(bool val){
   pause_game=val;
}

//Request Exit Game
void EngineContext::exit_game(){
    finish_game=true;
}

//Getter Methods
bool& EngineContext::is_paused(){
   return pause_game;
}

bool& EngineContext::requiere_finish(){
    return finish_game;
}

UI_event_System& EngineContext::get_uiEvent(){
   return ui_event;
}
Physic_Engine_System&  EngineContext::get_physic_engine(){
   return physic_sys;
}
Input_System& EngineContext:: get_input(){
   return input_sys;
}
Game_Config_System& EngineContext::get_config(){
   return config;
}
Render_DrawSystem& EngineContext::get_drawContext(){
   return draw_sys;
}
Screen_System& EngineContext::get_screen(){
   return screen_sys;
}

Audio_System& EngineContext::get_audio_sys(){
   return audio_sys;
}
textureManager_system& EngineContext::get_texture_sys(){
   return texture_sys;
}
Fonts_System& EngineContext::get_font_sys(){
   return font_sys;
}
Physic_Material_System& EngineContext::get_physic_mat_sys(){
    return physic_mat_sys;
}
Scene_Manager& EngineContext::get_scene_manager(){
   return scene_manger_sys;
}
Script_System& EngineContext::get_script_sys(){
   return script_sys;
}
Catalog_DataBase_System& EngineContext::get_catalog_sys(){
   return catalog_sys;
}
Scene& EngineContext::get_scene(){
   return target_scene;
}


//Exposed Functions To Lua
int EngineContext::lua_get_pause(lua_State* L){
   bool paused=EngineContext::get().is_paused();
   lua_pushboolean(L,paused);
   return 1;
}
int EngineContext::lua_set_pause(lua_State* L){
   bool pause_val=lua_toboolean(L,1);
   EngineContext::get().set_pause(pause_val);
   return 0;
}
