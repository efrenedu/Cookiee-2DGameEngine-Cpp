#include "UI_event.h"
#include<lua.hpp>
#include<iostream>
#include<fstream>
#include<Scene.h>
#include<EngineContext.h>
#include<hash_support.h>
#include<json.hpp>

//Pack the data of Payload
uint64_t pack_Payload(uint16_t id_target,bool state,float val){
  uint64_t packed=0;
  uint32_t floatbits=0;
  memcpy(&floatbits,&val,sizeof(float));
  packed|=static_cast<uint64_t>(id_target)& 0xFFFF;
  packed|=(static_cast<uint64_t>(state?1:0)& 0x1)<<16;
  packed|=(static_cast<uint64_t>(floatbits & 0xFFFFFFFF))<<17;
  return packed;
}

//unpack the data of Payload
void unpack_payload(uint64_t packed,uint16_t& out_id,bool& out_state,float&out_val){
   out_id=static_cast<uint16_t>(packed & 0xFFFF);
   out_state=(packed &(static_cast<uint64_t>(1)<<16))!=0;
   uint32_t float_bits=static_cast<uint32_t>((packed>>17)& 0xFFFFFFFF);
   memcpy(&out_val,&float_bits,sizeof(float));
}

void UI_event_System::init(std::string src_UIscripts){
    //store default events of Event Manager
    src_UIscripts="assets\\"+src_UIscripts;
    read_Lua_Events(src_UIscripts);
    cpp_events["Change_Music_Volume"]=[this](const EventPayload& payload){
       this->change_Music_Volume(payload);
    };
    cpp_events["Change_Sfx_Volume"]=[this](const EventPayload& payload){
       this->change_volume(payload);
    };
    cpp_events["Exit_Game"]=[this](const EventPayload& payload){
       this->exit_game(payload);
    };
    cpp_events["Save_Game"]=[this](const EventPayload& payload){
       this->save_Game(payload);
    };
     cpp_events["Load_Game"]=[this](const EventPayload& payload){
       this->load_Game(payload);
    };
    cpp_events["Load_Scene"]=[this](const EventPayload& payload){
       this->change_scene(payload);
    };
    cpp_events["Activate_UI"]=[this](const EventPayload& payload){
       this->activate_UI_Entity(payload);
    };
    cpp_events["Desactivate_UI"]=[this](const EventPayload& payload){
       this->desactivate_UI_Entity(payload);
    };
    cpp_events["Disabled_UI"]=[this](const EventPayload& payload){
       this->disabled_UI_Entity(payload);
    };
    cpp_events["Set_Pause"]=[this](const EventPayload& payload){
       this->set_pause(payload);
    };
}

//Read Lua Global Events of UI Events
void UI_event_System::read_Lua_Events(std::string src){
  std::ifstream file(src);
  if(!file.is_open()){
    return ;
  }
  nlohmann::json json_dat;
  file>>json_dat;
  if(!json_dat.contains("Scripts_List")){
    return;
  }
  const auto scripts_list=json_dat["Scripts_List"];
  for (const auto& element:scripts_list){
     if(!element.contains("Functions")){
         continue;
     }
     auto functions=element["Functions"];
     std::string src_script="assets\\lua_scripts\\"+element.value("Src","");
     std::string alias_script=element.value("Alias","");
     std::vector<std::string> functions_inside;
     for(std::string name_func:functions){
        functions_inside.push_back(name_func);
     }
     if(EngineContext::get().get_script_sys().register_script(src_script,alias_script,functions_inside,true,false)==false){
         continue;
     }
     for(std::string name_func:functions_inside){
        bind_lua_event(name_func);
     }

  }

}
//Bind Lua Events to Event System
void UI_event_System::set_luaEvents(std::unordered_map<uint32_t ,std::string> list_lua_functions){
       lua_events=list_lua_functions;
}

//Bind a Lua Function to Event System
void UI_event_System::bind_lua_event(std::string name_func){
     uint32_t hash_val=hashString(name_func.c_str());
    lua_events[hash_val]=name_func;
}

//Get the List of Avaialable Lua Functions of UI Event System
std::unordered_map<uint32_t,std::string> UI_event_System::get_lua_events(){
   return lua_events;
}

