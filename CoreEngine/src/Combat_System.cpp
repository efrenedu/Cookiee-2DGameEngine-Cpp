#include "Combat_System.h"
#include<EngineContext.h>

//Reserve Memory
void Combat_System::Reserve_Memory(uint16_t combat_count,uint16_t entities_count){
   list_combat_data.reserve(combat_count);
   EntitytoDense.assign(entities_count,0xFFFF);
}

//Free the System
void Combat_System:: Free_System(){
    list_combat_data.clear();
    EntitytoDense.clear();
}

//Register a Entity
void Combat_System::Register_Entity(uint16_t id,uint16_t initial_life,uint16_t initial_magic,float Life_Regeneration,float Energy_Regeneration,std::vector<uint16_t>initial_stats){
    uint16_t next_id=list_combat_data.size();
    Combat_Data c_data;
    c_data.life=initial_life;
    c_data.max_life=initial_life;
    c_data.energy=initial_magic;
    c_data.max_energy=initial_magic;
    c_data.is_dead=false;
    for(uint8_t i=0;i<Stat_Type_Count;i++){
        Combat_Stat stat;
        stat.type=i;
        stat.actual_value=initial_stats[i];
        stat.base_value=initial_stats[i];
        c_data.stats.push_back(stat);
    }
    list_combat_data.push_back(c_data);
    EntitytoDense[id]=next_id;
}

//Update Entity Combat Data
void Combat_System::update_entity(uint16_t id,float dt){
  Combat_Data* c_data=get_combat_data(id);
  if(c_data==NULL){
     return;
  }
  if(c_data->is_dead){
      return;
  }
  if(c_data->life<=0){
      c_data->life=0;
      c_data->is_dead=true;
      c_data->effect_apply.clear();
  }
  for(uint16_t i=0;i<c_data->effect_apply.size();i++){
     float next_time=c_data->effect_apply[i].count_effect;
     next_time+=dt;
     if(next_time>=c_data->effect_apply[i].max_time_effect){
         c_data->effect_apply[i]=c_data->effect_apply.back();
         c_data->effect_apply.pop_back();
         break;
     }
     c_data->effect_apply[i].count_effect=next_time;
     switch(c_data->effect_apply[i].effect_id){
        default:break;
     }
  }
}

//Get combat Data of Entity
Combat_Data* Combat_System:: get_combat_data(uint16_t id){
    if(id>=EntitytoDense.size()){
        return NULL;
    }
    return &list_combat_data[EntitytoDense[id]];
}

//Apply Skill
void Combat_System::Apply_Skill(uint16_t entity,uint16_t skill_id){
}


//Apply Direct Damage
void Combat_System:: Apply_Damage(uint16_t entity,uint16_t amount){
    Combat_Data* c_data=get_combat_data(entity);
    if( c_data==NULL){
         return;
    }
    if(c_data->is_dead){
        return;
    }
    c_data->life-=amount;
}

//Recover Life or Magic Energy
void Combat_System:: Apply_Recover(uint16_t entity,uint16_t heal_amount,uint16_t magic_amount){
    Combat_Data* c_data=get_combat_data(entity);
    if( c_data==NULL){
         return;
    }
    if(c_data->life<=0){
         return;
    }
    c_data->life+=heal_amount;
    c_data->max_energy+=magic_amount;
    if(c_data->life>=c_data->max_life){
         c_data->life=c_data->max_life;
    }
    if(c_data->energy>=c_data->max_energy){
         c_data->energy=c_data->max_energy;
    }

}

//Apply Combat Effect
void Combat_System:: Apply_Effects(uint16_t entity,float time_effect,uint32_t mask_effects){
  Combat_Data* c_data=get_combat_data(entity);
  if( c_data==NULL){
         return;
  }
  for(uint8_t i=0;i<Effect_Type_Count;i++){
      if((mask_effects &(1U<<i))!=0){
         Combat_Effect effect;
         effect.count_effect=0;
         effect.effect_id=i;
         effect.max_time_effect=time_effect;
         c_data->effect_apply.push_back(effect);
      }
  }
}
bool Combat_System::entity_dead(uint16_t id){
  Combat_Data* c_data=get_combat_data(id);
  if( c_data==NULL){
         return false;
  }
  return c_data->is_dead;
}

