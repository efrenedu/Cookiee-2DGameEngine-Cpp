#include "Interactuable.h"
#include<EngineContext.h>
#include<bitset>

//Reserve Memory for the System
void Interactuable::reserve_memory(uint16_t count_entities){
     Interactuable_Data default_val;
     Interactuable_Header header;
     header.mask=0;
     default_val.index_chest=0xFFFF;
     default_val.index_door=0xFFFF;
     default_val.index_hint=0xFFFF;
     default_val.index_mechanism=0xFFFF;
     default_val.index_npc=0xFFFF;
     default_val.index_pickup=0xFFFF;
     default_val.index_dinamic_pickup=0xFFFF;
     default_val.index_portal=0xFFFF;
     default_val.index_projectile=0xFFFF;
     default_val.index_trap=0xFFFF;
     default_val.header=header;
     EntitytoDense.assign(count_entities,default_val);
}

//Free the System
void Interactuable::free_system(){
   EntitytoDense.clear();
   doors.clear();
   dinamicPickups.clear();
   portals.clear();
   pickups.clear();
   chests.clear();
   projectiles.clear();
   traps.clear();
   npcs.clear();
   mechanisms.clear();
   hints.clear();
}

//Update the Interactuable
void Interactuable:: update_interactuable(uint16_t id,float dt){
  if(id>=EntitytoDense.size()){
      return;
  }
  Interactuable_Header header=EntitytoDense[id].header;
  verify_doors_portals(id,dt);

}

//Verify the Data of Door/Portal and Update States if is Neccesary
void Interactuable::verify_doors_portals(uint16_t id,float dt){
  Door_Data* door=get_door(id);
  Portal_Data* portal=get_portal(id);
  if(door!=NULL || portal!=NULL){

     if(door!=NULL){
         float tm=door->time_count;
         float limit=door->time_wait;
         bool reset_timer=update_timers(tm,limit,dt);
         door->time_count=tm;
         if(reset_timer){
              door->state=door->next_state;
              Collider_System* col_sys=EngineContext::get().get_scene().get_collider_sys();
              if(door->state==Interactuable_State_Open){
                  col_sys->set_trigger(id,0,true);
              }
              else if(door->state==Interactuable_State_Closed){
                 col_sys->set_trigger(id,0,false);
              }
         }

     }
     else if(portal!=NULL){
         float tm=portal->time_count;
         float limit=portal->time_wait;
         bool reset_timer=update_timers(tm,limit,dt);
         portal->time_count=tm;
         if(reset_timer){
              portal->state=portal->next_state;
         }
     }
  }
}

//Update the Timer and Return True if it has Reset
bool Interactuable:: update_timers(float& tm,float limit,float dt){
    if(tm<=0){
         return false;
    }
    tm+=dt;
    if(tm>=limit){
         tm=0.0;
         return true;
    }
}

//Init Event
void Interactuable::on_init(uint16_t id){

}

//Trigger Event
void Interactuable::on_trigger(uint16_t id,uint16_t id_other,bool begin_ev){


}

//Collision Event
void Interactuable::on_collision(uint16_t id,uint16_t id_other,float norm_x,float norm_y,bool begin_ev){

}
//Activate Evente
void Interactuable::on_activate(uint16_t id,bool val){

}
//Register a Door
void Interactuable::register_Door(uint16_t id,Key_Data key_requerid,bool initial_open,bool initial_locked,float time_wait){
  Door_Data door;
  door.state=Interactuable_State_Open;
  if(initial_open==false){
    door.state=(initial_locked==true)?Interactuable_State_Locked:Interactuable_State_Closed;
  }
  door.next_state=door.state;
  door.time_count=0.0f;
  door.time_wait=time_wait;
  door.key=key_requerid;
 EntitytoDense[id].index_door=doors.size();
  EntitytoDense[id].header.mask|=(1U<<Interactuable_Type_Door);
  doors.push_back(door);

}
//Register a Portal Door
void Interactuable::register_Portal(uint16_t id,Key_Data key_requerid,bool initial_open,bool initial_locked,float teleport_x,float teleport_y,float wait_time){
   Portal_Data portal;
   portal.state=Interactuable_State_Open;
  if(initial_open==false){
    portal.state=(initial_locked==true)?Interactuable_State_Locked:Interactuable_State_Closed;
  }
  portal.next_state=portal.state;
  portal.key=key_requerid;
  portal.time_wait=wait_time;
  portal.time_count=0.0f;
  portal.x_teleport=teleport_x;
  portal.y_teleport=teleport_y;
  EntitytoDense[id].index_portal=portals.size();
  EntitytoDense[id].header.mask|=(1U<<Interactuable_Type_Portal);
  portals.push_back(portal);

}
//Register a Chest

