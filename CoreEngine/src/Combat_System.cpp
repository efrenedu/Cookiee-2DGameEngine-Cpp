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
void Combat_System::Register_Entity(uint16_t id){
    uint16_t next_id=list_combat_data.size();
    Combat_Data c_data;
    list_combat_data.push_back(c_data);
    EntitytoDense[id]=next_id;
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

//Apply Item Effects
void Combat_System::Apply_Item(uint16_t entity,uint16_t item){
}

//Apply Direct Damage
void Combat_System:: Apply_Damage(uint16_t entity,float amount){
}

//Recover Damage Received
void Combat_System:: Recover_Damage(uint16_t entity,float amount){
}

//Apply Combat Effect
void Combat_System:: Apply_Effects(uint16_t entity,float time_effect,uint16_t id_effect){
}
