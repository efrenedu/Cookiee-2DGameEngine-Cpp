#include "Inventory.h"
#include<iostream>
#include<EngineContext.h>

//Free the System
void Inventory::Free_System(){
   inventory_list.clear();
   entitytoDense.clear();
}

//Reserve Memory for the System
void Inventory::reserve_memory(uint16_t inventory_count,uint16_t entity_count){
    inventory_list.reserve(inventory_count);
    entitytoDense.assign(entity_count,0xFFFF);

}

//Register a Invetory
void Inventory::register_Inventory(uint16_t id,uint8_t inventory_type,uint16_t limit_money,uint16_t max_items,uint8_t max_weight,uint8_t columns,uint8_t rows,uint8_t items_perbag,uint8_t max_Bags){
    if(id>=entitytoDense.size()){
        return;
    }
    Inventory_Data val;
    val.inventory_type=inventory_type;
    switch(inventory_type){
       case Inventory_Type_Grid_Slots:{
          val.grid_data.columns_grid=columns;
          val.grid_data.rows_grid=rows;
          max_items=columns*rows;
          break;
       }
       case Inventory_Type_MultiBag:{
          val.bag_data.max_bags=max_Bags;
          val.bag_data.max_items_perBag=items_perbag;
          break;
       }
        case Inventory_Type_Weight_Slots:{
          val.weight_data.max_weight=max_weight;
          val.weight_data.actual_weight=0;
          break;
       }
       default:break;
    }
    val.limit_items=max_items;
    val.limit_money=limit_money;
    val.open=false;
    val.money=0;
    Item_Inventory default_val;
    default_val.item_id=0xFFFF;
    default_val.item_amount=0;
    default_val.limit_carry=0;
    val.items_inside.assign(max_items,default_val);
    entitytoDense[id]=inventory_list.size();
    inventory_list.push_back(val);

}

//Get the Invetory Target
Inventory_Data* Inventory::get_Inventory_data(uint16_t id){
   if(id>=entitytoDense.size()){
      return NULL;
   }
   uint16_t index=entitytoDense[id];
   if(index>=inventory_list.size()){
      return NULL;
   }
   return &inventory_list[entitytoDense[id]];
}

