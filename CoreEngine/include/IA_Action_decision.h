#ifndef IA_ACTION_DECISION_H
#define IA_ACTION_DECISION_H
#include<stdint.h>
#include<vector>

struct IA_Action_System
{
    public:
       void Free_System();
    private:
        std::vector<uint16_t> EntityToDense;
};

#endif // IA_ACTION_DECISION_H
