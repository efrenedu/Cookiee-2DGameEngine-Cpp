#ifndef CATALOG_DATABASE_H
#define CATALOG_DATABASE_H
#include<stdint.h>
#include<vector>
#include<string>

struct CombatEffectDef{
   uint16_t effectId;
   uint8_t target_type;
};

struct ItemDef{
   uint16_t itemId;
   uint16_t spriteIcon;
   uint16_t effects_mask;
   float cost;
   uint16_t max_amount;
   bool stackable;
   uint8_t itemType;
};

struct SkillDef{
    uint16_t Skillid;
    uint16_t effects_mask;
    float cost;
    float baseDamage;
    float baseCoolDown;
    uint8_t archeTypeId;

};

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
       const ItemDef* getItem(uint16_t id);
       const SkillDef* getSkill(uint16_t id);
       const PowerUpDef* getPowerup(uint16_t id);
       const CombatEffectDef* get_combateEffect(uint16_t id);
       private:
        std::vector<ItemDef> items;
        std::vector<SkillDef> skills;
        std::vector<PowerUpDef> powerups;
        std::vector<CombatEffectDef> effects;
};

#endif // CATALOG_DATABASE_H
