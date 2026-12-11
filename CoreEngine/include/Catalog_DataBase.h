#ifndef CATALOG_DATABASE_H
#define CATALOG_DATABASE_H
#include<stdint.h>
#include<vector>
#include<string>
class lua_State;

//Type of Effect
enum Effect_Types:uint8_t{
   Effect_Type_No_Effect=0,
   Effect_Type_Instant_Damage=1,
   Effect_Type_Damage_On_Time=2,
   Effect_Type_Instant_Recover=3,
   Effect_Type_Recover_On_Time=4,
   Effect_Type_Block_Damage=5,
   Effect_Type_Block_Movement=6,
   Effect_Type_Loss_Control=7,
   Effect_Type_Less_Speed=8,
   Effect_Type_More_Speed=9,
   Effect_Type_Stats_Up=10,
   Effect_Type_Stats_Lower=11,
   Effect_Type_Less_Resistence=12,
   Effect_Type_More_Resistence=13,
   Effect_Type_More_Armor=14,
   Effect_Type_Less_Armor=15,
   Effect_Type_More_Damage=16,
   Effect_Type_Less_Damage=17,
   Effect_Type_Count,

};

//Type of Stat of Characters
enum Stat_Types:uint8_t{
   Stat_Type_Agility=0,
   Stat_Type_Intelligence=1,
   Stat_Type_Wisdom=2,
   Stat_Type_Force=3,
   Stat_Type_Vit=4,
   Stat_Type_Count,
};

//Item Types
enum Item_Types:uint8_t{
   Item_Type_Armor=0,
   Item_Type_Weapon=1,
   Item_Type_Consumible=2,
   Item_Type_Quest=3,
   Item_Type_Collection=4,
   Item_Type_Key=5,
};

//Slot Item Type of Eequipament
enum SlotEquip_Item:uint8_t{
   Slot_Equip_TwoHands=0,
   Slot_Equip_LeftHand=1,
   Slot_Equip_RightHand=2,
   Slot_Equip_Head=3,
   Slot_Equip_Chest=4,
   Slot_Equip_Legs=5,
   Slot_Equip_Neck=6,
   Slot_Equip_First_Ring=7,
   Slot_Equip_Second_Ring=8,
   Slot_Equip_Third_Ring=9,
   Slot_Equip_Fourth_Ring=10,
   Slot_Equip_Bots=11,
   Slot_Equip_Equip_Guantlets=12,

};

//For Weapon Items
struct WeaponDefs{
   uint32_t effects_mask;
   uint16_t base_damage;
   uint16_t base_magicDamage;
   uint8_t slot_equipament;
};

//For Armor Items
struct ArmorDefs{
   uint32_t effects_mask;
   uint16_t base_armor;
   uint16_t base_magicArmor;
   uint8_t slot_equipament;
};

//For Consumible Items
struct Consumible_Defs{
   uint32_t effects_mask;
   uint16_t base_health;
   uint16_t base_magic;
   uint8_t unused;
};

//Effects of Skills or Items
struct CombatEffectDef{
   uint16_t effectId;
   float succes_porcent;
   uint8_t effect_type;
   uint8_t target_type;
};

//For Generated Items
struct Dinamic_ItemDef{
   uint16_t base_item;
   uint16_t item_id;
   std::vector<uint16_t> additional_stats;
   float porcent_update;
   uint8_t update_level;


};


//Items Defs
struct ItemDef{
   std::vector<int16_t> stats_base;
   union{
      WeaponDefs weaponData;
      ArmorDefs armorData;
      Consumible_Defs consumibleData;
   } data_defs;
   uint16_t itemId;
   uint16_t spriteIcon;
   uint16_t available_mask;
   uint16_t base_cost;
   uint16_t max_amount;
   bool is_unique;
   uint8_t itemType;
};

//Skills Defs
struct SkillDef{
    uint16_t Skillid;
    uint16_t effects_mask;
    float cost;
    float baseDamage;
    float baseCoolDown;
    uint8_t archeTypeId;

};

//Power Up Defs
struct PowerUpDef{
   uint16_t powerUp_Id;
   uint8_t powerUpd_Type;
   uint16_t effects_mask;
};

//System for Store the Inmutable Data of Game
struct Catalog_DataBase_System
{
    public:
       void Init(std::string source_defs);
       void Free_System();
       uint16_t register_dinamic_item(uint16_t base_item, std::vector<uint16_t> additional_stat,float porcent_update,uint8_t level_update);

       const ItemDef* getItem(uint16_t id);
       const SkillDef* getSkill(uint16_t id);
       const PowerUpDef* getPowerup(uint16_t id);
       const CombatEffectDef* get_combateEffect(uint16_t id);
       Dinamic_ItemDef* get_dinamic_item(uint16_t id_item);
       void verify_dinamic_items();
       static int lua_verify_dinamic_items(lua_State* L);
    private:
        std::vector<uint16_t> removed_dinamic_ids;
        std::vector<ItemDef> items;
        std::vector<Dinamic_ItemDef> dinamic_items;
        std::vector<SkillDef> skills;
        std::vector<PowerUpDef> powerups;
        std::vector<CombatEffectDef> effects;
};

#endif // CATALOG_DATABASE_H
