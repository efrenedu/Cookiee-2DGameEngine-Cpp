#ifndef ENGINECONTEXT_H
#define ENGINECONTEXT_H
#include<cstdint>
#include<UI_event.h>
#include<Input.h>
#include<Physic_Engine.h>
#include<Game_Config.h>
#include<Render_DrawSystem.h>
#include<Screen.h>
#include<Audio_System.h>
#include<Fonts.h>
#include<texture.h>
#include<Physics.h>
#include<Scene_Manager.h>
#include<Script_System.h>
#include<Catalog_DataBase.h>
#include<Scene.h>

struct EngineContext
{
    public:
        static void init();
        static EngineContext& get();
        void set_pause(bool val);
        void exit_game();
        bool& is_paused();
        bool& requiere_finish();
        UI_event_System& get_uiEvent();
        Physic_Engine_System& get_physic_engine();
        Input_System& get_input();
        Game_Config_System& get_config();
        Render_DrawSystem& get_drawContext();
        Screen_System& get_screen();
        Audio_System& get_audio_sys();
        textureManager_system& get_texture_sys();
        Fonts_System& get_font_sys();
        Physic_Material_System& get_physic_mat_sys();
        Scene_Manager& get_scene_manager();
        Script_System& get_script_sys();
        Catalog_DataBase_System& get_catalog_sys();
        Scene& get_scene();
        static int lua_set_pause(lua_State* L);
        static int lua_get_pause(lua_State* L);
    private:
        static EngineContext* instance;
        UI_event_System ui_event;
        Game_Config_System config;
        Physic_Engine_System physic_sys;
        Input_System input_sys;
        Render_DrawSystem draw_sys;
        Audio_System audio_sys;
        Fonts_System font_sys;
        textureManager_system texture_sys;
        Screen_System screen_sys;
        Physic_Material_System physic_mat_sys;
        Scene_Manager scene_manger_sys;
        Script_System script_sys;
        Catalog_DataBase_System catalog_sys;
        Scene target_scene;
        bool pause_game;
        bool finish_game;
};

#endif // ENGINECONTEXT_H
