#ifndef COMBAT_SYSTEM_H
#define COMBAT_SYSTEM_H
#include<vector>
#include<stdint.h>
class lua_State;

struct Combat_Stat{
   uint16_t base_value;
   uint16_t actual_value;
   uint8_t type;
};

struct Combat_Effect{
   uint16_t effect_id;
   float count_effect;
   float max_time_effect;
};

struct Combat_Data{
   std::vector<Combat_Stat> stats;
   std::vector<Combat_Effect> effect_apply;
   int16_t life;
   uint16_t max_life;
   int16_t energy;
   uint16_t max_energy;
   uint16_t combat_states;
   bool is_dead;

};

struct Combat_System
{
    public:
       void Reserve_Memory(uint16_t combat_count,uint16_t entities_count);
       void Free_System();
       void Register_Entity(uint16_t id,uint16_t initial_life,uint16_t initial_magic,float Life_Regeneration,float Energy_Regeneration,std::vector<uint16_t>initial_stats);
       void Update_Stat(uint16_t entity,uint8_t target_stat,int16_t value);
       void update_entity(uint16_t id,float dt);
       bool entity_dead(uint16_t id);

       Combat_Data* get_combat_data(uint16_t id);
       void Apply_Skill(uint16_t entity,uint16_t skill_id);
       void Apply_Recover(uint16_t entity,uint16_t heal_amount,uint16_t magic_amount);
       void Apply_Damage(uint16_t entity,uint16_t amount);
       void Apply_Effects(uint16_t entity,float time_effect,uint32_t mask_effects);
       static int lua_apply_damage(lua_State* L);
       static int lua_apply_skill(lua_State* L);
       static int lua_apply_effects(lua_State* L);
       static int lua_apply_recover(lua_State* L);
       static int lua_get_life_data(lua_State* L);
       static int lua_get_energy_data(lua_State* L);
       static int lua_get_effects_on_entity(lua_State* L);
       static int lua_entity_dead(lua_State* L);

    private:
        std::vector<Combat_Data> list_combat_data;
        std::vector<uint16_t> EntitytoDense;
};

#endif // COMBAT_SYSTEM_H
