#ifndef INTERACTUABLE_H
#define INTERACTUABLE_H
#include<vector>
#include<stdint.h>
#include<string>
#include<unordered_map>
class lua_State;

//Interactuable Types
enum Interactuable_Types:uint8_t{
   Interactuable_Type_Door=0,
   Interactuable_Type_Projectile=1,
   Interactuable_Type_Trap=2,
   Interactuable_Type_Chest=3,
   Interactuable_Type_Npc=4,
   Interactuable_Type_Hint=5,
   Interactuable_Type_Mechanism=6,
   Interactuable_Type_PickUp=7,
   Interactuable_Type_Portal=8,
};

//Mechanism Actions
enum Mechanism_Action_Type:uint8_t{
   Mechanism_Unlock_Door=0,
   Mechanism_Trigger_Event=1,
   Mechanism_Activate_Entity=2,
   Mechanism_Drop_Item=3,
   Mechanism_Unlock_Portal=4,
   Mechanism_Move_Entity=5,
   Mechanism_Activate_Trap=6,
};

//Interactuable States
enum Interactuable_States:uint8_t{
   Interactuable_State_Open=0,
   Interactuable_State_Closed=1,
   Interactuable_State_Locked=2,
   Interactuable_State_Count

};

//KeyTypes
enum Key_Types:uint8_t{
   Key_Item=0,
   Key_Code=1,
   Key_None=2,
};

enum Chest_Content_Type:uint8_t{
   Item_Chest_Content=0,
   Money_Chest_Content=1,
   Item_Money_Chest_Content=2,
   Event_Chest_Content=3,
   Empty_Chest_Content=4,
};

//Script to Execute for Interactuable
struct Interactuable_Scripts{
   uint16_t script_id;
   uint8_t func_id;
};

//Interacutable Header Data
struct Interactuable_Header{
   std::vector<Interactuable_Scripts> scripts;
   uint8_t type;
   uint16_t mask;
};

//Interactuble Data Structs
struct Key_Data{
   union{
       const char* code_str;
       uint16_t id_item;
   };
   uint8_t key_type;
};

struct Door_Data{
   Key_Data key;
   float time_wait;
   float time_count;
   uint8_t state;
   uint8_t next_state;
};
struct Portal_Data{
   Key_Data key;
   float x_teleport;
   float y_teleport;
   float time_wait;
   float time_count;
   uint8_t state;
   uint8_t next_state;
};

struct Chest_Data{
   std::vector<uint16_t> items_inside;
   std::vector<int16_t> cant_items;
   std::vector<int16_t> initial_cant_items;
   Key_Data key_requerid;
   uint16_t money_inside;
   uint16_t initial_money_inside;
   uint8_t content_type;
   uint8_t state;
   bool generate_dinamic_loot;
   bool empty_chest;
};

struct Hint_data{
   std::string message;
   bool enabled;
};

struct Mechanism_Data{
   std::string call_function;
   uint8_t mechanism_action;
   uint16_t entity_target;
};

struct PickUp{
   uint16_t item_get;
   uint16_t grab_target;
   uint16_t count_item;
   uint8_t state;
   bool can_grab;
   bool enabled;
};

struct Trap{
   float damage;
   uint8_t initial_PhysicMask;
   uint8_t actualPhysicMask;
   bool is_active;
};

struct Projectile_Data{
   uint16_t follow_target;
   uint16_t apply_effect;
   uint16_t damage_mask;
   float damage_base;
   float damage_effect;
   float life_time;
   float timer;
   float force_x;
   float force_y;
   float dir_x;
   float dir_y;
};

struct Npc{
   std::vector<uint16_t> quests_ids;
   std::vector<uint16_t> items_sell;
   uint16_t target_follow;
   bool has_quest;
   bool is_commerciant;
   uint8_t state;

};

//Support Struct for Get Component
struct Interactuable_Data{
   Interactuable_Header header;
   uint16_t index_door;
   uint16_t index_portal;
   uint16_t index_hint;
   uint16_t index_projectile;
   uint16_t index_trap;
   uint16_t index_chest;
   uint16_t index_npc;
   uint16_t index_pickup;
   uint16_t index_dinamic_pickup;
   uint16_t index_mechanism;
};