//Add or Accumulate the Item On Inventory
uint16_t Inventory::add_Item(uint16_t inv_id,uint16_t item_id,uint16_t cant_add,bool is_dinamic){
    Inventory_Data* inv=get_Inventory_data(inv_id);
    if(inv==NULL){
         return cant_add;
    }
    if(item_id>=0xFFFF || cant_add<1){
          return cant_add;
    }
    bool is_unique=false;
    uint16_t max_amount=1;
    if(is_dinamic){
        Dinamic_ItemDef* dinamic_defs=EngineContext::get().get_catalog_sys().get_dinamic_item(item_id);
        if(dinamic_defs==NULL){
            return cant_add;
        }
        const ItemDef*defs=EngineContext::get().get_catalog_sys().getItem(dinamic_defs->base_item);
        if(defs==NULL){
            return cant_add;
        }
       is_unique=defs->is_unique;
       max_amount=defs->max_amount;
    }
    else{
        const ItemDef* defs=EngineContext::get().get_catalog_sys().getItem(item_id);
        if(defs==NULL){
           return cant_add;
       }
       is_unique=defs->is_unique;
       max_amount=defs->max_amount;
    }

    uint8_t inv_type=inv->inventory_type;
    int16_t index_add=-1;
    int16_t  index_found=-1;
    uint16_t excesive_amount=0;
    uint16_t expand_carry_item=0;
    uint16_t limit_item=0;
    auto it=inv->expand_carry_items.find(item_id);
    if(it!=inv->expand_carry_items.end()){
        expand_carry_item=it->second;
    }

    for(uint16_t i=0;i<inv->items_inside.size();i++){
        if(inv->items_inside[i].item_id>=0xFFFF){
           //Slot without Item
           if(index_add==-1){
              switch(inv->inventory_type){
                 case Inventory_Type_Grid_Slots:{

                     break;
                 }
                 case Inventory_Type_MultiBag:{
                      break;
                 }
                 case Inventory_Type_Weight_Slots:{
                     break;
                 }
                 case Inventory_Type_One_Slot:{
                     index_add=i;
                    break;
                 }
                 default:break;
              }
           }
           continue;
        }
        if(inv->items_inside[i].item_id==item_id && index_found==-1){
            //Slot with the Item to Add
            uint16_t limit_carry=inv->items_inside[i].limit_carry;
            uint16_t cant_carry=inv->items_inside[i].item_amount;
            limit_item=limit_carry+expand_carry_item;
            uint16_t target_cant=cant_carry+cant_add;
            if(is_unique){
                index_found=i;
                if(cant_carry>=limit_item){
                     return cant_add;
                }
            }
            else{
                if(cant_carry>=limit_item){
                     continue;
                }
                index_found=i;
            }
            if(target_cant>limit_item){
                 excesive_amount=target_cant-limit_item;
                 target_cant=limit_item;
            }
            cant_add=target_cant;
            i=inv->items_inside.size();
        }
    }
    if(index_add!=-1 || index_found!=-1){
      uint16_t limit_carry=max_amount;
      if(index_found!=-1){
        inv->items_inside[index_found].item_amount=cant_add;
      }
      else {
        limit_item=limit_carry+expand_carry_item;
        if(cant_add>limit_item){
             excesive_amount=cant_add-limit_item;
             cant_add=limit_item;
        }
        inv->items_inside[index_add].item_id=item_id;
        inv->items_inside[index_add].item_amount=cant_add;
        inv->items_inside[index_add].limit_carry=limit_carry;
        inv->items_inside[index_add].is_dinamic=is_dinamic;
      }

      switch(inv->inventory_type){
         case Inventory_Type_Grid_Slots:{

            break;
         }
         case Inventory_Type_MultiBag:{
            break;
         }
         case Inventory_Type_Weight_Slots:{
            break;
         }
         default:break;
      }
      if(excesive_amount>0 && is_unique==false){
         //Insert the Restant Item Amount on Available Slots
         uint16_t amount_inviable=0;
         while(excesive_amount>0 && limit_item>0){
              uint16_t cant_target=(excesive_amount>=limit_item)?limit_item:excesive_amount;
              amount_inviable+=add_Item(inv_id,item_id,cant_target,is_dinamic);
              excesive_amount-=limit_item;
         }
         excesive_amount=amount_inviable;
      }
      return excesive_amount;
    }
    return cant_add;

 }

//Consume the Indicated Item
bool Inventory::consume_item(uint16_t inv_id,uint16_t item_id,uint16_t cant_remove){
    Inventory_Data* inv=get_Inventory_data(inv_id);
    if(inv==NULL){
         return false;
    }
    uint16_t index=get_SlotIndex(inv_id,item_id);
    if(index>=inv->items_inside.size()){
         return false;
    }
    Item_Inventory itm=inv->items_inside[index];
    uint8_t type_itm=0;

    if(itm.is_dinamic){
        Dinamic_ItemDef* dinamic_defs=EngineContext::get().get_catalog_sys().get_dinamic_item(item_id);
        if(dinamic_defs==NULL){
             return false;
        }
        const ItemDef* defs=EngineContext::get().get_catalog_sys().getItem(dinamic_defs->base_item);
        if(defs==NULL){
           return false;
        }
    }
    else{
       const ItemDef* defs=EngineContext::get().get_catalog_sys().getItem(item_id);
       if(defs==NULL){
           return false;
       }
    }

    for(uint16_t i=0;i<inv->items_inside.size();i++){
        if(inv->items_inside[i].item_id==item_id){
            int16_t next_cant=inv->items_inside[i].item_amount;
            next_cant-=cant_remove;
            if(next_cant<=0){
                next_cant=0;
                inv->items_inside[i].item_id=0xFFFF;
            }
            inv->items_inside[i].item_amount=next_cant;
            return true;
        }
    }
    return false;

}
//Use a Item of Inventory
bool Inventory::use_item(uint16_t inv_id,uint16_t slot_index){
    Inventory_Data* inv=get_Inventory_data(inv_id);
    if(inv==NULL ){
         return false;
    }
    if(slot_index>=inv->items_inside.size()){
        return false;
    }

    Item_Inventory itm=inv->items_inside[slot_index];
    if(itm.item_amount<=0){
          return false;
    }
    if(itm.is_dinamic){
        Dinamic_ItemDef* dinamic_def=EngineContext::get().get_catalog_sys().get_dinamic_item(itm.item_id);
        if(dinamic_def==NULL){
             return false;
        }
        const ItemDef *def=EngineContext::get().get_catalog_sys().getItem(dinamic_def->base_item);
        trigger_itemAction(inv_id,def,dinamic_def);
    }
    else{
        const ItemDef *def=EngineContext::get().get_catalog_sys().getItem(itm.item_id);
        trigger_itemAction(inv_id,def,NULL);

    }
    return true;
}

