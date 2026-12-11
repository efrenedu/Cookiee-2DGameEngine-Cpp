#include "Script_System.h"
#include<iostream>
#include<lua.hpp>
#include<iostream>
#include<hash_support.h>
#include<EngineContext.h>
#include<math_structs.h>

//Init the System
bool Script_System::Init(){
   L=luaL_newstate();
   scripts_count=0;
   if(L==NULL){
      std::cout<<"fail creating machine "<<std::endl;
      return false;
   }
   luaL_openlibs(L);
   Init_BindSystemFunctions();
   Init_BindSystemEnums();
   //Bind Enums

   return true;
}

//Bind System Functions
void Script_System::Init_BindSystemFunctions(){


   lua_register(L,"Play_Sound",EngineContext::get().get_audio_sys().Lua_play_sound);
   lua_register(L,"Play_Music",EngineContext::get().get_audio_sys().Lua_play_music);
   lua_register(L,"Stop_Music",EngineContext::get().get_audio_sys().Lua_stop_music);
   lua_register(L,"Resume_Music",EngineContext::get().get_audio_sys().Lua_resume_music);
   lua_register(L,"Get_KeyState",EngineContext::get().get_input().get_Lua_KeyState);
   lua_register(L,"Get_MouseState",EngineContext::get().get_input().get_Lua_MouseState);
   lua_register(L,"Get_ActionKey",EngineContext::get().get_input().get_Lua_ActionKey);
   lua_register(L,"Get_MousePos",EngineContext::get().get_input().get_Lua_MousePos);
   lua_register(L,"Load_Scene",EngineContext::get().get_scene_manager().lua_set_Scene);
   lua_register(L,"Get_Actual_Scene",EngineContext::get().get_scene_manager().lua_getActual_Scene);
   lua_register(L,"Draw_Text",EngineContext::get().get_drawContext().lua_request_text);
   lua_register(L,"Draw_Icon",EngineContext::get().get_drawContext().lua_request_Icon);
   lua_register(L,"Draw_Line",EngineContext::get().get_drawContext().lua_request_line);
   lua_register(L,"Draw_ValueBar",EngineContext::get().get_drawContext().lua_request_ValueBar);
   lua_register(L,"Raycast",EngineContext::get().get_physic_engine().Lua_RayCast);
   lua_register(L,"Set_NumericParam_Animator",EngineContext::get().get_scene().get_animator_sys()->lua_setNumeric_param_Value);
   lua_register(L,"Set_BooleanParam_Animator",EngineContext::get().get_scene().get_animator_sys()->lua_setBoolean_param_Value);
   lua_register(L,"Get_Param_Animator_Value",EngineContext::get().get_scene().get_animator_sys()->lua_getParam_Value);
   lua_register(L,"Add_Force",EngineContext::get().get_scene().get_rigidbody_sys()->lua_addForce);
   lua_register(L,"Set_Velocity",EngineContext::get().get_scene().get_rigidbody_sys()->lua_setVelocity);
   lua_register(L,"Add_AngularForce",EngineContext::get().get_scene().get_rigidbody_sys()->lua_addAngular_Force);
   lua_register(L,"Set_AngularVelocity",EngineContext::get().get_scene().get_rigidbody_sys()->lua_setAngular_Velocity);
   lua_register(L,"Set_Transform",EngineContext::get().get_scene().get_rigidbody_sys()->lua_setTransform);
   lua_register(L,"Set_Gravity",EngineContext::get().get_scene().get_rigidbody_sys()->lua_setGravity_Scale);
   lua_register(L,"Set_BodyType",EngineContext::get().get_scene().get_rigidbody_sys()->lua_setBody_Type);
   lua_register(L,"Get_LastForce",EngineContext::get().get_scene().get_rigidbody_sys()->lua_get_lastForce);
   lua_register(L,"Set_Physic_Material",EngineContext::get().get_scene().get_collider_sys()->lua_setMaterial);
   lua_register(L,"Get_Collider_Extents",EngineContext::get().get_scene().get_collider_sys()->lua_getColliderExtents);
   lua_register(L,"Change_Collider_Mask",EngineContext::get().get_scene().get_collider_sys()->lua_change_collider_Mask);
   lua_register(L,"Set_Trigger",EngineContext::get().get_scene().get_collider_sys()->lua_set_Trigger);
   lua_register(L,"Is_Trigger",EngineContext::get().get_scene().get_collider_sys()->lua_is_trigger);

   lua_register(L,"Abs",Math_lua::lua_abs);
   lua_register(L,"Pow",Math_lua::lua_pow);
   lua_register(L,"Cos",Math_lua::lua_cos);
   lua_register(L,"Sin",Math_lua::lua_sin);
   lua_register(L,"Acos",Math_lua::lua_acos);
   lua_register(L,"Asin",Math_lua::lua_asin);
   lua_register(L,"Atan2",Math_lua::lua_atan2);
   lua_register(L,"ToDegree",Math_lua::lua_toDegree);
   lua_register(L,"ToRad",Math_lua::lua_toRadians);
   lua_register(L,"Clamp",Math_lua::lua_clamp);
   lua_register(L,"RandValue",Math_lua::lua_customRandom);
   lua_register(L,"Lerp",Math_lua::lua_lerp);
   lua_register(L,"World_to_Screen",EngineContext::get().get_scene().get_camera()->lua_worldtoScreen);
   lua_register(L,"Set_Flip",EngineContext::get().get_scene().get_transform_sys()->lua_set_flip);
   lua_register(L,"Get_Position",EngineContext::get().get_scene().get_transform_sys()->lua_get_position);
   lua_register(L,"Get_Rotation",EngineContext::get().get_scene().get_transform_sys()->lua_get_rotation);

   lua_register(L,"Set_Active",EngineContext::get().get_scene().lua_setActive_Entity);
   lua_register(L,"Is_Active",EngineContext::get().get_scene().lua_GetActive_State_Entity);
   lua_register(L,"Has_HashName",EngineContext::get().get_scene().lua_Entity_has_hashName);
   lua_register(L,"Has_HashTag",EngineContext::get().get_scene().lua_Entity_has_hashTag);
   lua_register(L,"Get_Id_ByHash",EngineContext::get().get_scene().lua_get_Id_ByHash);
   lua_register(L,"Get_Id_ByString",EngineContext::get().get_scene().lua_get_Id_ByString);
   lua_register(L,"Trigger_UI_Event",EngineContext::get().get_uiEvent().lua_trigger_event);
   lua_register(L,"Get_HashString",lua_gethash_string);
   lua_register(L,"Set_Label_Text",EngineContext::get().get_scene().get_UI_sys()->lua_setLabel_Text);
   lua_register(L,"Set_Bar_Value",EngineContext::get().get_scene().get_UI_sys()->lua_setBar_Value);
   lua_register(L,"Set_Icon_Sprite",EngineContext::get().get_scene().get_UI_sys()->lua_setIcon_Sprite);
   lua_register(L,"Set_Icon_State",EngineContext::get().get_scene().get_UI_sys()->lua_changeIcon_State);
   lua_register(L,"Set_Label_Color",EngineContext::get().get_scene().get_UI_sys()->lua_changeTextColor);
   lua_register(L,"Set_UI_Active",EngineContext::get().get_scene().get_UI_sys()->lua_setUI_ActiveState);
   lua_register(L,"Is_Paused",EngineContext::get().lua_get_pause);
   lua_register(L,"Set_Pause",EngineContext::get().lua_set_pause);
   lua_register(L,"Open_Chest",EngineContext::get().get_scene().get_interactuable_sys()->lua_open_chest);
   lua_register(L,"Set_Loot_Chest",EngineContext::get().get_scene().get_interactuable_sys()->lua_set_chest_loot);

   lua_register(L,"Get_PickUp_Item",EngineContext::get().get_scene().get_interactuable_sys()->lua_get_pickupItem);
   lua_register(L,"Show_PickUp",EngineContext::get().get_scene().get_interactuable_sys()->lua_show_pickup);
   lua_register(L,"Retrieve_Chest_Content",EngineContext::get().get_scene().get_interactuable_sys()->lua_retrieve_chest_content);

   lua_register(L,"Has_Key_Interactuable",EngineContext::get().get_scene().get_interactuable_sys()->lua_has_Interactuable_key);
   lua_register(L,"Is_CorrectCode_Interactuable",EngineContext::get().get_scene().get_interactuable_sys()->lua_is_Correct_Interactuable_code);
   lua_register(L,"Trigger_Mechanism",EngineContext::get().get_scene().get_interactuable_sys()->lua_trigger_mechanism);
   lua_register(L,"Show_Hint_Interactuable",EngineContext::get().get_scene().get_interactuable_sys()->lua_show_hint);
   lua_register(L,"Use_Portal",EngineContext::get().get_scene().get_interactuable_sys()->lua_use_portal);
   lua_register(L,"Set_Interactuable_Open_State",EngineContext::get().get_scene().get_interactuable_sys()->lua_Set_openState_Interactuable);
   lua_register(L,"Get_InteractuableState",EngineContext::get().get_scene().get_interactuable_sys()->lua_get_InteractuableState);
   lua_register(L,"Set_Interactuable_Lock_Value",EngineContext::get().get_scene().get_interactuable_sys()->lua_set_lockState_Interactuable);
   lua_register(L,"Add_Item_Inventory",EngineContext::get().get_scene().get_inventory_sys()->lua_add_Item);
   lua_register(L,"Consume_Item_Inventory",EngineContext::get().get_scene().get_inventory_sys()->lua_consume_Item);
   lua_register(L,"Exist_Item_Inventory",EngineContext::get().get_scene().get_inventory_sys()->lua_Item_Exist);
   lua_register(L,"Get_Item_Amount",EngineContext::get().get_scene().get_inventory_sys()->lua_get_item_amount);
   lua_register(L,"Set_Expand_Carry_Item_Inventory",EngineContext::get().get_scene().get_inventory_sys()->lua_set_expand_carry);

   lua_register(L,"Get_Item_Inventory_bySlot",EngineContext::get().get_scene().get_inventory_sys()->lua_getItem_bySlot);
   lua_register(L,"Get_Slot_Inventory_byItem",EngineContext::get().get_scene().get_inventory_sys()->lua_getSlot_byItem);
   lua_register(L,"Add_Money_Inventory",EngineContext::get().get_scene().get_inventory_sys()->lua_add_Money);
   lua_register(L,"Remove_Money_Inventory",EngineContext::get().get_scene().get_inventory_sys()->lua_remove_Money);
   lua_register(L,"Has_Money_Inventory",EngineContext::get().get_scene().get_inventory_sys()->lua_has_Money);
   lua_register(L,"Get_Money_Inventory",EngineContext::get().get_scene().get_inventory_sys()->lua_get_money);
   lua_register(L,"Set_Money_Limit_Inventory",EngineContext::get().get_scene().get_inventory_sys()->lua_set_limit_money);
   lua_register(L,"Verify_Generated_Items",EngineContext::get().get_catalog_sys().lua_verify_dinamic_items);
   lua_register(L,"Use_Item",EngineContext::get().get_scene().get_inventory_sys()->lua_use_item);
   lua_register(L,"Apply_Damage",EngineContext::get().get_scene().get_combat_sys()->lua_apply_damage);
   lua_register(L,"Apply_Recover",EngineContext::get().get_scene().get_combat_sys()->lua_apply_recover);
   lua_register(L,"Apply_Combat_Effects",EngineContext::get().get_scene().get_combat_sys()->lua_apply_effects);
   lua_register(L,"Apply_Apply_Skill",EngineContext::get().get_scene().get_combat_sys()->lua_apply_skill);
   lua_register(L,"Get_Life_Data",EngineContext::get().get_scene().get_combat_sys()->lua_get_life_data);
   lua_register(L,"Get_Energy_Data",EngineContext::get().get_scene().get_combat_sys()->lua_get_energy_data);
   lua_register(L,"Get_Combat_Effects_Data",EngineContext::get().get_scene().get_combat_sys()->lua_get_effects_on_entity);
   lua_register(L,"Entity_Is_Dead",EngineContext::get().get_scene().get_combat_sys()->lua_entity_dead);


}

