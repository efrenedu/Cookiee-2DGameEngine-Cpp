#include "player.h"
#include "Scene.h"
#include<Input.h>
#include<Converter.h>
#include<iostream>
#include<Render_DrawSystem.h>
#include<physic_engine.h>
#include<EngineContext.h>

//Register the Player On the System
void Player_System::register_player(uint16_t id,std::vector<Player_Scripts> scripts_ply,float spdX,float spdY,bool user_controller,uint8_t count_continues){
   uint16_t next_id=players.size();
   player_data ply;
   ply.scripts=scripts_ply;
   ply.id_player=id;
   ply.continues=count_continues;
   ply.controller_byUser=user_controller;
   ply.lider_id=0;
   ply.speed_x=spdX;
   ply.speed_y=spdY;
   players.push_back(ply);
   EntitytoDense[id]=next_id;
}

//Reserve Memory for the System
void Player_System::reserve_memory(uint16_t count_player,uint16_t count_entities,uint16_t fillvalue){

  players.reserve(count_player);
  EntitytoDense.assign(count_entities,fillvalue);
}

void Player_System::free_system(){
   EntitytoDense.clear();
   players.clear();
}

//Update the Player by Id
void Player_System::update_player(uint16_t id,float dt){
  player_data* ply=get_player(id);

  if(ply==NULL){
     return;
  }
  std::bitset<64> mask=EngineContext::get().get_scene().get_mask(id);

  if(HasComponentBit(mask,RIGIDBODY_COMP)==false){
       return;
  }
  Transform_Data* transf=EngineContext::get().get_scene().get_transform_sys()->get_transform(id);
  Player_Scripts script_target=ply->scripts[Function_Update];
  std::string call_function=EngineContext::get().get_script_sys().get_function_Name(script_target.script_id,script_target.func_id);
  if(call_function!=""){
     Script_Result result;
     uint8_t count_args=7;
     uint8_t count_returns=1;
     for(uint8_t i=0;i<count_args;i++){
        Script_Param param;
        switch(i){
           case 0: param.param_type=Script_Param_Type_Uint;param.uint_val=id;break;
           case 1: param.param_type=Script_Param_Type_Float;param.float_val=dt;break;
           case 2:param.param_type=Script_Param_Type_Float;param.float_val=transf->x;break;
           case 3:param.param_type=Script_Param_Type_Float;param.float_val=transf->y;break;
           case 4:param.param_type=Script_Param_Type_Float;param.float_val=ply->speed_x;break;
           case 5:param.param_type=Script_Param_Type_Float;param.float_val=ply->speed_y;break;
           case 6: param.param_type=Script_Param_Type_Uint;param.uint_val=ply->continues;break;

           default:break;
        }
        result.args.push_back(param);
     }
     for(uint8_t i=0;i<count_returns;i++){
        Script_Param param;
        switch(i){
           case 0:param.param_type=Script_Param_Type_Uint;param.uint_val=ply->continues;break;
           default:break;
        }
        result.return_values.push_back(param);
     }
     result.return_expected_count=count_returns;
     result.function_call=call_function;
     EngineContext::get().get_script_sys().execute_script(result);
     ply->continues=result.return_values[0].uint_val;

  }


}

//Get the Player by Id
player_data* Player_System::get_player(uint16_t id){
   if(id<0 || id>=EntitytoDense.size()){
      return NULL;
   }
   return &players[EntitytoDense[id]];
}

//On Collision Event
void Player_System::On_Collision(uint16_t id,uint16_t id_other,float norm_x,float norm_y,bool begin_ev){
  player_data* ply=get_player(id);
  uint8_t target_func=(begin_ev==true)?Function_On_Collision:Function_On_Collision_Exit;
  Player_Scripts script_target=ply->scripts[target_func];
  std::string call_function=EngineContext::get().get_script_sys().get_function_Name(script_target.script_id,script_target.func_id);
  if(call_function!=""){
     Script_Result result;
     uint8_t count_args=6;
     uint8_t count_returns=0;
     for(uint8_t i=0;i<count_args;i++){
        Script_Param param;
        switch(i){
           case 0:param.param_type=Script_Param_Type_Uint;param.uint_val=id;break;
           case 1:param.param_type=Script_Param_Type_Uint;param.uint_val=id_other;break;
           case 2:param.param_type=Script_Param_Type_Float;param.float_val=norm_x;break;
           case 3:param.param_type=Script_Param_Type_Float;param.float_val=norm_y;break;
           case 4:param.param_type=Script_Param_Type_Float;param.float_val=ply->speed_x;break;
           case 5:param.param_type=Script_Param_Type_Float;param.float_val=ply->speed_y;break;

           default:break;
        }
        result.args.push_back(param);
     }
     for(uint8_t i=0;i<count_returns;i++){
        Script_Param param;
        switch(i){
          default:break;
        }
        result.return_values.push_back(param);
     }
     result.return_expected_count=count_returns;
     result.function_call=call_function;
     EngineContext::get().get_script_sys().execute_script(result);
  }
}