//Trigger the Action of Item When it is used
void Inventory::trigger_itemAction(uint16_t inv_id,const ItemDef* def,Dinamic_ItemDef* dinamic_def){
    Inventory_Data* inv=get_Inventory_data(inv_id);
    if(inv==NULL || def==NULL){
         return ;
    }
    switch(def->itemType){
        case Item_Type_Consumible:{
           std::cout<<"consumible"<<std::endl;
           uint16_t id_item=def->itemId;
           uint16_t heal_recover_amount=def->data_defs.consumibleData.base_health;
           uint16_t magic_recover_amount=def->data_defs.consumibleData.base_magic;
           uint32_t mask_effects=def->data_defs.consumibleData.effects_mask;
           std::vector<int16_t>stats_changes=def->stats_base;
           if(dinamic_def!=NULL){
              id_item=dinamic_def->item_id;
              float porcent_increase=dinamic_def->porcent_update*dinamic_def->update_level;
              heal_recover_amount+=(heal_recover_amount*porcent_increase);
              magic_recover_amount+=(magic_recover_amount*porcent_increase);
              for(uint8_t i=0;i<stats_changes.size();i++){
                   stats_changes[i]+=stats_changes[i]*porcent_increase;
              }
           }
           EngineContext::get().get_scene().get_combat_sys()->Apply_Recover(inv_id,heal_recover_amount,magic_recover_amount);

           consume_item(inv_id,id_item,1);
           std::cout<<"remain"<<get_item_amount(inv_id,id_item)<<std::endl;
           break;
        }
        case Item_Type_Armor:{
           std::cout<<"armor"<<std::endl;
           break;
        }
        case Item_Type_Weapon:{
           std::cout<<"weapon"<<std::endl;
           break;
        }
        default:break;
    }
}
//Return True if The Item Exist On Inventory
bool Inventory::Item_Exist(uint16_t inv_id,uint16_t item_id){
    Inventory_Data* inv=get_Inventory_data(inv_id);
    if(inv==NULL){
         return false;
    }
    for(uint16_t i=0;i<inv->items_inside.size();i++){
        if(inv->items_inside[i].item_id==item_id){
            return true;
        }
    }
    return false;
}

//Verify if the Item Exist on Any Inventory Register
bool Inventory:: Item_Exist_On_Any_Inventory(uint16_t id_item){
 for(uint16_t i=0;i<inventory_list.size();i++){
    for(Item_Inventory itm:inventory_list[i].items_inside){
         if(itm.item_id==id_item){
              return true;
         }
    }
 }
 return false;

}
//Get the Amount of a Item
uint16_t Inventory::get_item_amount(uint16_t inv_id,uint16_t id_item){
    Inventory_Data* inv=get_Inventory_data(inv_id);
    if(inv==NULL || id_item>=0xFFFF){
        return 0;
    }
    uint16_t res=0;
    for(uint8_t i=0;i<inv->items_inside.size();i++){
         if(inv->items_inside[i].item_id==id_item){
            res+=inv->items_inside[i].item_amount;
         }
    }
    return res;
}

