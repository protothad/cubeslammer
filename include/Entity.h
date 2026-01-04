#if !defined(ENTITY_H_LIB_INCLUDED)
#define ENTITY_H_LIB_INCLUDED

#if defined(BUILD_LIB_CUBESLAMMER)
#include "gamecore.h"
#endif

struct gameent;

class Entity
{
public:
    Entity();
    virtual ~Entity();

    virtual void update(int curtime);
    virtual void render();
    
    bool loadModel(char *modelname);
    void setPosition(float x, float y, float z);
    bool move(float x, float y, float z);

protected:
   float x, y, z;
   char *modelName;
   int entityCount;
#if defined(BUILD_LIB_CUBESLAMMER)
   dynent *entity;
#else
   void *entity;
#endif
};

#endif // ENTITY_H_LIB_INCLUDED