void Interactuable::register_chest(uint16_t id,std::vector<uint16_t> items_inside,std::vector<int16_t> cant_items,uint16_t money_inside,uint8_t content_type,Key_Data key_requerid,bool use_dinamic_loot){
   Chest_Data val;
   val.empty_chest=false;
   if(use_dinamic_loot){
      std::vector<uint16_t> generated_items;
      for (uint8_t i=0;i<items_inside.size();i++){
         std::vector<uint16_t> add_states;
         float porcent_update=1.5;
         uint8_t level_update=0;
         uint16_t next_id=EngineContext::get().get_catalog_sys().register_dinamic_item(items_inside[i],add_states,porcent_update,level_update);
         if(next_id>=0xFFFF){
            continue;
         }
         generated_items.push_back(next_id);
      }
      val.items_inside=generated_items;
   }
   else{
     val.items_inside=items_inside;
   }

   val.key_requerid=key_requerid;
   val.state=Interactuable_State_Closed;
   val.money_inside=money_inside;
   val.content_type=content_type;
   val.cant_items=cant_items;
   val.initial_cant_items=cant_items;
   val.initial_money_inside=money_inside;
   val.generate_dinamic_loot=use_dinamic_loot;
   EntitytoDense[id].index_chest=chests.size();
   EntitytoDense[id].header.mask=(1U<<Interactuable_Type_Chest);
   chests.push_back(val);

}

//Register a Hint point
void Interactuable::register_hint(uint16_t id,std::string hint_message,bool initial_enabled){
   Hint_data val;
   val.message=hint_message;
   val.enabled=initial_enabled;
   EntitytoDense[id].index_hint=hints.size();
   EntitytoDense[id].header.mask|=(1U<<Interactuable_Type_Hint);
   hints.push_back(val);
}

//Register a Pickup
void Interactuable::register_pick_up(uint16_t id,uint16_t item_pick,uint16_t count_pick,bool is_dinamic){
   PickUp val;
   val.count_item=count_pick;
   val.item_get=item_pick;
   if(is_dinamic){
      EntitytoDense[id].index_dinamic_pickup=dinamicPickups.size();
      EntitytoDense[id].header.mask|=(1U<<Interactuable_Type_PickUp);
      dinamicPickups.push_back(val);
      EngineContext::get().get_scene().set_active_entity(id,false);
   }
   else{
      EntitytoDense[id].index_pickup=pickups.size();
      EntitytoDense[id].header.mask|=(1U<<Interactuable_Type_PickUp);
      pickups.push_back(val);
   }

}

//Register a Mechanism
void Interactuable::register_mechanism(uint16_t id,uint8_t action){
   Mechanism_Data val;
   val.mechanism_action=action;
   EntitytoDense[id].header.mask|=(1U<<Interactuable_Type_Mechanism);
   EntitytoDense[id].index_mechanism=mechanisms.size();
   mechanisms.push_back(val);
}
//Register the Interactuable Header
void Interactuable::register_header(uint16_t id,Interactuable_Header header){
   EntitytoDense[id].header=header;
}

//Get the Contain of Chest and Save it On Inventory
std::unordered_map<uint16_t,uint16_t> Interactuable::get_chestContain(uint16_t id_chest,uint16_t& money){
    std::unordered_map<uint16_t,uint16_t> res;
    Chest_Data* val=get_chest(id_chest);
    if(val==NULL ){
         return res;
    }
    bool return_items=false;
    bool return_money=false;
    bool call_function=false;
    switch(val->content_type){
       case Chest_Content_Type::Event_Chest_Content:{
          break;
       }
       case Chest_Content_Type::Money_Chest_Content:{
          return_money=true;
          break;
       }
       case Chest_Content_Type::Item_Chest_Content:{
          return_items=true;
          break;
       }
       case Chest_Content_Type::Item_Money_Chest_Content:{
          return_items=true;
          return_money=true;
          break;
       }
    }
    if(call_function){
        uint8_t target_func=Function_Trigger_Event;
        Interactuable_Scripts target_script=EntitytoDense[id_chest].header.scripts[target_func];
        if(target_script.func_id>=0xFF || target_script.script_id>=0xFFFF){
            return res;
        }
        Script_Result result;
        result.function_call= EngineContext::get().get_script_sys().get_function_Name(target_script.script_id,target_script.func_id);
        if(result.function_call==""){
              return res ;
        }
        std::vector<Script_Param> args;
        std::vector<Script_Param> returns_vals;
        result.return_expected_count=0;
        result.args=args;
        result.return_values=returns_vals;
        EngineContext::get().get_script_sys().execute_script(result);
        return res;
    }
    if(return_money && val->money_inside>0){
        money=val->money_inside;
    }
    if(return_items==true && val->items_inside.size()>0){
       for(uint16_t i=0;i<val->items_inside.size();i++){
          if(val->cant_items[i]>0){
               res[val->items_inside[i]]=val->cant_items[i];
          }
       }
    }

    return res;
}

