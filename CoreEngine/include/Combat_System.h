#ifndef COMBAT_SYSTEM_H
#define COMBAT_SYSTEM_H
#include<vector>
#include<stdint.h>

struct Combat_Stat{
   float value;
   uint8_t type;
};

struct Combat_Data{
   std::vector<Combat_Stat> stats;
   float life;
   float max_life;
   float energy;
   float max_energy;
   uint8_t combat_state;

};

struct Combat_System
{
    public:
       void Reserve_Memory(uint16_t combat_count,uint16_t entities_count);
       void Free_System();
       void Register_Entity(uint16_t id);
       Combat_Data* get_combat_data(uint16_t id);
       void Apply_Skill(uint16_t entity,uint16_t skill_id);
       void Apply_Item(uint16_t entity,uint16_t item);
       void Apply_Damage(uint16_t entity,float amount);
       void Recover_Damage(uint16_t entity,float amount);
       void Apply_Effects(uint16_t entity,float time_effect,uint16_t id_effect);

    private:
        std::vector<Combat_Data> list_combat_data;
        std::vector<uint16_t> EntitytoDense;
};

#endif // COMBAT_SYSTEM_H
