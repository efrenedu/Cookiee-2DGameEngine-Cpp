#ifndef INVENTORY_H
#define INVENTORY_H
#include<vector>
#include<stdint.h>
#include<unordered_map>
class lua_State;
class ItemDef;
class Dinamic_ItemDef;

//Inventory Types
enum Inventory_Types:uint8_t{
   Inventory_Type_One_Slot=0,
   Inventory_Type_Weight_Slots=1,
   Inventory_Type_Grid_Slots=2,
   Inventory_Type_MultiBag=3
};

//Grid Data of Inventory Item
struct Item_Inventory_Grid{
   uint8_t width_expantion;
   uint8_t height_expantion;
};
//Weight Data of Inventory Item
struct Item_Inventory_Weigh{
   uint8_t kilograms_per_unit;
   uint8_t unused;
};
//Bag data of Inventory Item
struct Item_Inventory_Bag{
   uint8_t bag_index;
   uint8_t slot_bag_index;
};

//Data of Item Inside Inventory
struct Item_Inventory{
   uint16_t item_id;
   uint16_t item_amount;
   uint16_t limit_carry;
   uint16_t sprite_show;
   union{
      Item_Inventory_Grid grid_data;
      Item_Inventory_Bag bag_data;
      Item_Inventory_Weigh weight_data;
   };
   uint8_t upgrades_count;
   bool is_dinamic;
   std::vector<uint16_t> additional_effects;
};

//Data for Grid Based Inventory
struct Inventory_Grid_Data{
   uint8_t columns_grid;
   uint8_t rows_grid;
};


//Data for Weight Based Inventory
struct Inventory_Weight_Data{
   uint8_t max_weight;
   uint8_t actual_weight;
};
//Data for Bag Based Inventory
struct Inventory_Bag_Data{
   uint8_t max_items_perBag;
   uint8_t max_bags;
};

//Data of Inventory
struct Inventory_Data{
   std::vector<Item_Inventory> items_inside;
   std::unordered_map<uint16_t,uint16_t> expand_carry_items;
   uint16_t money;
   uint16_t limit_money;
   uint8_t inventory_type;
   uint16_t limit_items;
   union{
      Inventory_Grid_Data grid_data;
      Inventory_Weight_Data weight_data;
      Inventory_Bag_Data bag_data;
   };
   bool open;
};
struct Inventory
{
    public:
        void Free_System();
        void reserve_memory(uint16_t inventory_count,uint16_t enity_count);
        void register_Inventory(uint16_t id,uint8_t inventory_type,uint16_t limit_money,uint16_t max_items,uint8_t max_weight,uint8_t columns,uint8_t rows,uint8_t items_perbag,uint8_t max_Bags);
        Inventory_Data* get_Inventory_data(uint16_t id);
        uint16_t add_Item(uint16_t inv_id,uint16_t item_id,uint16_t count_add,bool is_dinamic);
        bool consume_item(uint16_t inv_id,uint16_t item_id,uint16_t count_remove);
        bool use_item(uint16_t inv_id,uint16_t slot_index);
        void trigger_itemAction(uint16_t inv_id,const ItemDef* def_item,Dinamic_ItemDef* dinamic_def);

        bool Item_Exist(uint16_t inv_id,uint16_t id);
        bool Item_Exist_On_Any_Inventory(uint16_t id_item);

        uint16_t get_item_amount(uint16_t inv_id,uint16_t id_item);

        uint16_t get_SlotIndex(uint16_t inv_id,uint16_t item_id);
        uint16_t get_itemId(uint16_t inv_id,uint8_t slot_index );
        uint16_t add_money(uint16_t inv_id,uint16_t cant);
        void remove_money(uint16_t inv_id,uint16_t cant);
        bool has_money(uint16_t inv_id,uint16_t cant);
        uint16_t get_money(uint16_t inv_id);
        void organize(uint16_t inv_id,uint8_t method);
        void set_expand_carry_value(uint16_t inv_id,uint16_t id_item,uint16_t cant);
        void set_limit_money(uint16_t inv_id,uint16_t new_limit);

        static int lua_get_item_amount(lua_State* L);
        static int lua_add_Item(lua_State* L);
        static int lua_consume_Item(lua_State* L);
        static int lua_Item_Exist(lua_State*L);
        static int lua_getItem_bySlot(lua_State*L);
        static int lua_getSlot_byItem(lua_State* L);
        static int lua_add_Money(lua_State* L);
        static int lua_remove_Money(lua_State* L);
        static int lua_has_Money(lua_State* L);
        static int lua_get_money(lua_State* L);
        static int lua_set_expand_carry(lua_State* L);
        static int lua_set_limit_money(lua_State* L);
        static int lua_use_item(lua_State* L);
    private:
        std::vector<Inventory_Data> inventory_list;
        std::vector<uint16_t> entitytoDense;


};

#endif // INVENTORY_H