//Show A Hint On Label
void Interactuable::show_hint(uint16_t id,uint16_t id_label){
    std::bitset<64> mask_lbl=EngineContext::get().get_scene().get_mask(id_label);
    if(HasComponentBit(mask_lbl,UI_COMP)==false){
         return;
    }
    UI_System* ui_sys=EngineContext::get().get_scene().get_UI_sys();
    Label* lbl=ui_sys->get_label(id_label);
    UI_header* header_ui=ui_sys->get_UIHeader(id_label);
    if(lbl==NULL || header_ui==NULL){
         return;
    }
    Hint_data* val=get_hint(id);
    if(val==NULL ){
         return;
    }
    lbl->state.has_modify=true;
    lbl->state.text_label=val->message;
    header_ui->active_state=UI_ACTIVE_STATE_ACTIVE;
    EngineContext::get().get_drawContext().request_redraw(REDRAW_ENTITIES);


}

//Change Door/Portal State
void Interactuable::Set_OpenState_Interactuable(uint16_t id,bool next_state,float dt){
   if(id>=EntitytoDense.size()){
      return;
   }
   uint8_t val=(next_state==true)?Interactuable_State_Open:Interactuable_State_Closed;
   switch(EntitytoDense[id].header.type){
      case Interactuable_Type_Door:{
          Door_Data* door=get_door(id);
         if(door==NULL){
             return;
          }
          if(door->state==Interactuable_State_Locked){
             return;
          }
         if(val==door->state || door->time_count>0.0f){
            return;
         }
         door->next_state=val;
         door->time_count=dt;
         break;
      }
      case Interactuable_Type_Portal:{
          Portal_Data* portal=get_portal(id);
          if(portal==NULL){
             return;
          }
          if(portal->state==Interactuable_State_Locked){
               return;
          }
          if(val==portal->state || portal->time_count>0.0f){
             return;
          }
          portal->next_state=next_state;
          portal->time_count=dt;
          break;
      }
      case Interactuable_Type_Chest:{
         Chest_Data* chest=get_chest(id);
         if(chest==NULL){
             return;
         }
         if(chest->state==Interactuable_State_Locked || chest->state==Interactuable_State_Open){
               return;
         }
         if(val==chest->state ){
             return;
         }
         chest->state=val;
         break;
      }
      default:break;
   }
}

//Set Lock or UnLock/Close a Interactuable
void Interactuable::Set_LockState_Interactuable(uint16_t id,bool lock_val,float dt,uint8_t target_unlock_st){
   if(id>=EntitytoDense.size()){
       return;
   }
   uint8_t st_unlock=(target_unlock_st>=Interactuable_States::Interactuable_State_Count)?Interactuable_State_Closed:target_unlock_st;
   uint8_t next_st=(lock_val==true)?Interactuable_State_Locked:st_unlock;

   switch(EntitytoDense[id].header.type){
      case Interactuable_Type_Door:{

         Door_Data* door=get_door(id);
         if(door!=NULL){
            uint8_t door_st=door->state;
            if(door->time_count>0.0f || door_st==next_st || door_st==Interactuable_State_Open){
                 return;
            }
            door->next_state=next_st;
            door->time_count=dt;
        }
         break;
      }
      case Interactuable_Type_Portal:{
         Portal_Data* prtl=get_portal(id);
         if(prtl!=NULL){
            uint8_t prtl_st=prtl->state;
            if(prtl->time_count>0.0f || prtl_st==next_st || prtl_st==Interactuable_State_Open){
                 return;
            }
            prtl->next_state=next_st;
            prtl->time_count=dt;
         }
         break;
      }
      case Interactuable_Type_Chest:{
         Chest_Data* chest=get_chest(id);
         if(chest!=NULL){
            uint8_t chest_st=chest->state;
            if(chest->state==Interactuable_State_Open || chest_st==next_st){
                 return;
            }
            chest->state=next_st;
         }
         break;
      }
      default: break;
   }
}

