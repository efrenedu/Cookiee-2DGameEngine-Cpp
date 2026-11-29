#ifndef HASH_SUPPORT_H
#define HASH_SUPPORT_H
#include<Physics.h>
#include<Component.h>
#include<cstdint>
#include<array>
#include<Input.h>
#include<Animation.h>

//Make a Hash Uint32 from a String
inline constexpr uint32_t hashString(const char* str,uint32_t hash_t=2166136261u){

   uint32_t val_multiply=16777619u;
   return (*str=='\0')?hash_t:hashString(str+1,(hash_t^static_cast<uint8_t>(*str))*val_multiply);

}
//operator _hash
inline constexpr uint32_t operator""_hash(const char* str,size_t len){
   return hashString(str);
}


//Get the Component Type from a String using the hash of it
inline constexpr uint8_t ComponentName_to_ComponentIndex(const char* name ){
   if(!name){
      return components_types::UKNOW_COMP;
   }
   switch(hashString(name)){
      case "transform"_hash: return components_types::TRANSFORM_COMP;
      case "render"_hash:return components_types::RENDER_COMP;
      case "collider"_hash:return components_types::COLLIDER_COMP;
      case "rigidbody"_hash:return components_types::RIGIDBODY_COMP;
      case "joint"_hash:return components_types::JOINT_COMP;
      case "animator"_hash:return components_types::ANIMATOR_COMP;
      case "player"_hash:return components_types::PLAYER_COMP;
      case "spriteComposer"_hash:return components_types::SPRITECOMPOSER_COMP;
      case "UI"_hash:return components_types::UI_COMP;
      case "enemy"_hash:return components_types::ENEMY_COMP;
      case "interactuable"_hash:return components_types::INTERACTUABLE_COMP;
      case "navigator"_hash:return components_types::NAVIGATOR_COMP;
      case "audio_source"_hash:return components_types::AUDIO_SOURCE_COMP;
      case "light"_hash:return components_types::LIGHT_SOURCE_COMP;
      case "combat"_hash:return components_types::COMBAT_SYSTEM_COMP;
      case "inventory"_hash:return components_types::INVENTORY_COMP;
      case "projectile"_hash:return components_types::PROJECTILE_COMP;
      case "pickup"_hash:return components_types::PICKUP_COMP;
      case "cinematic"_hash:return components_types::CINEMATIC_COMP;
      case "IA_action"_hash:return components_types::IA_ACTION_DECISION_COMP;
      default: return components_types::UKNOW_COMP;
   }

}
//Get the List of Availables components Names
inline constexpr auto GetComponentKeysNames(){
    std::array<const char*,COMP_COUNT> keys={
      "transform","render","camera","collider","rigidbody","joint","animator","spriteComposer","UI",
      "player","enemy","interactuable","navigator","audio_source","light","combat","inventory","projectile",
      "pickup","cinematic","IA_action"
    };
    return keys;
}

//get the Id of a Layer of Collision from the String Hash of it
inline constexpr uint16_t get_LayerCollider_mask(const char* name_layer){
   if(!name_layer){
      return Collision_Category::COLLISION_NONE;
   }
   switch(hashString(name_layer)){
      case "world"_hash:return Collision_Category::COLLISION_WORLD;
      case "ground"_hash:return Collision_Category::COLLISION_GROUND;
      case "player"_hash:return Collision_Category::COLLISION_PLAYER;
      case "enemy"_hash:return Collision_Category::COLLISION_ENEMY;
      case "player_bullet"_hash:return Collision_Category::COLLISION_PLAYER_BULLET;
      case "enemy_bullet"_hash:return Collision_Category::COLLISION_ENEMY_BULLET;
      case "trigger"_hash:return Collision_Category::COLLISION_TRIGGER;
      case "item"_hash:return Collision_Category::COLLISION_ITEM;
      case "all"_hash:return Collision_Category::COLLISION_EVERYTHING;
      default: return Collision_Category::COLLISION_NONE;
   }
}