//Add a Enum Value to Lua Table
template<typename EnumT> void Script_System:: addEnumEntry(lua_State* Lst, const char* name,EnumT val){
    using Underliying=underlying_type_t<EnumT>;
    lua_Integer raw=static_cast<lua_Integer>(static_cast<Underliying>(val));
    lua_pushinteger(Lst,raw);
    lua_setfield(Lst,-2,name);
}

//Bind System Enums
void Script_System::Init_BindSystemEnums(){
  lua_newtable(L);
  addEnumEntry(L,"Action_Key",KEY_ACTION);
  addEnumEntry(L,"Jump_Key",KEY_JUMP);
  addEnumEntry(L,"Down_Key",KEY_DOWN);
  addEnumEntry(L,"Up_Key",KEY_UP);
  addEnumEntry(L,"Left_Key",KEY_LEFT);
  addEnumEntry(L,"Right_Key",KEY_RIGHT);
  addEnumEntry(L,"Interact_Key",KEY_INTERACT);
  addEnumEntry(L,"Second_Action_Key",KEY_SECOND_ACTION);
  lua_setglobal(L,"ActionKeys");

  lua_newtable(L);
  addEnumEntry(L,"InputDown",INPUT_DOWN);
  addEnumEntry(L,"InputUp",INPUT_UP);
  addEnumEntry(L,"InputPressed",INPUT_PRESSED);
  addEnumEntry(L,"InputNone",INPUT_NONE);
  lua_setglobal(L,"InputStates");

  lua_newtable(L);
  addEnumEntry(L,"MouseLeft",LEFT_BUTTON);
  addEnumEntry(L,"MouseRight",RIGHT_BUTTON);
  lua_setglobal(L,"MouseButtons");

  lua_newtable(L);
  addEnumEntry(L,"AnimatorParam_Velocity_X",CONDITION_VELOCITY_X);
  addEnumEntry(L,"AnimatorParam_Velocity_Y",CONDITION_VELOCITY_Y);
  addEnumEntry(L,"AnimatorParam_Attack",CONDITION_ATTACK);
  addEnumEntry(L,"AnimatorParam_Dead",CONDITION_DEAD);
  addEnumEntry(L,"AnimatorParam_Damage",CONDITION_DAMAGED);
  addEnumEntry(L,"AnimatorParam_Ground",CONDITION_GROUND);
  addEnumEntry(L,"AnimatorParam_Attack_Type",CONDITION_ATTACK_TYPE);
  addEnumEntry(L,"AnimatorParam_Attack_Count",CONDITION_ATTACK_COUNT);
  lua_setglobal(L,"AnimatorParams");

  lua_newtable(L);
  addEnumEntry(L,"CollisionMask_None",COLLISION_NONE);
  addEnumEntry(L,"CollisionMask_Player",COLLISION_PLAYER);
  addEnumEntry(L,"CollisionMask_Enemy",COLLISION_ENEMY);
  addEnumEntry(L,"CollisionMask_Ground",COLLISION_GROUND);
  addEnumEntry(L,"CollisionMask_World",COLLISION_WORLD);
  addEnumEntry(L,"CollisionMask_PlayerBullet",COLLISION_PLAYER_BULLET);
  addEnumEntry(L,"CollisionMask_EnemyBullet",COLLISION_ENEMY_BULLET);
  addEnumEntry(L,"CollisionMask_All",COLLISION_EVERYTHING);
  addEnumEntry(L,"CollisionMask_Item",COLLISION_ITEM);
  addEnumEntry(L,"CollisionMask_Trigger",COLLISION_TRIGGER);
  lua_setglobal(L,"CollisionMasks");

  lua_newtable(L);
  addEnumEntry(L,"Body_Dinamic",BODY_DINAMIC);
  addEnumEntry(L,"Body_Kinematic",BODY_KINEMATIC);
  addEnumEntry(L,"Body_Static",BODY_STATIC);
  lua_setglobal(L,"BodyTypes");

  lua_newtable(L);
  addEnumEntry(L,"State_Active",UI_ACTIVE_STATE_ACTIVE);
  addEnumEntry(L,"State_Disabled",UI_ACTIVE_STATE_DISABLED);
  addEnumEntry(L,"State_Inactive",UI_ACTIVE_STATE_INACTIVE);
  lua_setglobal(L,"UI_StateTypes");

  lua_newtable(L);
  addEnumEntry(L,"Align_Left",LABEL_ALIGN_LEFT);
  addEnumEntry(L,"Align_Right",LABEL_ALIGN_RIGHT);
  addEnumEntry(L,"Align_Center",LABEL_ALIGN_CENTER);
  lua_setglobal(L,"TextAlign");

  lua_newtable(L);
  addEnumEntry(L,"Color_Red",Colors_Pallete_Red);
  addEnumEntry(L,"Color_Yellow",Colors_Pallete_Yellow);
  addEnumEntry(L,"Color_Green",Colors_Pallete_Green);
  addEnumEntry(L,"Color_Blue",Colors_Pallete_Blue);
  addEnumEntry(L,"Color_White",Colors_Pallete_White);
  lua_setglobal(L,"Colors_Pallete");

  lua_newtable(L);
  addEnumEntry(L,"State_Open",Interactuable_State_Open);
  addEnumEntry(L,"State_Close",Interactuable_State_Closed);
  addEnumEntry(L,"State_Lock",Interactuable_State_Locked);
  lua_setglobal(L,"Interactuable_States");

}