//Try Open a Chest
std::unordered_map<uint16_t,uint16_t> Interactuable::Open_Chest(uint16_t id,uint16_t& money_getted,bool& dinamic_loot){

   std::unordered_map<uint16_t,uint16_t>res;
   Chest_Data* chest=get_chest(id);
   if(chest==NULL){
      return res;
   }
   if(chest->state==Interactuable_State_Locked || chest->state==Interactuable_State_Open){
      return res;
   }
   dinamic_loot=chest->generate_dinamic_loot;

   res=get_chestContain(id,money_getted);
   return res;
}

//Teleport a Characater when Enter on portal
void Interactuable::teleport_character(uint16_t id,uint16_t id_target){
    std::bitset<64> mask_invent=EngineContext::get().get_scene().get_mask(id_target);
    if(HasComponentBit(mask_invent,RIGIDBODY_COMP)==false){
         return;
    }
    Portal_Data* portal=get_portal(id);
    if(portal==NULL){
         return;
    }
    RigidBody_System* rb_sys=EngineContext::get().get_scene().get_rigidbody_sys();
    rb_sys->set_transform(id_target,portal->x_teleport,portal->y_teleport);

}
//Get the Pickup Item
void Interactuable::get_pickupItem(uint16_t id,uint16_t id_inventory){
    std::bitset<64> mask_invent=EngineContext::get().get_scene().get_mask(id_inventory);
    if(HasComponentBit(mask_invent,INVENTORY_COMP)==false){
         return;
    }
    PickUp* val=get_pickup(id);
    if(val==NULL ){
         return;
    }
    bool is_dinamic=false;
    EngineContext::get().get_scene().get_inventory_sys()->add_Item(id_inventory,val->item_get,val->count_item,is_dinamic);
    EngineContext::get().get_scene().set_active_entity(id,false);
}
//Trigger Mechanism Action
void Interactuable::trigger_mechanism(uint16_t id){

  Mechanism_Data* val=get_mechanism(id);
  if(val==NULL){
     return;
  }

}

//Return True if the Character has the Key On Inventory
bool Interactuable::has_key(uint16_t id,uint16_t id_characater){
   Inventory_Data* inventory_target=EngineContext::get().get_scene().get_inventory_sys()->get_Inventory_data(id_characater);

   if(inventory_target==NULL){
      return false;
   }
   uint16_t key_target=0xFFFF;
   switch(EntitytoDense[id].header.type){
      case Interactuable_Type_Door:{
          Door_Data* door=get_door(id);
          if(door!=NULL){
              if(door->key.key_type==Key_Types::Key_None){
                  return true;
              }
              if(door->key.key_type==Key_Types::Key_Item){
                 key_target=door->key.id_item;
              }
          }
          break;
      }
      case Interactuable_Type_Portal:{
          Portal_Data* portl=get_portal(id);
          if(portl!=NULL){
              if(portl->key.key_type==Key_Types::Key_None){
                  return true;
              }
              if(portl->key.key_type==Key_Types::Key_Item){
                 key_target=portl->key.id_item;
              }
          }
          break;
      }
      case Interactuable_Type_Chest:{
         Chest_Data* chst=get_chest(id);
          if(chst!=NULL){
              if(chst->key_requerid.key_type==Key_Types::Key_None){
                  return true;
              }
              if(chst->key_requerid.key_type==Key_Types::Key_Item){
                 key_target=chst->key_requerid.id_item;
              }
          }
          break;
      }
      default:break;
   }
   if(key_target<0xFFFF){
        for(uint16_t i=0;i<inventory_target->items_inside.size();i++){
            uint16_t itm=inventory_target->items_inside[i].item_id;
            if(itm==key_target){
                return true;
            }
        }
   }
   return false;
}

