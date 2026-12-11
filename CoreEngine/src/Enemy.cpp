#include "Enemy.h"
#include<EngineContext.h>

//Reserve Memroy for the System
void Enemy_System::Reserve_Memory(uint16_t count_enemies,uint16_t count_entities){
    EntityToDense.assign(count_entities,0xFFFF);
    enemies_list.reserve(count_enemies);
}

//Free the System
void Enemy_System::Free_Memory(){
   EntityToDense.clear();
   enemies_list.clear();
}

//Update the Enemy
void Enemy_System::update_enemy(uint16_t id,float dt){
  Enemy_Data* target=get_enemy(id);
  if(target==NULL){
     return;
  }
  std::bitset<64> mask=EngineContext::get().get_scene().get_mask(id);

  if(HasComponentBit(mask,RIGIDBODY_COMP)==false){
       return;
  }
  Transform_Data* transf=EngineContext::get().get_scene().get_transform_sys()->get_transform(id);
  Enemy_Scripts script_target=target->scripts[Function_Update];
  std::string call_function=EngineContext::get().get_script_sys().get_function_Name(script_target.script_id,script_target.func_id);
  if(call_function!=""){
     Script_Result result;
     uint8_t count_args=7;
     uint8_t count_returns=0;
     for(uint8_t i=0;i<count_args;i++){
        Script_Param param;
        switch(i){
           case 0: param.param_type=Script_Param_Type_Uint;param.uint_val=id;break;
           case 1: param.param_type=Script_Param_Type_Float;param.float_val=dt;break;
           case 2:param.param_type=Script_Param_Type_Float;param.float_val=transf->x;break;
           case 3:param.param_type=Script_Param_Type_Float;param.float_val=transf->y;break;
           case 4: param.param_type=Script_Param_Type_Uint;param.uint_val=target->enemy_type;break;
           case 5:param.param_type=Script_Param_Type_Float;param.float_val=target->speed_x;break;
           case 6:param.param_type=Script_Param_Type_Float;param.float_val=target->speed_y;break;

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

//Init Event
void Enemy_System::on_init(uint16_t id){
  Transform_Data* transf=EngineContext::get().get_scene().get_transform_sys()->get_transform(id);
  Enemy_Data* target=get_enemy(id);
  Enemy_Scripts script_target=target->scripts[Function_On_Init];
  std::string call_function=EngineContext::get().get_script_sys().get_function_Name(script_target.script_id,script_target.func_id);
  if(call_function!=""){
     Script_Result result;
     uint8_t count_args=6;
     uint8_t count_returns=0;
     for(uint8_t i=0;i<count_args;i++){
        Script_Param param;
        switch(i){
           case 0: param.param_type=Script_Param_Type_Uint;param.uint_val=id;break;
           case 1: param.param_type=Script_Param_Type_Float;param.float_val=transf->x;break;
           case 2: param.param_type=Script_Param_Type_Float;param.float_val=transf->y;break;
           case 3: param.param_type=Script_Param_Type_Float;param.float_val=target->enemy_type;break;
           case 4: param.param_type=Script_Param_Type_Float;param.float_val=target->speed_x;break;
           case 5: param.param_type=Script_Param_Type_Float;param.float_val=target->speed_y;break;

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

//Trigger Event
void Enemy_System::on_trigger(uint16_t id,uint16_t id_other,bool begin_ev){
  uint8_t func_target=(begin_ev==true)?Function_On_Trigger:Function_On_Trigger_Exit;
  Enemy_Data* target=get_enemy(id);
  Enemy_Scripts script_target=target->scripts[func_target];
  std::string call_function=EngineContext::get().get_script_sys().get_function_Name(script_target.script_id,script_target.func_id);
  if(call_function!=""){
     Script_Result result;
     uint8_t count_args=5;
     uint8_t count_returns=0;
     for(uint8_t i=0;i<count_args;i++){
        Script_Param param;
        switch(i){
           case 0: param.param_type=Script_Param_Type_Uint;param.uint_val=id;break;
           case 1: param.param_type=Script_Param_Type_Uint;param.uint_val=id_other;break;
           case 2: param.param_type=Script_Param_Type_Uint;param.uint_val=target->enemy_type;break;
           case 3: param.param_type=Script_Param_Type_Float;param.float_val=target->speed_x;break;
           case 4: param.param_type=Script_Param_Type_Float;param.float_val=target->speed_y;break;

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

//Collision Event
void Enemy_System::on_collision(uint16_t id,uint16_t id_other,float norm_x,float norm_y,bool begin_ev){
  uint8_t func_target=(begin_ev==true)?Function_On_Collision:Function_On_Collision_Exit;
  Enemy_Data* target=get_enemy(id);
  Enemy_Scripts script_target=target->scripts[func_target];
  std::string call_function=EngineContext::get().get_script_sys().get_function_Name(script_target.script_id,script_target.func_id);
  if(call_function!=""){
     Script_Result result;
     uint8_t count_args=7;
     uint8_t count_returns=0;
     for(uint8_t i=0;i<count_args;i++){
        Script_Param param;
        switch(i){
           case 0: param.param_type=Script_Param_Type_Uint;param.uint_val=id;break;
           case 1: param.param_type=Script_Param_Type_Uint;param.uint_val=id_other;break;
           case 2: param.param_type=Script_Param_Type_Float;param.float_val=norm_x;break;
           case 3: param.param_type=Script_Param_Type_Float;param.float_val=norm_y;break;
           case 4: param.param_type=Script_Param_Type_Uint;param.uint_val=target->enemy_type;break;
           case 5: param.param_type=Script_Param_Type_Float;param.float_val=target->speed_x;break;
           case 6: param.param_type=Script_Param_Type_Float;param.float_val=target->speed_y;break;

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
//Activate Evente
void Enemy_System::on_activate(uint16_t id,bool val){
  uint8_t func_target=(val==true)?Function_On_Activate:Function_On_Desactivate;
  Transform_Data* transf=EngineContext::get().get_scene().get_transform_sys()->get_transform(id);
  Enemy_Data* target=get_enemy(id);
  Enemy_Scripts script_target=target->scripts[func_target];
  std::string call_function=EngineContext::get().get_script_sys().get_function_Name(script_target.script_id,script_target.func_id);
  if(call_function!=""){
     Script_Result result;
     uint8_t count_args=6;
     uint8_t count_returns=0;
     for(uint8_t i=0;i<count_args;i++){
        Script_Param param;
        switch(i){
           case 0: param.param_type=Script_Param_Type_Uint;param.uint_val=id;break;
           case 1: param.param_type=Script_Param_Type_Float;param.float_val=transf->x;break;
           case 2: param.param_type=Script_Param_Type_Float;param.float_val=transf->y;break;
           case 3: param.param_type=Script_Param_Type_Uint;param.uint_val=target->enemy_type;break;
           case 4: param.param_type=Script_Param_Type_Float;param.float_val=target->speed_x;break;
           case 5: param.param_type=Script_Param_Type_Float;param.float_val=target->speed_y;break;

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
//Register the Enemy
void Enemy_System::register_Enemy(uint16_t id,uint8_t type_enemy,float speed_x,float speed_y,std::vector<Enemy_Scripts> scripts){
   if(id>=EntityToDense.size()){
       return;
   }
   uint16_t next_id=enemies_list.size();
   EntityToDense[id]=next_id;
   Enemy_Data enemy;
   enemy.speed_x=speed_x;
   enemy.speed_y=speed_y;
   enemy.enemy_type=type_enemy;
   enemy.scripts=scripts;
   enemies_list.push_back(enemy);
}

//Get the Enemy
Enemy_Data* Enemy_System:: get_enemy(uint16_t id){
    if(id>=EntityToDense.size()){
          return NULL;
    }
    return &enemies_list[EntityToDense[id]];
}

