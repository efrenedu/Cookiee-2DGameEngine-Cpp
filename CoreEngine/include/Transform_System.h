#ifndef TRANSFORM_SYSTEM_H
#define TRANSFORM_SYSTEM_H
#include <vector>
#include<cstdint>
class lua_State;

//Store the Transform Data
struct Transform_Data{
    uint16_t scale;
    float angle;
    float initialAngle;
    float lastRadians;
    float accumlated_radians;
    float x;
    float y;
    bool flipped;
};

//System for Transform Component
struct Transform_System{
    public:
        void reserve_memory(int16_t num_elements);
        void free_system();
        static constexpr const char*props_names[]={"position_x","position_y","scale","rotation","flip"};
        void register_transform(float px,float py,int16_t t_scale,float angle,bool flip_val);
        Transform_Data* get_transform(uint16_t id);
        void set_flip(uint16_t id,bool val);
        static int lua_set_flip(lua_State* L);
        static int lua_get_position(lua_State* L);
        static int lua_get_rotation(lua_State* L);
    private:
        std::vector<Transform_Data> transform_list;

};

#endif // TRANSFORM_SYSTEM_H
