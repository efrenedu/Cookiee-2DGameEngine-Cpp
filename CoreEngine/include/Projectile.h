#ifndef PROJECTILE_H
#define PROJECTILE_H
#include<vector>
#include<stdint.h>

struct Projectile
{
    public:
      void Free_System();
    private:
        std::vector<uint16_t>EntitytoDense;
};

#endif // PROJECTILE_H