//Set Expand Carry for a Item Id
void Inventory::set_expand_carry_value(uint16_t inv_id,uint16_t item_id,uint16_t cant){
    Inventory_Data* inv=get_Inventory_data(inv_id);
    if(inv==NULL || item_id>=0xFFFF){
        return ;
    }
    if(cant>0){
         inv->expand_carry_items[item_id]=cant;
    }
}

void Inventory::set_limit_money(uint16_t inv_id,uint16_t new_limit){
    Inventory_Data* inv=get_Inventory_data(inv_id);
    if(inv==NULL || new_limit<=0){
        return ;
    }
    inv->limit_money=new_limit;
}

//Get the Slot Index by Item Id
uint16_t Inventory::get_SlotIndex(uint16_t inv_id,uint16_t item_id){
    Inventory_Data* inv=get_Inventory_data(inv_id);
    if(inv==NULL){
         return 0xFFFF;
    }
    for(uint16_t i=0;i<inv->items_inside.size();i++){
        if(inv->items_inside[i].item_id==item_id){
            return i;
        }
    }
    return 0xFFFF;
}

//Get the Item by Slot Index
uint16_t Inventory::get_itemId(uint16_t inv_id,uint8_t slot_index ){
   Inventory_Data* inv=get_Inventory_data(inv_id);
   if(inv==NULL){
         return 0xFFFF;
   }
   if(slot_index>=inv->items_inside.size()){
      return 0xFFFF;
   }
   return inv->items_inside[slot_index].item_id;
}

//Add Money to the Inventory
uint16_t Inventory::add_money(uint16_t inv_id,uint16_t cant){
  Inventory_Data* inv=get_Inventory_data(inv_id);
  if(inv==NULL){
     return cant;
  }
  uint16_t next_cant=inv->money+cant;
  uint16_t excess_amount=0;
  if(next_cant>inv->limit_money){
    excess_amount=next_cant-inv->limit_money;
    next_cant=inv->limit_money;
  }
  inv->money=next_cant;
  return excess_amount;
}
//Remove Money of Inventory
void Inventory::remove_money(uint16_t inv_id,uint16_t cant){
  Inventory_Data* inv=get_Inventory_data(inv_id);
  if(inv==NULL){
     return;
  }
  uint16_t next_cant=(cant>=inv->money)?0:inv->money-cant;
  inv->money=next_cant;
}
uint16_t Inventory::get_money(uint16_t inv_id){
  Inventory_Data* inv=get_Inventory_data(inv_id);
  if(inv==NULL){
     return 0;
  }
  return inv->money;
}

// Return True if Has the Indicated Money
bool Inventory::has_money(uint16_t inv_id,uint16_t cant){
  Inventory_Data* inv=get_Inventory_data(inv_id);
  if(inv==NULL){
     return false;
  }
  if(inv->money>=cant){
      return true;
  }
  return false;
}

void Inventory::organize(uint16_t inv_id,uint8_t method){}

