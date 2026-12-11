#include "Catalog_DataBase.h"
#include<iostream>
#include<fstream>
#include<json.hpp>
#include<EngineContext.h>

//Free Memory of System
void Catalog_DataBase_System::Free_System(){
    items.clear();
    powerups.clear();
    skills.clear();
    effects.clear();
    removed_dinamic_ids.clear();
    dinamic_items.clear();
}

//Init the System and Assign the Data
void Catalog_DataBase_System::Init(std::string src_defs){
  src_defs="assets\\"+src_defs;
  std::ifstream file(src_defs);
  if(!file.is_open()){
    return ;
  }
  nlohmann::json json_dat;
  file>>json_dat;
  if(json_dat.contains("Items_List")){
    const auto items_json=json_dat["Items_List"];
    std::vector<std::string> fields_requerid={"item_id","max_amount","effects","type","money_cost","unique","Icon_Show"};
    for (const auto& element:items_json){
       bool invalid_element=false;
       for(std::string field:fields_requerid){
          if(!element.contains(field)){
              invalid_element=true;
              break;
          }
       }
       if(invalid_element==true){
           continue;
       }

       ItemDef next_item;
       next_item.itemId=element.value("item_id",0xFFFF);
       next_item.max_amount=element.value("max_amount",1);
       next_item.base_cost=element.value("money_cost",0);
       next_item.spriteIcon=element.value("Icon_Show",0xFFFF);
       next_item.is_unique=element.value("unique",0xFFFF);
       auto effects_json=element["effects"];
       uint16_t effect_mask=0;
       for(uint16_t effect_id:effects_json){
         effect_mask|=(1U<<effect_id);
       }
       next_item.itemType=element.value("type",0);
       switch(next_item.itemType){
          case Item_Type_Consumible:{
              std::vector<std::string> fields_consumible={"Life_Recover","Magic_Recover","Mask_Effects"};
              uint16_t life_recover=0;
              uint16_t magic_recover=0;
              uint32_t mask_effects=0;
              if(element.contains("Life_Recover")){
                life_recover=element.value("Life_Recover",0);
              }
              if(element.contains("Magic_Recover")){
                magic_recover=element.value("Magic_Recover",0);

              }
              if(element.contains("Mask_Effects")){
                mask_effects=element.value("Mask_Effects",0);

              }
              next_item.data_defs.consumibleData.base_health=life_recover;
              next_item.data_defs.consumibleData.base_magic=magic_recover;
              next_item.data_defs.consumibleData.effects_mask=mask_effects;
             break;
          }
          case Item_Type_Armor:{
             break;
          }
          case Item_Type_Weapon:{
             break;
          }
          default:break;
       }

       items.push_back(next_item);

    }

  }
  if(json_dat.contains("Skills_List")){


  }
  if(json_dat.contains("Effects_List")){


  }
  if(json_dat.contains("PowerUp_List")){


  }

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

//Register a Dinamic/Generated Item on the Game
uint16_t Catalog_DataBase_System::register_dinamic_item(uint16_t base_item,std::vector<uint16_t> addition_stats,float porcent_update,uint8_t level_update){
  Dinamic_ItemDef defs;
  if(base_item>=items.size()){
     return 0xFFFF;
  }
  defs.base_item=base_item;
  defs.additional_stats=addition_stats;
  defs.porcent_update=porcent_update;
  defs.update_level=level_update;
  uint16_t next_id=dinamic_items.size();
  if(dinamic_items.size()>0 && removed_dinamic_ids.size()>0){
    if((dinamic_items[dinamic_items.size()-1].item_id)!=next_id-1 ){
        next_id=removed_dinamic_ids[0];
        removed_dinamic_ids[0]=removed_dinamic_ids.back();
        removed_dinamic_ids.pop_back();
        std::stable_sort(removed_dinamic_ids.begin(),removed_dinamic_ids.end(),[](const uint16_t&a, const uint16_t& b){
            return a < b;
        });
    }
  }
  defs.item_id=next_id;
  dinamic_items.push_back(defs);
  std::stable_sort(dinamic_items.begin(),dinamic_items.end(),[](const Dinamic_ItemDef&a, const Dinamic_ItemDef& b){
        return a.item_id<b.item_id;
  });
  return next_id;
}

//get a Dinamic Item (Generated On GamePlay)
Dinamic_ItemDef* Catalog_DataBase_System::get_dinamic_item(uint16_t id_item){
   for(uint16_t i=0;i<dinamic_items.size();i++){
       if(id_item==dinamic_items[i].item_id){
          return &dinamic_items[i];
       }
   }
   return NULL;
}

//Verify Dinamic Items Unused and remove them
void Catalog_DataBase_System::verify_dinamic_items(){
   Scene scene=EngineContext::get().get_scene();
   Inventory* inv=scene.get_inventory_sys();
   Interactuable* interact=scene.get_interactuable_sys();
   std::vector<Dinamic_ItemDef> remanents;
   for(uint16_t i=0;i<dinamic_items.size();i++){
      bool exist_inventory=inv->Item_Exist_On_Any_Inventory(dinamic_items[i].item_id);
      bool requerid_for_chest=interact->Item_On_Any_Chest(dinamic_items[i].item_id);
      if(exist_inventory|| requerid_for_chest){
         remanents.push_back(dinamic_items[i]);
      }
      else{
         removed_dinamic_ids.push_back(dinamic_items[i].item_id);
      }
   }
   dinamic_items=remanents;
   std::stable_sort(removed_dinamic_ids.begin(),removed_dinamic_ids.end(),[](const uint16_t&a, const uint16_t& b){
        return a < b;
   });
}

//Exposed Function To Lua
int Catalog_DataBase_System::lua_verify_dinamic_items(lua_State* L){
  EngineContext::get().get_catalog_sys().verify_dinamic_items();
  return 0;
}
