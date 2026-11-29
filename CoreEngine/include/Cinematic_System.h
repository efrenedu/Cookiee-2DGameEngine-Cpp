#ifndef CINEMATIC_SYSTEM_H
#define CINEMATIC_SYSTEM_H
#include<stdint.h>
#include<vector>

struct Cinematic_System
{
    public:
      void Free_System();
    private:
      std::vector<uint16_t> EntityToDense;
};

#endif // CINEMATIC_SYSTEM_H
