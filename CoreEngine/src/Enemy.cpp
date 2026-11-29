#include "Enemy.h"
#include<Scene.h>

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
void Enemy_System::update_enemy(std::bitset<64> mask,uint16_t index,Scene* target_scene,float dt){

}

//Register the Enemy
void Enemy_System::register_Enemy(uint16_t id,std::vector<Enemy_Scripts> scripts){
   if(id>=EntityToDense.size()){
       return;
   }
   uint16_t next_id=enemies_list.size();
   EntityToDense[id]=next_id;
   Enemy_Data enemy;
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