//Return True if the Code is the Requerid for Unock the Interactuable
bool Interactuable:: is_correct_codeKey(uint16_t id,std::string code){
  std::string target_code="";
  switch(EntitytoDense[id].header.type){
      case Interactuable_Type_Door:{
          Door_Data* door=get_door(id);
          if(door!=NULL){
              if(door->key.key_type==Key_Types::Key_None){
                  return true;
              }
              if(door->key.key_type==Key_Types::Key_Code){
                 target_code=door->key.code_str;
              }
          }
          break;
      }
      case Interactuable_Type_Portal:{
          Portal_Data* portl=get_portal(id);
          if(portl!=NULL){
              if(portl->key.key_type==Key_Types::Key_None){
                  return true;
              }
              if(portl->key.key_type==Key_Types::Key_Code){
                 target_code=portl->key.code_str;
              }
          }
          break;
      }
      case Interactuable_Type_Chest:{
         Chest_Data* chst=get_chest(id);
          if(chst!=NULL){
              if(chst->key_requerid.key_type==Key_Types::Key_None){
                  return true;
              }
              if(chst->key_requerid.key_type==Key_Types::Key_Code){
                 target_code=chst->key_requerid.code_str;
              }
          }
          break;
      }
      default:break;
   }
   if(target_code!=""){
      if(target_code==code){
          return true;
      }
   }
   return false;
}

//Retriiev the Indicated Content of Chest
void Interactuable::retrieve_chest_content(uint16_t id_chest,std::unordered_map<uint16_t,uint16_t>items_retriev,uint16_t money_retrieve){
   Chest_Data* chest=get_chest(id_chest);
   if(chest==NULL){
      return ;
   }
   std::unordered_map<uint16_t ,uint16_t>::iterator it;
   for(it=items_retriev.begin();it!=items_retriev.end();it++){
      uint8_t index=0xFF;
      for(uint8_t i=0;i<chest->items_inside.size();i++){
        if(chest->items_inside[i]==it->first && chest->cant_items[i]>0){
            index=i;
            i=chest->items_inside.size();
        }
      }
      if(index>=chest->items_inside.size()){
         continue;
      }
      int16_t actual_cant=chest->cant_items[index];
      actual_cant-=it->second;
      if(actual_cant<0){
          actual_cant=0;
      }
      chest->cant_items[index]=actual_cant;
   }
   chest->money_inside-=money_retrieve;
   if(chest->money_inside<0){
      chest->money_inside=0;
   }


   if(chest->content_type==Item_Chest_Content || chest->content_type==Item_Money_Chest_Content){
       bool empty_items=true;
       for(uint16_t i=0;i<chest->items_inside.size();i++){
           if(chest->items_inside[i]!=0xFFFF && chest->cant_items[i]>0){
               empty_items=false;
               i=chest->items_inside.size();
           }
       }
       if(chest->content_type==Item_Money_Chest_Content){
          if(chest->money_inside<=0 && empty_items==true){
              chest->empty_chest=true;
              chest->state=Interactuable_State_Open;
          }
       }
       else{
          chest->empty_chest=empty_items;
          if(empty_items==true){
             chest->state=Interactuable_State_Open;
          }
       }
       return;

   }

   switch(chest->content_type){
      case Chest_Content_Type::Empty_Chest_Content:chest->empty_chest=true;break;
      case Chest_Content_Type::Event_Chest_Content:chest->empty_chest=true;break;
      case Chest_Content_Type::Money_Chest_Content:{
         if(chest->money_inside<=0){
             chest->empty_chest=true;
         }
         break;
      }
      default:break;
   }
   if(chest->empty_chest==true){
      chest->state=Interactuable_State_Open;
   }

}

//change loot of chest
void Interactuable::set_chest_loot(uint16_t chest_id,std::unordered_map<uint16_t,uint16_t>itms,uint16_t money){
   Chest_Data* chest=get_chest(chest_id);
   if(chest==NULL){
      return;
   }
   std::unordered_map<uint16_t,uint16_t>::iterator it;
   uint16_t count_items=0;

   chest->cant_items.clear();
   chest->initial_cant_items.clear();
   chest->items_inside.clear();
   for(it=itms.begin();it!=itms.end();it++){
     if(it->first>=0xFFFF){
         continue;
     }
     if(it->second<=0){
         continue;
     }
     chest->cant_items.push_back(it->second);
     chest->items_inside.push_back(it->first);
     count_items++;
   }
   chest->initial_cant_items=chest->cant_items;

   uint8_t next_type=Chest_Content_Type::Empty_Chest_Content;
   if(money>0){
      if(count_items>0){
          next_type=Chest_Content_Type::Item_Money_Chest_Content;
      }
      else{
          next_type=Chest_Content_Type::Money_Chest_Content;
      }
   }
   else{
      if(count_items>0){
          next_type=Chest_Content_Type::Item_Chest_Content;
      }
   }
   chest->empty_chest=false;
   chest->money_inside=money;
   chest->initial_money_inside=money;
   chest->content_type=next_type;
   chest->state=Interactuable_State_Closed;
}
//Activate a PickUp at Indicated Point
void Interactuable::activate_PickUp(uint16_t id,float px,float py,uint16_t item_contain,uint16_t sprite_show,uint16_t item_count){
  PickUp* pkup=get_pickup(id,true);
  if(pkup==NULL){
      return;
  }
  pkup->count_item=item_count;
  pkup->item_get=item_contain;
  pkup->enabled=true;
  EngineContext::get().get_scene().set_active_entity(id,true);
  EngineContext::get().get_scene().get_rigidbody_sys()->set_transform(id,px,py);

}

