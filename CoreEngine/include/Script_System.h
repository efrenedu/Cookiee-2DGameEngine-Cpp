#ifndef SCRIPT_SYSTEM_H
#define SCRIPT_SYSTEM_H
#include <lua.hpp>
#include<string>
#include<vector>
#include<unordered_map>
#include<type_traits>

enum Functions_Types:uint8_t {
   Function_Update=0,
   Function_On_Trigger=1,
   Function_On_Collision=2,
   Function_On_Init=3,
   Function_On_Activate=4,
   Function_On_Desactivate=5,
   Function_On_Trigger_Exit=6,
   Function_On_Collision_Exit=7,
   Function_Trigger_Event=8,
   Function_Count
};

//Script Param Types
enum Script_Param_Type:uint8_t{
   Script_Param_Type_Float=0,
   Script_Param_Type_Int=1,
   Script_Param_Type_Bool=2,
   Script_Param_Type_Uint=3
};

//Script param  for Process Script Args and Return Values
struct Script_Param{
  union{
      float float_val;
      uint16_t uint_val;
      int16_t int_val;
      bool boolean_val;
   };
   uint8_t param_type;
};

//Result from Lua Function
struct Script_Result{
   std::vector<Script_Param> args;
   std::vector<Script_Param> return_values;
   std::string function_call;
   uint8_t return_expected_count;
};

//Data of Loaded Script
struct Script_Data{
    std::vector<std::string> function_avaialble;
    std::string name_alias;
    uint32_t hash_script;
    bool Save_Entity_States;
    bool is_global;
};

//Manager of Scripts
struct Script_System
{
    public:
       bool Init();
       bool register_script(std::string src_script,std::string alias_name,std::vector<std::string> functions_inside,bool is_global,bool Save_Entity_States);
       uint16_t get_script_id(std::string name_script);
       uint8_t get_script_function_id(uint16_t script_id,std::string func_name);
       std::string get_function_Name(uint16_t script_id,uint8_t func_id);
       void reset_scripts();
       void clear_system();
       void update();
       void execute_script(Script_Result& result);
       lua_State* get_lua_state();
    private:
        template<typename EnumT>static void addEnumEntry(lua_State* Lst,const char* name,EnumT val);
        static int lua_gethash_string(lua_State* L);
        void Init_BindSystemFunctions();
        void Init_BindSystemEnums();
        std::vector<Script_Data>available_scripts;
        lua_State* L=nullptr;
        uint16_t scripts_count;

};

#endif // SCRIPT_SYSTEM_H
