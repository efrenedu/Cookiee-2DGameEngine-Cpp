#ifndef PLAYER_H
#define PLAYER_H
#include<cstdint>
#include<vector>
#include<bitset>

class Scene;
class Input_System;
class Physic_Engine_System;
class Render_DrawSystem;

//Script data of Player
struct Player_Scripts{
   uint16_t script_id;
   uint8_t func_id;
};

//Store the Player data
struct player_data{
    std::vector<Player_Scripts> scripts;
    uint16_t id_player;
    uint16_t lider_id;
    float speed_x;
    float speed_y;
    uint8_t continues;
    bool controller_byUser;

};

//Player System forManage the Player component

struct Player_System{
   public:
       void reserve_memory(uint16_t count_players, uint16_t count_entities,uint16_t fillvalue);
       void register_player(uint16_t id,std::vector<Player_Scripts> scripts_ply,float spdX,float spdY,bool user_controller,uint8_t count_continues);
       void free_system();
       void update_player(uint16_t id,float dt);
       player_data* get_player(uint16_t id);
       void On_Init(uint16_t id);
       void On_Activate(uint16_t id,bool val);
       void On_Collision(uint16_t id,uint16_t id_other,float norm_x,float norm_y,bool begin_ev);
       void On_Trigger(uint16_t id,uint16_t id_other,bool begin_ev);
   private:
       std::vector<player_data> players;
       std::vector<uint16_t>EntitytoDense;

};
#endif // PLAYER_H
