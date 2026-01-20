#if !defined(ENTITY_H_LIB_INCLUDED)
#define ENTITY_H_LIB_INCLUDED

#include "Geometry.h"

class Entity
{
public:
    Entity();
    //Entity(... params ...);
    virtual ~Entity();

    virtual void update(int curtime);
    virtual void render();
    
    bool loadModel(const char *modelname); // deprecate?
    //Model *loadModel(char *modelname);
    //bool attachModel(Model *model);
    //Model *getModel();

    //Entity *getSubEntity(int index);
    //int *getSubEntityCount();
    //int addSubEntity(Entity *subent);
    //Entity *getParentEntity();

    //Vector getPosition();
    //Vector getDirection();
    float getX();
    float getY();
    float getZ();
    float getPitch();
    float getYaw();
    float getRoll();
    void setX(float x);
    void setY(float y);
    void setZ(float z);
    void setPitch(float pitch);
    void setYaw(float yaw);
    void setRoll(float roll);
    void setPosition(float x, float y, float z);
    void setPosition(Vector pos);
    void setPosDir(Vector pos, Vector dir);
    void setDirection(float yaw, float pitch, float roll);
    void setDirection(Vector dir);

    //void rotate(Vector rotation);
    //void rotate(float x, float y, float z);
    //int checkRotate(Vector rotation, Entity **ent = NULL);
    //int checkRotate(float x, float y, float z, Entity **ent = NULL);

    void move(float x, float y, float z);
    void move(Vector pos);
    int checkMove(float x, float y, float z, Entity **ent = NULL);
    int checkMove(Vector pos, Entity **ent = NULL);
    int checkCollision(float x, float y, float z, Entity **ent = NULL);
    int checkCollision(Vector pos, Entity **ent = NULL);
    bool checkMapCollision(float x, float y, float z);
    bool checkMapCollision(Vector pos);
    Entity *checkEntityCollision(float x, float y, float z);
    Entity *checkEntityCollision(Vector pos);

    //void setCollideEllipse(...);
    //void setCollideBox(...);
    //void setCollideCylinder(...);

    //void setScale(float scale);

    // COLLISION CALL HIERARCHY
    // bool collide(physent *d, const vec &dir, float cutoff, bool playercol, bool insideplayercol)
    //              defaults: dir = vec(0,0,0), cutoff = 0f, playercol = true insideplayercol = false
    //     bool octacollide(physent *d, const vec &dir, float cutoff, const ivec &bo, const ivec &bs)
    //         ---- start with worlDcube passed into cube *c
    //         bool octacollide(physent *d, const vec &dir, float cutoff, const ivec &bo, const ivec &bs, 
    //                          const cube *c, const ivec &cor, int size)
    //     bool plcollide(physent *d, const vec &dir, bool insideplayercol)
    //         ---- build a list of entities and iterate throughe each as 'o'
    //         bool plcollide(physent *d, const vec &dir, physent *o)
    //             ---- call appriopriate collision function based on d->collidetype and o->collidetype
    //             ellipseboxcollide(...)
    //             ellipsecollide(...)
    //             plcollide<mpr::EntOBB, mpr::EntOBB>(d, dir, o)
    //             plcollide<mpr::EntOBB, mpr::EntCylinder>(d, dir, o)

protected:
   float x_, y_, z_;
    char *model_name_;
    void *dyn_entity_;
//public:
//    Game *game_;
};

#endif // ENTITY_H_LIB_INCLUDED
