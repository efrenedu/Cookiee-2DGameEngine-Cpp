#ifndef INTERACTUABLE_H
#define INTERACTUABLE_H
#include<vector>
#include<stdint.h>
#include<bitset>
class Scene;

struct Interactuable_Scripts{
   uint16_t script_id;
   uint8_t func_id;
};

struct Interactuable_Data{
   std::vector<Interactuable_Scripts> scripts;
   uint8_t type;

};

struct Interactuable{
    public:
        void reserve_memory(uint16_t count_interactuables,uint16_t count_entities);
        void free_system();
        void update_interactuable(std::bitset<64> mask,uint16_t index,Scene* target_scene,float dt);
        void register_interactuable(uint16_t id,std::vector<Interactuable_Scripts> scripts);
        Interactuable_Data* get_interactuable(uint16_t id);
    private:
        std::vector<Interactuable_Data>list_interactuables;
        std::vector<uint16_t> EntitytoDense;
};



#endif // INTERACTUABLE_H
