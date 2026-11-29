#ifndef INVENTORY_H
#define INVENTORY_H
#include<vector>
#include<stdint.h>

struct Inventory_Data{
   std::vector<uint8_t> slots_states;
   std::vector<uint16_t> items_slots;
   float money;
   bool open;
};
struct Inventory
{
    public:
        void Free_System();
    private:
        std::vector<Inventory_Data> inventory_list;
};

#endif // INVENTORY_H