//Get the Door State
uint8_t Interactuable::get_InteractuableState(uint16_t id){
   if(id>=EntitytoDense.size()){
      return 0xFF;
   }
   switch(EntitytoDense[id].header.type){
      case Interactuable_Type_Door:{
         Door_Data* door=get_door(id);
         if(door!=NULL){
              return door->state;
         }
         break;
      }
      case Interactuable_Type_Portal:{
         Portal_Data* prtl=get_portal(id);
         if(prtl!=NULL){
            return prtl->state;
         }
         break;
      }
      case Interactuable_Type_Chest:{
         Chest_Data* chest=get_chest(id);
         if(chest!=NULL){
             return chest->state;
         }
         break;
      }

   }
   return 0xFF;

}


//Get a Door
Door_Data* Interactuable::get_door(uint16_t id){
  if(id>=EntitytoDense.size()){
      return NULL;
  }
  if((EntitytoDense[id].header.mask & (1U<<Interactuable_Type_Door))==0){

      return NULL;
  }
  return &doors[EntitytoDense[id].index_door];
}
//Get a Portal
Portal_Data* Interactuable::get_portal(uint16_t id){
  if(id>=EntitytoDense.size()){
      return NULL;
  }
  if((EntitytoDense[id].header.mask & (1U<<Interactuable_Type_Portal))==0){

      return NULL;
  }
  return &portals[EntitytoDense[id].index_portal];
}
//Get a Mechanism
Mechanism_Data* Interactuable::get_mechanism(uint16_t id){
  if(id>=EntitytoDense.size()){
      return NULL;
  }
  if((EntitytoDense[id].header.mask & (1U<<Interactuable_Type_Mechanism))==0){

      return NULL;
  }
  return &mechanisms[EntitytoDense[id].index_mechanism];
}

//Get a Chest
Chest_Data* Interactuable::get_chest(uint16_t id){
  if(id>=EntitytoDense.size()){
      return NULL;
  }
  if((EntitytoDense[id].header.mask & (1U<<Interactuable_Type_Chest))==0){

      return NULL;
  }
  return &chests[EntitytoDense[id].index_chest];
}
//Get a Pickuo
PickUp* Interactuable::get_pickup(uint16_t id,bool search_dinamic){
  if(id>=EntitytoDense.size()){
      return NULL;
  }
  if((EntitytoDense[id].header.mask & (1U<<Interactuable_Type_PickUp))==0){

      return NULL;
  }
  if(search_dinamic){
    return &dinamicPickups[EntitytoDense[id].index_dinamic_pickup];
  }
  return &pickups[EntitytoDense[id].index_pickup];
}
//Get a Hint
Hint_data* Interactuable::get_hint(uint16_t id){
  if(id>=EntitytoDense.size()){
      return NULL;
  }
  if((EntitytoDense[id].header.mask & (1U<<Interactuable_Type_Hint))==0){

      return NULL;
  }
  return &hints[EntitytoDense[id].index_hint];
}

//Return True if the Item Exist on Any Chest
bool Interactuable:: Item_On_Any_Chest(uint16_t item_id){
   for(uint16_t i=0;i<chests.size();i++){
      if(chests[i].state==Interactuable_State_Open){
          continue;
      }
      for(uint16_t id:chests[i].items_inside){
          if(id==item_id){
             return true;
          }
      }
   }
   return false;
}


//Exposed Functions to Lua