//Exposed Functions to Lua
int Combat_System::lua_apply_damage(lua_State* L){
  uint16_t id_entity=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t damage_amount=static_cast<uint16_t>(lua_tointeger(L,2));
  EngineContext::get().get_scene().get_combat_sys()->Apply_Damage(id_entity,damage_amount);
  return 0;
}
int Combat_System::lua_apply_skill(lua_State* L){
  uint16_t id_entity=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t skill_id=static_cast<uint16_t>(lua_tointeger(L,2));
  EngineContext::get().get_scene().get_combat_sys()->Apply_Skill(id_entity,skill_id);

  return 0;
}
int Combat_System::lua_apply_effects(lua_State* L){
  uint16_t id_entity=static_cast<uint16_t>(lua_tointeger(L,1));
  uint32_t effects_mask=static_cast<uint32_t>(lua_tointeger(L,2));
  float time_effects=(float)lua_tointeger(L,3);
  EngineContext::get().get_scene().get_combat_sys()->Apply_Effects(id_entity,time_effects,effects_mask);

  return 0;
}
int Combat_System::lua_apply_recover(lua_State* L){
  uint16_t id_entity=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t heal_recover_amount=static_cast<uint16_t>(lua_tointeger(L,2));
  uint16_t magic_recover_amount=static_cast<uint16_t>(lua_tointeger(L,3));
  EngineContext::get().get_scene().get_combat_sys()->Apply_Recover(id_entity,heal_recover_amount,magic_recover_amount);

  return 0;
}
int Combat_System::lua_get_life_data(lua_State* L){
   uint16_t id_entity=static_cast<uint16_t>(lua_tointeger(L,1));
   Combat_Data* combat=EngineContext::get().get_scene().get_combat_sys()->get_combat_data(id_entity);
   int16_t life=0;
   int16_t max_life=0;
   if(combat!=NULL){
      life=combat->life;
      max_life=combat->max_life;
   }
   lua_pushinteger(L,static_cast<lua_Integer>(life));
   lua_pushinteger(L,static_cast<lua_Integer>(max_life));

   return 2;
}
int Combat_System::lua_get_energy_data(lua_State* L){
   uint16_t id_entity=static_cast<uint16_t>(lua_tointeger(L,1));
   Combat_Data* combat=EngineContext::get().get_scene().get_combat_sys()->get_combat_data(id_entity);
   uint16_t energy=0;
   uint16_t max_energy=0;
   if(combat!=NULL){
      energy=combat->energy;
      max_energy=combat->max_energy;
   }
   lua_pushinteger(L,static_cast<lua_Integer>(energy));
   lua_pushinteger(L,static_cast<lua_Integer>(max_energy));

   return 2;
}
int Combat_System::lua_get_effects_on_entity(lua_State* L){
   uint16_t id_entity=static_cast<uint16_t>(lua_tointeger(L,1));
   Combat_Data* combat=EngineContext::get().get_scene().get_combat_sys()->get_combat_data(id_entity);
   lua_createtable(L,0,2);
   lua_createtable(L,combat->effect_apply.size(),0);
   for(uint16_t i=0;i<combat->effect_apply.size();i++){
      Combat_Effect effect=combat->effect_apply[i];
      lua_createtable(L,0,2);
      uint16_t effect_id=effect.effect_id;
      float time_left=effect.max_time_effect-effect.count_effect;
      lua_pushinteger(L,static_cast<lua_Integer>(effect_id));
      lua_setfield(L,-2,"Effect_Id");
      lua_pushnumber(L,static_cast<lua_Number>(time_left));
      lua_setfield(L,-2,"Time_Left");
      lua_rawseti(L,-2,i+1);
   }
   lua_setfield(L,-2,"Effect_List");
   return 1;
}

int Combat_System::lua_entity_dead(lua_State* L){
   uint16_t id_entity=static_cast<uint16_t>(lua_tointeger(L,1));
   bool res=EngineContext::get().get_scene().get_combat_sys()->entity_dead(id_entity);
   lua_pushboolean(L,res);
   return 1;
}
