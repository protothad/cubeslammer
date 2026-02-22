#if !defined(GAME_H_INCLUDED)
#define GAME_H_INCLUDED
#include "Geometry.h"
#include <Entity.h>

class Game
{
public:
    Game();
    virtual ~Game();

    virtual bool initialize(Game *gamep, int argc, char **argv);
    //bool setMode(int mode);
    //int getMode();

    // Called periodically by the game engine.
    // The default loops through all entities, calling their update method.
    // Override this to add additional custom game behavior.
    virtual void update(int curtime);

    virtual void updateEntities(int curtime);

    // Called periodically by the game engine.
    // Loops through all entities, calling their render method.
    virtual void render();
    
    // Insert an entity into the game.
    static int addEntity(Entity *entity);
    // Insert an entity into the game at the specified position.
    static int addEntity(Entity *entity, Vector pos, Vector dir);
    // Replace an existing entity with a new one.
    static int replaceEntity(Entity *original, Entity *replacement);

    // Start the game engine's main loop.
    void start();

    virtual void processKey(int code, bool isdown, int modstate);
    virtual void processMouseMove(int dx, int dy);
    void builtinProcessKey(int code, bool isdown, int modstate);
    void builtinProcessMouseMove(int dx, int dy);

    //void setCameraMode(int mode, int mask = (POSITION MASK | DIRECTION_MASK));
    //int getCameraMode(int mask = (POSITION MASK | DIRECTION_MASK));
    void setCameraPosition(float x, float y, float z);
    //void setCameraPosition(Vector pos);
    void setCameraDirection(float yaw, float pitch, float roll);
    //void setCameraDirection(Vector dir);
    //void setCamera(Vector pos, Vector dir);
    //void moveCamera(Vector pos);
    //void moveCamera(Vector pos, Vector dir);
    //void rotateCamera(Vector dir);
    //void connectCamera(Entity *entity);
    //void connectCamera(Entity *entity, int mode);
    //void disconnectCamera();
    //Entity *getCameraEntity();

protected:
    //std::vector<Entity*> m_Entities;
};

#endif // GAME_H_INCLUDED