int Interactuable::lua_open_chest(lua_State* L){
   uint16_t id_chest=static_cast<uint16_t>(lua_tointeger(L,1));
   uint16_t money=0;
   bool dinamic_loot=false;
   std::unordered_map<uint16_t ,uint16_t> res=EngineContext::get().get_scene().get_interactuable_sys()->Open_Chest(id_chest,money,dinamic_loot);
   uint8_t count_itms=res.size();
   std::unordered_map<uint16_t,uint16_t>::iterator it;

   lua_createtable(L,0,2);
   lua_pushboolean(L,dinamic_loot);
   lua_setfield(L,-2,"Dinamic_Loot");
   lua_pushinteger(L,static_cast<lua_Integer>(money));
   lua_setfield(L,-2,"money");
   lua_createtable(L,count_itms,0);

   uint16_t index=0;
   for(it=res.begin();it!=res.end();it++){
      lua_createtable(L,0,2);
      uint16_t item_id=it->first;
      uint16_t cant=it->second;
      lua_pushinteger(L,static_cast<lua_Integer>(item_id));
      lua_setfield(L,-2,"item_id");
      lua_pushinteger(L,static_cast<lua_Integer>(cant));
      lua_setfield(L,-2,"item_cant");
      lua_rawseti(L,-2,index+1);
      index++;
   }
   lua_setfield(L,-2,"items");
   return 1;
}
int Interactuable::lua_get_pickupItem(lua_State* L){
   uint16_t id_pickup=static_cast<uint16_t>(lua_tointeger(L,1));
   uint16_t id_character=static_cast<uint16_t>(lua_tointeger(L,2));
   EngineContext::get().get_scene().get_interactuable_sys()->get_pickupItem(id_pickup,id_character);
   return 0;
}
int Interactuable::lua_show_hint(lua_State* L){
   uint16_t id_hint=static_cast<uint16_t>(lua_tointeger(L,1));
   uint16_t id_label=static_cast<uint16_t>(lua_tointeger(L,2));
   EngineContext::get().get_scene().get_interactuable_sys()->show_hint(id_hint,id_label);
   return 0;
}
int Interactuable::lua_show_pickup(lua_State* L){
   uint16_t id_pickup=static_cast<uint16_t>(lua_tointeger(L,1));
   float px=(float)lua_tonumber(L,2);
   float py=(float)lua_tonumber(L,3);

   uint16_t item=static_cast<uint16_t>(lua_tointeger(L,4));
   uint16_t sprite_show=static_cast<uint16_t>(lua_tointeger(L,5));
   uint16_t item_count=static_cast<uint16_t>(lua_tointeger(L,6));

   EngineContext::get().get_scene().get_interactuable_sys()->activate_PickUp(id_pickup,px,py,item,sprite_show,item_count);
   return 0;
}
int Interactuable::lua_trigger_mechanism(lua_State* L){
   uint16_t id_mechanism=static_cast<uint16_t>(lua_tointeger(L,1));
   EngineContext::get().get_scene().get_interactuable_sys()->trigger_mechanism(id_mechanism);
   return 0;
}
int Interactuable::lua_use_portal(lua_State* L){
   uint16_t id_portal=static_cast<uint16_t>(lua_tointeger(L,1));
   uint16_t id_character=static_cast<uint16_t>(lua_tointeger(L,2));
   EngineContext::get().get_scene().get_interactuable_sys()->teleport_character(id_portal,id_character);
   return 0;
}

int Interactuable::lua_has_Interactuable_key(lua_State* L){
   uint16_t id_interactuable=static_cast<uint16_t>(lua_tointeger(L,1));
   uint16_t id_character=static_cast<uint16_t>(lua_tointeger(L,2));
   bool res=EngineContext::get().get_scene().get_interactuable_sys()->has_key(id_interactuable,id_character);
   lua_pushboolean(L,res);
   return 1;
}

int Interactuable::lua_is_Correct_Interactuable_code(lua_State* L){
   uint16_t id_interactuable=static_cast<uint16_t>(lua_tointeger(L,1));
   std::string code_send=string(lua_tostring(L,2));
   bool res=EngineContext::get().get_scene().get_interactuable_sys()->is_correct_codeKey(id_interactuable,code_send);
   lua_pushboolean(L,res);
   return 1;
}

