#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include<string>
#include<stdint.h>
#include<vector>
class lua_State;

struct Scene_Manager{
  public:
    bool Init(std::vector<std::string> scenes_sources);
    void freeMemorty();
    void set_scene(int8_t index);
    int8_t get_request_scene();
    void clear_scene_request(bool load_succes);
    std::string get_scene_source(int8_t scene_id);
    int8_t get_actual_Scene();
    static int lua_set_Scene(lua_State* L);
    static int lua_getActual_Scene(lua_State* L);
  private:
    int8_t next_scene;
    int8_t actual_scene;
    std::vector<std::string> scenes_list;
};



#endif // SCENE_MANAGER_H