//Free The Script System
void Script_System::clear_system(){
   if(L==NULL){
      available_scripts.clear();
      return;
   }
   for(uint16_t i=0;i<available_scripts.size();i++){
      if(available_scripts[i].Save_Entity_States){
        lua_pushnil(L);
        std::string temp_name=available_scripts[i].name_alias+"_Entity_States";
        lua_setglobal(L,temp_name.c_str());
      }
      for(std::string f_name:available_scripts[i].function_avaialble){
          lua_pushnil(L);
          lua_setglobal(L,f_name.c_str());
      }
  }
  available_scripts.clear();
  lua_close(L);
  L=NULL;

}


//Update the System
void Script_System::update(){
   if(L==NULL){
      return;
   }
   lua_gc(L, LUA_GCSTEP, 10);
}


bool Script_System::register_script(std::string src_script,std::string name, std::vector<std::string> functions_inside,bool is_global,bool Save_Entity_States){
   std::vector<std::string> functions_insideScript;
   if(luaL_dofile(L,src_script.c_str())!=LUA_OK){
      const char* err=lua_tostring(L,-1);
      std::cout<<err<<std::endl;
      lua_pop(L,1);
      return false;
   }

   for(std::string function_temp:functions_inside){
       if(function_temp!=""){
          functions_insideScript.push_back(function_temp);
       }
   }
   Script_Data data;
   data.function_avaialble=functions_insideScript;
   data.hash_script=hashString(name.c_str());
   data.name_alias=name;
   data.is_global=is_global;
   data.Save_Entity_States=Save_Entity_States;
   available_scripts.push_back(data);
   scripts_count++;
   return true;
}

