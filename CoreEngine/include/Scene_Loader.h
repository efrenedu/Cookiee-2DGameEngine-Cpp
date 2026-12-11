#ifndef SCENE_LOADER_H
#define SCENE_LOADER_H
#include "pugixml.hpp"
#include "json.hpp"
#include <Converter.h>
#include <Component.h>
#include<hash_support.h>
#include <iostream>
#include<TileMap.h>
#include<Camera.h>
#include<Render.h>
#include<SpriteComposer.h>
#include<Transform_System.h>
#include<Player.h>
#include<Enemy.h>
#include<Interactuable.h>
#include<Animation.h>
#include<UI_System.h>
#include<Inventory.h>
#include<Combat_System.h>


class Scene;

//For Load Scenes
struct Scene_Loader{
   public:
      bool LoadSceneXML(const char* filePath, Scene* target_scene,const char* root_name,const char* entity_node_name,const char* component_node_name,const char* header_name);
      bool LoadSceneJSON(const char* filePath,Scene* target_scene,const char* root_name,const char* entity_node_name,const char* component_node_name,const char* header_name);
      bool LoadSceneTiledXML(const char* filepath,Scene* target_scene,float& w_mapPixels,float& h_mapPixels,std::vector<uint16_t>& ui_entities);
   private:
     void reassign_StringParams(Entity_Props& props,std::unordered_map<uint32_t ,uint16_t>hash_names);
};

#endif // SCENE_LOADER_H