int Interactuable::lua_Set_openState_Interactuable(lua_State* L){
   uint16_t id_interactuable=static_cast<uint16_t>(lua_tointeger(L,1));
   bool next_st=(bool)lua_toboolean(L,2);
   float dt=(float)lua_tonumber(L,3);
   EngineContext::get().get_scene().get_interactuable_sys()->Set_OpenState_Interactuable(id_interactuable,next_st,dt);
   return 0;
}

int Interactuable::lua_get_InteractuableState(lua_State* L){
   uint16_t id_interactuable=static_cast<uint16_t>(lua_tointeger(L,1));
   uint8_t val=static_cast<uint8_t>(EngineContext::get().get_scene().get_interactuable_sys()->get_InteractuableState(id_interactuable));
   lua_pushinteger(L,static_cast<lua_Integer>(val));
   return 1;
}


int Interactuable::lua_set_lockState_Interactuable(lua_State*L){
   uint16_t id_interactuable=static_cast<uint16_t>(lua_tointeger(L,1));
   bool lockval=(bool) lua_toboolean(L,2);
   float dt=(float)lua_tonumber(L,3);
   uint8_t unlock_st=static_cast<uint16_t>(lua_tointeger(L,4));
   EngineContext::get().get_scene().get_interactuable_sys()->Set_LockState_Interactuable(id_interactuable,lockval,dt,unlock_st);
   return 0;
}

int Interactuable::lua_retrieve_chest_content(lua_State* L){
   uint16_t id_interactuable=static_cast<uint16_t>(lua_tointeger(L,1));
   luaL_checktype(L,2,LUA_TTABLE);
   uint16_t money=0;
   lua_getfield(L,2,"money");
   if(!lua_isnil(L,-1)){
      money=static_cast<uint16_t>(luaL_checkinteger(L,-1));
   }
   lua_pop(L,1);
   std::unordered_map<uint16_t,uint16_t> itms;
   lua_getfield(L,2,"items");
   if(lua_istable(L,-1)){
     int itemsTableIdx=lua_gettop(L);
     lua_Integer count_itms=luaL_len(L,itemsTableIdx);
     for(lua_Integer i=1;i<=count_itms;i++){
        lua_rawgeti(L,itemsTableIdx,i);
        if(lua_istable(L,-1)){
            int entryidx=lua_gettop(L);
            lua_getfield(L,entryidx,"item_id");
            uint16_t id_itm=static_cast<uint16_t>(luaL_checkinteger(L,-1));
            lua_pop(L,1);
            lua_getfield(L,entryidx,"item_cant");
            uint16_t cant_itm=static_cast<uint16_t>(luaL_checkinteger(L,-1));
            lua_pop(L,1);
            if(cant_itm>0){
                 itms[id_itm]=cant_itm;
            }

        }
        lua_pop(L,1);
     }
   }
   lua_pop(L,1);
   EngineContext::get().get_scene().get_interactuable_sys()->retrieve_chest_content(id_interactuable,itms,money);
   return 0;
}

int Interactuable::lua_set_chest_loot(lua_State* L){
   uint16_t id_interactuable=static_cast<uint16_t>(lua_tointeger(L,1));
   luaL_checktype(L,2,LUA_TTABLE);
   uint16_t money=0;
   lua_getfield(L,2,"money");
   if(!lua_isnil(L,-1)){
      money=static_cast<uint16_t>(luaL_checkinteger(L,-1));
   }
   lua_pop(L,1);
   std::unordered_map<uint16_t,uint16_t> itms;
   lua_getfield(L,2,"items");
   if(lua_istable(L,-1)){
     int itemsTableIdx=lua_gettop(L);
     lua_Integer count_itms=luaL_len(L,itemsTableIdx);
     for(lua_Integer i=1;i<=count_itms;i++){
        lua_rawgeti(L,itemsTableIdx,i);
        if(lua_istable(L,-1)){
            int entryidx=lua_gettop(L);
            lua_getfield(L,entryidx,"item_id");
            uint16_t id_itm=static_cast<uint16_t>(luaL_checkinteger(L,-1));
            lua_pop(L,1);
            lua_getfield(L,entryidx,"item_cant");
            uint16_t cant_itm=static_cast<uint16_t>(luaL_checkinteger(L,-1));
            lua_pop(L,1);
            if(cant_itm>0){
                 itms[id_itm]=cant_itm;
            }

        }
        lua_pop(L,1);
     }
   }
   lua_pop(L,1);
   EngineContext::get().get_scene().get_interactuable_sys()->set_chest_loot(id_interactuable,itms,money);
   return 0;
}