//Trigger a Event
void UI_event_System::trigger_event(std::string ev_name,const EventPayload& payload){
   if(cpp_events.find(ev_name)!=cpp_events.end()){
      cpp_events[ev_name](payload);
      return;
   }

   Script_System script_sys=EngineContext::get().get_script_sys();
   lua_State* lua_st=script_sys.get_lua_state();
   uint32_t hash_target=hashString(ev_name.c_str());


   if(lua_events.find(hash_target)!=lua_events.end() && lua_st!=NULL){
      std::vector<Script_Param> args;
      std::vector<Script_Param> return_values;
      uint8_t args_count=3;
      for(uint8_t i=0;i<args_count;i++){
          Script_Param param;
          switch(i){
             case 0: param.param_type=Script_Param_Type_Uint;param.uint_val=payload.entity_source;break;
             case 1:param.param_type=Script_Param_Type_Float;param.uint_val=payload.value_data;break;
             case 2:param.param_type=Script_Param_Type_Bool;param.boolean_val=payload.state_data;break;
             default:break;
          }
          args.push_back(param);
      }
      Script_Result result;
      result.function_call=ev_name;
      result.return_expected_count=0;
      result.return_values=return_values;
      result.args=args;
      EngineContext::get().get_script_sys().execute_script(result);
   }
}

//Pre Defined Events

//Audio Events
void UI_event_System::change_Music_Volume(const EventPayload& payload){
    if(payload.sender_type!=UI_EVENT_SENDER_SLIDER){
       return;
    }
    EngineContext::get().get_audio_sys().set_music_volume(payload.value_data);
}
void UI_event_System::change_volume(const EventPayload& payload){
 if(payload.sender_type!=UI_EVENT_SENDER_SLIDER){
     return;
 }
  EngineContext::get().get_audio_sys().set_sfx_volume(payload.value_data);
}

//Game State Events
void UI_event_System::exit_game(const EventPayload& payload){
    EngineContext::get().exit_game();
}
void UI_event_System::set_pause(const EventPayload& payload){
   uint8_t int_val=static_cast<uint8_t>(payload.value_data);
   bool val=(int_val==1)?true:false;
   EngineContext::get().set_pause(val);

}
//Scene Events
void UI_event_System::change_scene(const EventPayload& payload){
   int8_t index=static_cast<int8_t>(payload.value_data);
   EngineContext::get().get_scene_manager().set_scene(index);
}
void UI_event_System::save_Game(const EventPayload& payload){
   uint8_t slot=static_cast<uint8_t>(payload.value_data);
   std::string target_src="saves/save_"+to_string(slot)+".save";

}
void UI_event_System::load_Game(const EventPayload& payload){
   uint8_t slot=static_cast<uint8_t>(payload.value_data);
   std::string target_src="saves/save_"+to_string(slot)+".save";

}

//Entities Events
void UI_event_System::activate_UI_Entity(const EventPayload& payload){
   uint16_t index=static_cast<uint16_t>(payload.value_data);
   uint8_t new_state=UI_ACTIVE_STATE_ACTIVE;
   set_UI_State(index,new_state);
}
void UI_event_System::desactivate_UI_Entity(const EventPayload& payload){
   uint16_t index=static_cast<uint16_t>(payload.value_data);
   uint8_t new_state=UI_ACTIVE_STATE_INACTIVE;
   set_UI_State(index,new_state);
}
void UI_event_System::disabled_UI_Entity(const EventPayload& payload){
   uint16_t index=static_cast<uint16_t>(payload.value_data);
   uint8_t new_state=UI_ACTIVE_STATE_DISABLED;
   set_UI_State(index,new_state);
}
void UI_event_System:: set_UI_State(uint16_t index,uint8_t next_state){
   if(EngineContext::get().get_scene().get_count_entities()){
       return;
   }
   UI_System* ui_sys=EngineContext::get().get_scene().get_UI_sys();
   UI_header* header_comp=ui_sys->get_UIHeader(index);
   if(header_comp==NULL){
      return;
   }
   header_comp->active_state=next_state;
   EngineContext::get().get_drawContext().request_redraw(REDRAW_ENTITIES);
}

//Exposed Function for Call Events from Lua
int UI_event_System::lua_trigger_event(lua_State* L){
   std::string ev_name=string(lua_tostring(L,1));
   uint16_t sender_id=static_cast<uint16_t>(lua_tointeger(L,2));
   float arg_ev=(float)lua_tonumber(L,3);
   EventPayload payload;
   payload.entity_source=sender_id;
   payload.value_data=arg_ev;
   payload.sender_type=UI_EVENT_SENDER_EXTERNAL;
   EngineContext::get().get_uiEvent().trigger_event(ev_name,payload);
   return 0;
}
