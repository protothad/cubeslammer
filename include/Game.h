#if !defined(GAME_H_INCLUDED)
#define GAME_H_INCLUDED

//#include <vector>

class Entity;

class Game
{
public:
    Game();
    virtual ~Game();

    bool initialize();
    //bool initialize(int mode);
    //bool setMode(int mode);
    //int getMode();

    // Called periodically by the game engine.
    // The default loops through all entities, calling their update method.
    // Override this to add additional custom game behavior.
    virtual void update(int curtime);

    // Called periodically by the game engine.
    // Loops through all entities, calling their render method.
    virtual void render();

    // Insert an entity into the game.
    int addEntity(Entity *entity);
    // Insert an entity into the game at the specified position.
    //int addEntity(Entity *entity, Vector pos);

    void start(int argc, char **argv);

    virtual void processKey(int code, bool isdown, int modstate);
    virtual void processMouseMove(int dx, int dy);
    void builtinProcessKey(int code, bool isdown, int modstate);
    void builtinProcessMouseMove(int dx, int dy);

    //void setCameraPosition(float x, float y, float z);
    //void setCameraPosition(Vector pos);
    //void setCameraDirection(float yaw, float pitch, float roll);
    //void setCameraDirection(Vector dir);
    //void setCamera(Vector pos, Vector dir);
protected:
    //std::vector<Entity*> m_Entities;
};

#endif // GAME_H_INCLUDED