//Exposed Functions to Lua
int Inventory::lua_add_Item(lua_State* L){
  uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t item_id=static_cast<uint16_t>(lua_tointeger(L,2));
  int16_t item_count=static_cast<int16_t>(lua_tointeger(L,3));
  bool is_dinamic=(bool)lua_toboolean(L,4);
  uint16_t res=EngineContext::get().get_scene().get_inventory_sys()->add_Item(inv_id,item_id,item_count,is_dinamic);

  lua_pushinteger(L,static_cast<lua_Integer>(res));
  return 1;
}
int Inventory::lua_consume_Item(lua_State* L){
  uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t item_id=static_cast<uint16_t>(lua_tointeger(L,2));
  int16_t item_count=static_cast<int16_t>(lua_tointeger(L,3));
  bool res=EngineContext::get().get_scene().get_inventory_sys()->consume_item(inv_id,item_id,item_count);
  lua_pushboolean(L,res);
  return 1;
}
int Inventory::lua_Item_Exist(lua_State*L){
  uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t item_id=static_cast<uint16_t>(lua_tointeger(L,2));
  bool res=EngineContext::get().get_scene().get_inventory_sys()->Item_Exist(inv_id,item_id);
  lua_pushboolean(L,res);
  return 1;
}
int Inventory::lua_getItem_bySlot(lua_State*L){
  uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t slot_index=static_cast<uint16_t>(lua_tointeger(L,2));
  uint16_t res=EngineContext::get().get_scene().get_inventory_sys()->get_itemId(inv_id,slot_index);
  lua_pushinteger(L,res);
  return 1;
}
int Inventory::lua_getSlot_byItem(lua_State* L){
  uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t item_id=static_cast<uint16_t>(lua_tointeger(L,2));
  uint16_t res=EngineContext::get().get_scene().get_inventory_sys()->get_SlotIndex(inv_id,item_id);
  lua_pushinteger(L,res);
  return 1;
}
int Inventory::lua_add_Money(lua_State* L){
  uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t money=static_cast<uint16_t>(lua_tointeger(L,2));
  uint16_t excess=EngineContext::get().get_scene().get_inventory_sys()->add_money(inv_id,money);
  lua_pushinteger(L,static_cast<lua_Integer>(excess));
  return 1;
}
int Inventory::lua_remove_Money(lua_State* L){
  uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t money=static_cast<uint16_t>(lua_tointeger(L,2));
  EngineContext::get().get_scene().get_inventory_sys()->remove_money(inv_id,money);
  return 0;
}
int Inventory::lua_has_Money(lua_State* L){
  uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t money=static_cast<uint16_t>(lua_tointeger(L,2));
  bool res=EngineContext::get().get_scene().get_inventory_sys()->has_money(inv_id,money);
  lua_pushboolean(L,res);
  return 1;
}
int Inventory::lua_get_money(lua_State* L){
  uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t  val=EngineContext::get().get_scene().get_inventory_sys()->get_money(inv_id);
  lua_pushinteger(L,static_cast<lua_Integer>(val));
  return 1;
}
int Inventory::lua_get_item_amount(lua_State* L){
  uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
  uint16_t item_id=static_cast<uint16_t>(lua_tointeger(L,2));
  uint16_t amount=EngineContext::get().get_scene().get_inventory_sys()->get_item_amount(inv_id,item_id);
  lua_pushinteger(L,static_cast<lua_Integer>(amount));
  return 1;
}
int Inventory::lua_set_expand_carry(lua_State* L){
   uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
   uint16_t item_id=static_cast<uint16_t>(lua_tointeger(L,2));
   uint16_t amount=static_cast<uint16_t>(lua_tointeger(L,3));
   EngineContext::get().get_scene().get_inventory_sys()->set_expand_carry_value(inv_id,item_id,amount);
   return 0;
}
int Inventory::lua_set_limit_money(lua_State*L){
   uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
   uint16_t amount=static_cast<uint16_t>(lua_tointeger(L,2));
   EngineContext::get().get_scene().get_inventory_sys()->set_limit_money(inv_id,amount);
   return 0;
}
int Inventory::lua_use_item(lua_State* L){
   uint16_t inv_id=static_cast<uint16_t>(lua_tointeger(L,1));
   uint16_t slot_index=static_cast<uint16_t>(lua_tointeger(L,2));
   bool res=EngineContext::get().get_scene().get_inventory_sys()->use_item(inv_id,slot_index);
   lua_pushboolean(L,res);
   return 1;
}
