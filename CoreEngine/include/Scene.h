#ifndef SCENE_H
#define SCENE_H
#include<Scene_Loader.h>
#include<Audio_System.h>
#include<Input.h>
#include<unordered_map>
#include<map>
#include<vector>
#include <Screen.h>
#include<Quatree.h>

//Indicate the way to Load the New Scene File
enum LOADSCENE_MODES:uint8_t{
   LOAD_APPEND=0,
   LOAD_REPLACE=1

};

struct Entity_Header{
   uint32_t hash_name;
   uint32_t hash_tag;
   bool active_state;

};

//The Active Scene
struct Scene{
   public:
       bool Init();
       void free_memory();
       void reserve_memory(int16_t num_elements,map<uint8_t,uint16_t> components_count);
       void update_scene(float dt);
       bool load_sceneSource(int8_t index);
       void register_entity(int16_t entity_Id,std::bitset<64> mask,const Entity_Props& props);
       void transform_change(uint16_t id);
       void Execute_Collision_Ev(uint16_t entityA,uint16_t entityB,float normal_x,float normal_y,bool begin_ev);
       void Execute_Trigger_Ev(uint16_t entityA,uint16_t entityB,bool beginEv);
       void set_camera(Camera2D cam);
       System_TileMap* get_system_tilemap();
       Camera2D* get_camera();
       uint16_t get_count_entities();
       template<typename T> T* get_component_byName(const char* name,uint16_t id);
       Transform_System* get_transform_sys();
       Render_System* get_render_sys();
       Collider_System* get_collider_sys();
       RigidBody_System* get_rigidbody_sys();
       Joint_System* get_joint_sys();
       UI_System* get_UI_sys();
       Player_System* get_player_sys();
       Inventory* get_inventory_sys();
       Animator_System* get_animator_sys();
       SpriteComposer_System* get_SpriteComposer_sys();
       Interactuable* get_interactuable_sys();
       Enemy_System* get_enemy_sys();
       Combat_System* get_combat_sys();
       std::bitset<64> get_mask(uint16_t id);
       void remove_Jointcomponent(uint16_t id,uint8_t joint_type,bool require_destroy=false);
       Entity_TreeData* get_entity_treeData(uint16_t id);
       Entity_Header* get_entity_header(uint16_t id);
       void set_active_entity(uint16_t id,bool val);
       bool get_activeState_entity(uint16_t id);
       uint16_t get_entityId_by_hash(uint32_t hash_val);
       bool entity_has_HashName(uint16_t id,uint32_t hashname);
       bool entity_has_HashTag(uint16_t id,uint32_t hashtag);


       //Exposed Functions to lua
       static int lua_get_Id_ByHash(lua_State* L);
       static int lua_Entity_has_hashName(lua_State* L);
       static int lua_Entity_has_hashTag(lua_State* L);
       static int lua_setActive_Entity(lua_State* L);
       static int lua_GetActive_State_Entity(lua_State* L);
       static int lua_get_Id_ByString(lua_State* L);
    private:
        void process_target_component(components_types comp_type,const Entity_Props& props,uint16_t id_entity);
        void process_basic_component(components_types comp_type,const Entity_Props& props,uint16_t id_entity);
        void process_ui_component(components_types comp_type,const Entity_Props& props,uint16_t id_entity);
        void process_script_component(components_types comp_type,const Entity_Props& props,uint16_t id_entity);
        Render_System render_sys;
        Transform_System transf_sys;
        Collider_System collider_sys;
        RigidBody_System rigidbd_sys;
        Animator_System anim_sys;
        SpriteComposer_System spriteComposerSys;
        Joint_System join_sys;
        UI_System UI_sys;
        Player_System player_sys;
        Inventory inventory_sys;
        Enemy_System enemy_sys;
        Interactuable interactuable_sys;
        System_TileMap sys_tilemap;
        Combat_System combat_sys;
        Camera2D main_camera;
        Quatree_System quatree_sys;
        std::vector<Entity_Header> headers_entities;
        std::vector<std::bitset<64>> components_masks;
        std::vector<Entity_TreeData> entities_quatree_dat;
        std::vector<uint16_t> ui_entities;
        int16_t last_entity;
        float threshold_updateQuatree_Entity;
        bool entities_changes_transform;

};



#endif // SCENE_H