//Reset the Script data of Temporal Scripts (Scripts of Scenes)
void Script_System::reset_scripts(){
  std::vector<Script_Data>persistent_scripts;
  for(uint16_t i=0;i<available_scripts.size();i++){
      if(available_scripts[i].is_global==true){
         persistent_scripts.push_back(available_scripts[i]);
         continue;
      }
      if(available_scripts[i].Save_Entity_States){
         lua_pushnil(L);
         std::string temp_name=available_scripts[i].name_alias+"_Entity_States";
         lua_setglobal(L,temp_name.c_str());
      }
      for(std::string f_name:available_scripts[i].function_avaialble){
          lua_pushnil(L);
          lua_setglobal(L,f_name.c_str());
      }

  }
  available_scripts.clear();
  available_scripts=persistent_scripts;
  lua_gc(L,LUA_GCSTEP,100);
}

//Execute A Script and Return the Result of it
void Script_System::execute_script(Script_Result& result){
  if(result.function_call==""){
      return;
  }
  lua_getglobal(L,result.function_call.c_str());
  if(!lua_isfunction(L,-1)){
     lua_pop(L,1);
     std::cout<<"Error Getting Function from"<<result.function_call<<std::endl;
     return;
  }
  uint8_t args_count=0;
  for(uint8_t i=0;i<result.args.size();i++){
      Script_Param param=result.args[i];
      switch(param.param_type){
         case Script_Param_Type_Float:lua_pushnumber(L,(lua_Number)param.float_val);args_count++;break;
         case Script_Param_Type_Bool:lua_pushboolean(L,param.boolean_val);args_count++;break;
         case Script_Param_Type_Int:lua_pushinteger(L,(lua_Integer)param.int_val);args_count++;break;
         case Script_Param_Type_Uint:lua_pushinteger(L,(lua_Integer)param.uint_val);args_count++;break;
         default:break;
      }
  }
  if(lua_pcall(L,args_count,result.return_expected_count,0)!=LUA_OK){
      const char* errMsg = lua_tostring(L, -1);
      std::cout<<errMsg<<std::endl;
      lua_pop(L,1);
      return;
  }
  for(uint8_t i=0;i<result.return_expected_count;i++){
       Script_Param param=result.return_values[i];
        uint8_t index=((result.return_expected_count-1)-i)+1;
        switch(param.param_type){
         case Script_Param_Type_Float:param.float_val=(float)lua_tonumber(L,-(index));break;
         case Script_Param_Type_Bool:param.boolean_val=(bool)lua_toboolean(L,-(index));break;
         case Script_Param_Type_Int:param.int_val=static_cast<int16_t>(lua_tointeger(L,-(index)));break;
         case Script_Param_Type_Uint:param.uint_val=static_cast<uint16_t>(lua_tointeger(L,-(index)));break;
         default:break;
      }
      result.return_values[i]=param;
  }
  if(result.return_expected_count>0){
    lua_pop(L,result.return_expected_count);
  }
}