struct Interactuable{
    public:
        void reserve_memory(uint16_t count_entities);
        void free_system();
        void update_interactuable(uint16_t id,float dt);
        void on_init(uint16_t id);
        void on_trigger(uint16_t id,uint16_t id_other,bool begin_ev);
        void on_collision(uint16_t id,uint16_t id_other,float norm_x,float norm_y,bool bengin_ev);
        void on_activate(uint16_t id,bool val);

        void register_Door(uint16_t id,Key_Data key_requerid,bool initial_open,bool initial_locked,float time_wait);
        void register_Portal(uint16_t id,Key_Data key_requerid,bool initial_open,bool initial_locked,float teleport_x,float teleport_y,float wait_time);
        void register_chest(uint16_t id,std::vector<uint16_t> items_inside,std::vector<int16_t> cant_items,uint16_t money_inside,uint8_t content_type,Key_Data key_requerid,bool use_dinamic);
        void register_hint(uint16_t id,std::string hint_message,bool initial_enabled);
        void register_pick_up(uint16_t id,uint16_t item_pick,uint16_t count_pick,bool is_dinamic);
        void register_mechanism(uint16_t id,uint8_t action);
        void register_header(uint16_t id,Interactuable_Header header);

        std::unordered_map<uint16_t,uint16_t> get_chestContain(uint16_t id_chest,uint16_t& money);
        void show_hint(uint16_t id,uint16_t id_label);

        void teleport_character(uint16_t id,uint16_t id_target);
        void get_pickupItem(uint16_t id,uint16_t id_inventory);
        void trigger_mechanism(uint16_t id);
        void activate_PickUp(uint16_t id,float px,float py,uint16_t item_contain,uint16_t sprite_show,uint16_t count_item);
        void Set_OpenState_Interactuable(uint16_t id,bool open_val,float dt);
        std::unordered_map<uint16_t,uint16_t> Open_Chest(uint16_t id,uint16_t& money_getted,bool& dinamic_loot);
        void retrieve_chest_content(uint16_t id_chest,std::unordered_map<uint16_t,uint16_t> items_retriev,uint16_t money_retrieve);

        void Set_LockState_Interactuable(uint16_t id,bool lock_val,float dt,uint8_t target_unlock_st);
        bool has_key(uint16_t id,uint16_t id_characater);
        bool is_correct_codeKey(uint16_t id,std::string code);
        uint8_t get_InteractuableState(uint16_t id);
        void set_chest_loot(uint16_t chest_id,std::unordered_map<uint16_t,uint16_t> loot_itms,uint16_t loot_money);
        bool Item_On_Any_Chest(uint16_t item_id);

        Door_Data* get_door(uint16_t id);
        Portal_Data* get_portal(uint16_t id);
        Mechanism_Data* get_mechanism(uint16_t id);
        Chest_Data* get_chest(uint16_t id);
        PickUp* get_pickup(uint16_t id,bool search_dinamic=false);
        Hint_data* get_hint(uint16_t id);

        //Exposed Functions to Lua
        static int lua_open_chest(lua_State* L);
        static int lua_use_portal(lua_State* L);
        static int lua_get_pickupItem(lua_State* L);
        static int lua_show_pickup(lua_State* L);
        static int lua_show_hint(lua_State* L);
        static int lua_Set_openState_Interactuable(lua_State* L);
        static int lua_trigger_mechanism(lua_State* L);
        static int lua_has_Interactuable_key(lua_State* L);
        static int lua_is_Correct_Interactuable_code(lua_State* L);
        static int lua_set_lockState_Interactuable(lua_State* L);
        static int lua_get_InteractuableState(lua_State* L);
        static int lua_retrieve_chest_content(lua_State* L);
        static int lua_set_chest_loot(lua_State* L);

    private:
        bool update_timers(float& tm,float limit,float dt);
        void verify_doors_portals(uint16_t id,float dt);
        std::vector<Door_Data> doors;
        std::vector<Projectile_Data> projectiles;
        std::vector<Portal_Data> portals;
        std::vector<Npc> npcs;
        std::vector<Trap> traps;
        std::vector<Chest_Data> chests;
        std::vector<PickUp> pickups;
        std::vector<PickUp> dinamicPickups;
        std::vector<Mechanism_Data> mechanisms;
        std::vector<Hint_data> hints;
        std::vector<Interactuable_Data> EntitytoDense;
};



#endif // INTERACTUABLE_H
