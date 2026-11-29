#include "Scene_Manager.h"
#include<iostream>
#include<EngineContext.h>

//Init the System
bool Scene_Manager::Init(std::vector<std::string> scenes_sources){
   next_scene=-1;
   actual_scene=-1;
   scenes_list=scenes_sources;
   if(scenes_list.size()>0){
      next_scene=0;
      return true;
   }
   return false;
}

//Free Memory of System
void Scene_Manager::freeMemorty(){
   scenes_list.clear();
}

//Set the Next Scene to Load
void Scene_Manager::set_scene(int8_t index){
   if(index==actual_scene || next_scene!=-1){
       //Same Scene or Still is Loading the Scene
       return;
   }
   if(index<0 || index>=scenes_list.size()){
      //Scene Invalid
      return;
   }
   next_scene=index;
}

//Clear the Request of Load Scene
void Scene_Manager::clear_scene_request(bool load_succes){
    if(load_succes){
        actual_scene=next_scene;
    }
    next_scene=-1;
}


//Get the Next Scene to Load , if not exist Request return -1
int8_t Scene_Manager::get_request_scene(){
   return next_scene;
}

//Get the Scene Source
std::string Scene_Manager::get_scene_source(int8_t scene_id){
  if(scene_id>=0 && scene_id<scenes_list.size()){
      return scenes_list[scene_id];
  }
  return "";
}
//Get the Actual Scene
int8_t Scene_Manager::get_actual_Scene(){
   return actual_scene;
}

//Exposed Functions to Lua
int Scene_Manager::lua_set_Scene(lua_State* L){
   uint8_t index=static_cast<uint8_t>(lua_tointeger(L,1));
   EngineContext::get().get_scene_manager().set_scene(index);
   return 0;
}
int Scene_Manager::lua_getActual_Scene(lua_State* L){
   int8_t index=EngineContext::get().get_scene_manager().get_actual_Scene();
   lua_pushinteger(L,static_cast<lua_Integer>(index));
   return 1;
}
