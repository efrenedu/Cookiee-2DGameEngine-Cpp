#ifndef ENEMY_H
#define ENEMY_H
#include<stdint.h>
#include<vector>
#include<bitset>
class Scene;

struct Enemy_Scripts{
   uint16_t script_id;
   uint8_t func_id;
};
struct Enemy_Data{
   std::vector<Enemy_Scripts> scripts;
   float max_health;
   float actual_health;
   uint8_t enemy_type;
   bool dead;
};

struct Enemy_System
{
    public:
       void Reserve_Memory(uint16_t count_enemies,uint16_t count_entities);
       void Free_Memory();
       void update_enemy(std::bitset<64> mask,uint16_t index,Scene* target_scene,float dt);
       void register_Enemy(uint16_t id,std::vector<Enemy_Scripts> scripts);
       Enemy_Data* get_enemy(uint16_t id);
    private:
        std::vector<uint16_t> EntityToDense;
        std::vector<Enemy_Data> enemies_list;
};

#endif // ENEMY_H