//On Trigger Event
void Player_System::On_Trigger(uint16_t id,uint16_t id_other,bool begin_ev){
  player_data* ply=get_player(id);
  uint8_t target_func=(begin_ev==true)?Function_On_Trigger:Function_On_Trigger_Exit;

  Player_Scripts script_target=ply->scripts[target_func];
  std::string call_function=EngineContext::get().get_script_sys().get_function_Name(script_target.script_id,script_target.func_id);
  if(call_function!=""){
     Script_Result result;
     uint8_t count_args=4;
     uint8_t count_returns=0;
     for(uint8_t i=0;i<count_args;i++){
        Script_Param param;
        switch(i){
           case 0:param.param_type=Script_Param_Type_Uint;param.uint_val=id;break;
           case 1:param.param_type=Script_Param_Type_Uint;param.uint_val=id_other;break;
           case 2:param.param_type=Script_Param_Type_Float;param.float_val=ply->speed_x;break;
           case 3:param.param_type=Script_Param_Type_Float;param.float_val=ply->speed_y;break;

           default:break;
        }
        result.args.push_back(param);
     }
     for(uint8_t i=0;i<count_returns;i++){
        Script_Param param;
        switch(i){
          default:break;
        }
        result.return_values.push_back(param);
     }
     result.return_expected_count=count_returns;
     result.function_call=call_function;
     EngineContext::get().get_script_sys().execute_script(result);
  }
}

//Event On Init
void Player_System::On_Init(uint16_t id){
  Transform_Data* transf=EngineContext::get().get_scene().get_transform_sys()->get_transform(id);
  player_data* ply=get_player(id);
  Player_Scripts script_target=ply->scripts[Function_On_Init];
  std::string call_function=EngineContext::get().get_script_sys().get_function_Name(script_target.script_id,script_target.func_id);
  if(call_function!=""){
     Script_Result result;
     uint8_t count_args=5;
     uint8_t count_returns=0;
     for(uint8_t i=0;i<count_args;i++){
        Script_Param param;
        switch(i){
           case 0: param.param_type=Script_Param_Type_Uint;param.int_val=id;break;
           case 1:param.param_type=Script_Param_Type_Float;param.float_val=transf->x;break;
           case 2:param.param_type=Script_Param_Type_Float;param.float_val=transf->y;break;
           case 3:param.param_type=Script_Param_Type_Float;param.float_val=ply->speed_x;break;
           case 4:param.param_type=Script_Param_Type_Float;param.float_val=ply->speed_y;break;

           default:break;
        }
        result.args.push_back(param);
     }
     for(uint8_t i=0;i<count_returns;i++){
        Script_Param param;
        switch(i){
          default:break;
        }
        result.return_values.push_back(param);
     }
     result.return_expected_count=count_returns;
     result.function_call=call_function;
     EngineContext::get().get_script_sys().execute_script(result);
  }
}
//On Activate Event
void Player_System::On_Activate(uint16_t id,bool val){
  player_data* ply=get_player(id);
  uint8_t func_target=(val==true)?Function_On_Activate:Function_On_Desactivate;
  Player_Scripts script_target=ply->scripts[func_target];
  Transform_Data* transf=EngineContext::get().get_scene().get_transform_sys()->get_transform(id);

  std::string call_function=EngineContext::get().get_script_sys().get_function_Name(script_target.script_id,script_target.func_id);
  if(call_function!=""){
     Script_Result result;
     uint8_t count_args=5;
     uint8_t count_returns=0;
     for(uint8_t i=0;i<count_args;i++){
        Script_Param param;
        switch(i){
           case 0: param.param_type=Script_Param_Type_Uint;param.int_val=id;break;
           case 1:param.param_type=Script_Param_Type_Float;param.float_val=transf->x;break;
           case 2:param.param_type=Script_Param_Type_Float;param.float_val=transf->y;break;
           case 3:param.param_type=Script_Param_Type_Float;param.float_val=ply->speed_x;break;
           case 4:param.param_type=Script_Param_Type_Float;param.float_val=ply->speed_y;break;

           default:break;
        }
        result.args.push_back(param);
     }
     for(uint8_t i=0;i<count_returns;i++){
        Script_Param param;
        switch(i){
          default:break;
        }
        result.return_values.push_back(param);
     }
     result.return_expected_count=count_returns;
     result.function_call=call_function;
     EngineContext::get().get_script_sys().execute_script(result);
  }
}