//Return the Script ID by the Name
uint16_t Script_System::get_script_id(std::string name_script){
   uint32_t hash_name=hashString(name_script.c_str());
   for(uint16_t i=0;i<available_scripts.size();i++){
       if(available_scripts[i].hash_script==hash_name){
            return i;
       }
   }
   return 0xFFFF;
}

uint8_t Script_System::get_script_function_id(uint16_t script_id,std::string func_name){
   if(script_id>=available_scripts.size()){
       return 0xFF;
   }
   Script_Data target=available_scripts[script_id];
   for(uint8_t i=0;i<target.function_avaialble.size();i++){
       if(func_name==target.function_avaialble[i]){
           return i;
       }
   }
   return 0xFF;
}

//Get the Function Name of Script
std::string Script_System::get_function_Name(uint16_t script_id,uint8_t func_id){
   if(script_id>=available_scripts.size()){
       return "";
   }
   if(func_id>=available_scripts[script_id].function_avaialble.size()){
       return "";
   }
   return available_scripts[script_id].function_avaialble[func_id];

}

//get Lua State
lua_State* Script_System::get_lua_state(){
  return L;
}


//Support Exposed Function for Lua
int Script_System::lua_gethash_string(lua_State* L){
   const char* str=lua_tostring(L,1);
   uint32_t val_hash=hashString(str);
   lua_pushinteger(L,static_cast<lua_Integer>(val_hash));
   return 1;
}
