#ifndef DROP_SYSTEM_H
#define DROP_SYSTEM_H
#include<stdint.h>
#include<vector>

struct Drop_System
{
    public:
        void Free_System();
    private:
        std::vector<uint16_t>EntitytoDense;
};

#endif // DROP_SYSTEM_H
