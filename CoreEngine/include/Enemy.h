#ifndef ENEMY_H
#define ENEMY_H
#include<stdint.h>
#include<vector>



struct Enemy_Scripts{
   uint16_t script_id;
   uint8_t func_id;
};
struct Enemy_Data{
   std::vector<Enemy_Scripts> scripts;
   float speed_x;
   float speed_y;
   uint8_t enemy_type;
   bool dead;
};

struct Enemy_System
{
    public:
       void Reserve_Memory(uint16_t count_enemies,uint16_t count_entities);
       void Free_Memory();
       void update_enemy(uint16_t id,float dt);
       void on_init(uint16_t id);
       void on_trigger(uint16_t id,uint16_t id_other,bool begin_ev);
       void on_collision(uint16_t id,uint16_t id_other,float norm_x,float norm_y,bool bengin_ev);
       void on_activate(uint16_t id,bool val);

       void register_Enemy(uint16_t id,uint8_t type_enemy,float speed_x,float speed_y,std::vector<Enemy_Scripts> scripts);
       Enemy_Data* get_enemy(uint16_t id);
    private:
        std::vector<uint16_t> EntityToDense;
        std::vector<Enemy_Data> enemies_list;
};

#endif // ENEMY_H
