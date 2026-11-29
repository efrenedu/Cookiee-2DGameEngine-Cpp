#include "Interactuable.h"

//Reserve Memory for the System
void Interactuable::reserve_memory(uint16_t count_interactuables,uint16_t count_entities){
     list_interactuables.reserve(count_interactuables);
     EntitytoDense.assign(count_entities,0xFFFF);
}

//Free the System
void Interactuable::free_system(){
   list_interactuables.clear();
}

//Update the Interactuable
void Interactuable:: update_interactuable(std::bitset<64> mask,uint16_t index,Scene* target_scene,float dt){


}

//Register a Interactuable
void Interactuable::register_interactuable(uint16_t id,std::vector<Interactuable_Scripts> scripts){
     uint16_t next_id=list_interactuables.size();
     if(id>=EntitytoDense.size()){
         return;
     }
     Interactuable_Data interact;
     interact.scripts=scripts;
     EntitytoDense[id]=next_id;
     list_interactuables.push_back(interact);
}

//Get the Interactuable by Id
Interactuable_Data* Interactuable::get_interactuable(uint16_t id){

  if(id>=EntitytoDense.size()){
       return NULL;
   }
   return &list_interactuables[EntitytoDense[id]];
}