//Get the Figure Type from the String Hash of It
inline constexpr uint8_t get_figure_type(const char* name_fig){
   if(!name_fig){
      return FIGURE_TYPE::FIGURE_NONE;
   }
   switch(hashString(name_fig)){
      case "circle"_hash:return FIGURE_TYPE::FIGURE_CIRCLE;
      case "square"_hash:return FIGURE_TYPE::FIGURE_SQUARE;
      case "polygon"_hash:return FIGURE_TYPE::FIGURE_POLYGON;
      default: return FIGURE_TYPE::FIGURE_NONE;
   }
}

//Get the Body Type from the String Hash of It
inline constexpr uint8_t get_body_type(const char* name_type){
   if(!name_type){
      return BODY_TYPES::BODY_DINAMIC;
   }
   switch(hashString(name_type)){
      case "dinamic"_hash:return BODY_TYPES::BODY_DINAMIC;
      case "kinematic"_hash:return BODY_TYPES::BODY_KINEMATIC;
      case "static"_hash:return BODY_TYPES::BODY_STATIC;
      default: return BODY_TYPES::BODY_DINAMIC;
   }
}

//Get the Keyboard Id from the String Hash of the Player Action
inline constexpr uint8_t get_key_id(const char* name_key){
   if(!name_key){
      return KEY_INVALID;
   }
   switch(hashString(name_key)){
      case "Action_Key"_hash:return KEY_ACTION;
      case "Action_Second_Key"_hash:return KEY_SECOND_ACTION;
      case "Interact_Key"_hash:return KEY_INTERACT;
      case "Jump_Key"_hash:return KEY_JUMP;
      case "Left_Key"_hash:return KEY_LEFT;
      case "Right_Key"_hash:return KEY_RIGHT;
      case "Up_Key"_hash:return KEY_UP;
      case "Down_Key"_hash:return KEY_DOWN;

      default: return KEY_INVALID;
   }
}

//Get the Animator Parameter Id from a String
inline constexpr uint8_t get_AnimatorParam_Id(const char* param_name){
   if(!param_name){
      return CONDITION_VELOCITY_X;
   }
   switch(hashString(param_name)){
      case "Vel X"_hash:return CONDITION_VELOCITY_X;
      case "Vel Y"_hash:return CONDITION_VELOCITY_Y;
      case "Damage"_hash:return CONDITION_DAMAGED;
      case "Dead"_hash:return CONDITION_DEAD;
      case "Attack"_hash:return CONDITION_ATTACK;
      case "Attack_Type"_hash:return CONDITION_ATTACK_TYPE;
      case "Attack_Count"_hash:return CONDITION_ATTACK_COUNT;
      case "Ground"_hash: return CONDITION_GROUND;
      default: return CONDITION_VELOCITY_X;
   }
}
//Get the Type of Animation Condition Verification from a String
inline constexpr uint8_t get_AnimationCondition_VerificationType(const char* verification_name){
   if(!verification_name){
      return VERIFICATION_EQUALS;
   }
   switch(hashString(verification_name)){
      case "Equals"_hash:return VERIFICATION_EQUALS;
      case "Not Equals"_hash:return VERIFICATION_NOT_EQUALS;
      case "Greater"_hash:return VERIFICATION_GREATER;
      case "Lower"_hash:return VERIFICATION_LOWER;
      case "Lower or Equals"_hash:return VERIFICATION_LOWER_OR_EQUALS;
      case "Greater or Equals"_hash:return VERIFICATION_GREATER_OR_EQUALS;
      default: return VERIFICATION_EQUALS;
   }
}

//get the Type of Joint from a String
inline constexpr uint8_t get_JointType(const char* name){
   if(!name){
      return JOINT_INVALID;
   }
   switch(hashString(name)){
      case "distance"_hash:return DISTANCE_JOINT;
      case "revolute"_hash:return REVOLUTE_JOINT;
      case "prismatic"_hash:return PRISMATIC_JOINT;
      case "weld"_hash:return WELD_JOINT;
      case "pulley"_hash:return PULLEY_JOINT;
      default: return JOINT_INVALID;
   }
}

#endif // HASH_SUPPORT_H
