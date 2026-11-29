#include "Catalog_DataBase.h"
#include<iostream>

//Free Memory of System
void Catalog_DataBase_System::Free_System(){
    items.clear();
    powerups.clear();
    skills.clear();
    effects.clear();
}

//Init the System and Assign the Data
void Catalog_DataBase_System::Init(std::string src_defs){

}

//Getter Methods
const ItemDef* Catalog_DataBase_System:: getItem(uint16_t id){
    if(id>=items.size()){
          return NULL;
    }
    return &items[id];
}

const SkillDef* Catalog_DataBase_System::getSkill(uint16_t id){
    if(id>=skills.size()){
          return NULL;
    }
    return &skills[id];
}

const PowerUpDef* Catalog_DataBase_System::getPowerup(uint16_t id){
   if(id>=powerups.size()){
          return NULL;
    }
    return &powerups[id];
}

const CombatEffectDef*Catalog_DataBase_System:: get_combateEffect(uint16_t id){
   if(id>=effects.size()){
          return NULL;
    }
    return &effects[id];
}

