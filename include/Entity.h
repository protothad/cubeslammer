#if !defined(ENTITY_H_LIB_INCLUDED)
#define ENTITY_H_LIB_INCLUDED

#include "Geometry.h"

#if defined(BUILD_LIB_CUBESLAMMER)
#include "gamecore.h"
#endif

struct gameent;

class Entity
{
public:
    Entity();
    //Entity(... params ...);
    virtual ~Entity();

    virtual void update(int curtime);
    virtual void render();
    
    bool loadModel(char *modelname);
    //vec getPosition();
    //float getX();
    //float getY();
    //float getZ();
    //float getPitch();
    //float getYaw();
    //float getRoll();
    //void set...
    void setPosition(float x, float y, float z);
    void setPosition(Vector pos);
    //void setPosition(Vector pos, Vector dir);
    //void setDirection(float yaw, float pitch, float roll);
    void setDirection(Vector dir);
    bool move(float x, float y, float z);
    int checkMove(Vector move, Entity **ent = NULL);
    int checkCollision(float x, float y, float z, Entity **ent = NULL);
    int checkCollision(Vector pos, Entity **ent = NULL);
    //bool rotate(vec rotation);
    //bool rotate(float x, float y, float z);
    //void setBoundries(float radius ...)
    //void setScale(float scale);

    //void connectCamera();
    //void disconnectCamera();
protected:
   float x, y, z;
   char *modelName;
#if defined(BUILD_LIB_CUBESLAMMER)
   dynent *dynEntity;
#else
   void *dynEntity;
#endif
};

#endif // ENTITY_H_LIB_INCLUDED
