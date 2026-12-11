#include "Transform_System.h"
#include<EngineContext.h>

//Reserve Memory for the Transforms
void Transform_System::reserve_memory(int16_t num_elements){
    transform_list.reserve(num_elements);
}

//Free the system
void Transform_System:: free_system(){
    transform_list.clear();
}

//Register a Transform New Entity
void Transform_System:: register_transform(float px,float py,int16_t t_scale,float angle,bool flip_val){
   Transform_Data data;
   data.angle=angle;
   data.initialAngle=angle;
   data.scale=t_scale;
   data.x=px;
   data.y=py;
   data.lastRadians=0;
   data.flipped=flip_val;
   data.accumlated_radians=0;
   transform_list.push_back(data);
}

//get the Transform Data
Transform_Data* Transform_System::get_transform(uint16_t id){
   if(id>=transform_list.size()){
      return NULL;
   }
   return &transform_list[id];
}

//Change Flip Value
void Transform_System::set_flip(uint16_t id,bool val){
   Transform_Data* transf=get_transform(id);
   if(transf==NULL){
      return;
   }
   if(val!=transf->flipped){
      EngineContext::get().get_drawContext().request_redraw(REDRAW_ENTITIES);
   }
   transf->flipped=val;
}

//Exposed function to Lua
int Transform_System::lua_set_flip(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   bool val=(bool) lua_toboolean(L,2);
   EngineContext::get().get_scene().get_transform_sys()->set_flip(id,val);
   return 0;
}
int Transform_System::lua_get_position(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   Transform_Data* transf=EngineContext::get().get_scene().get_transform_sys()->get_transform(id);
   if(transf==NULL){
       lua_pushnumber(L,0);
       lua_pushnumber(L,0);
       return 2;
   }
   lua_pushnumber(L,static_cast<lua_Number>(transf->x));
   lua_pushnumber(L,static_cast<lua_Number>(transf->y));
   return 2;
}
int Transform_System::lua_get_rotation(lua_State* L){
   uint16_t id=static_cast<uint16_t>(lua_tointeger(L,1));
   Transform_Data* transf=EngineContext::get().get_scene().get_transform_sys()->get_transform(id);
   if(transf==NULL){
       lua_pushnumber(L,0);
       return 1;
   }
   lua_pushnumber(L,static_cast<lua_Number>(transf->angle));
   return 1;
}
