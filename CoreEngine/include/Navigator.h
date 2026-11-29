#ifndef NAVIGATOR_H
#define NAVIGATOR_H
#include<vector>
#include<stdint.h>

struct Navigator_System
{
    public:
       void Free_System();
    private:
        std::vector<uint16_t>EntitytoDense;
};

#endif // NAVIGATOR_H
