#if !defined(GAME_H_INCLUDED)
#define GAME_H_INCLUDED
#include "Geometry.h"
#include <Entity.h>

/** @brief Base game interface used by the CubeSlammer runtime. */
class Game
{
public:
    /** @brief Constructs a game instance. */
    Game();
    /** @brief Destroys the game instance. */
    virtual ~Game();

    /**
     * @brief Initializes the game and binds it to the engine runtime.
     * @param gamep Pointer to the active game instance.
     * @param argc Number of command line arguments.
     * @param argv Command line argument values.
     * @return True on successful initialization.
     */
    virtual bool initialize(Game *gamep, int argc, char **argv);
    //bool setMode(int mode);
    //int getMode();

    /**
        * @brief Called periodically by the engine to advance game state.
        *
        * The default implementation loops through all entities and calls their
        * update method. Override to add game-specific behavior.
     * @param curtime Frame time step in milliseconds.
     */
    virtual void update(int curtime);

    /**
     * @brief Updates all registered entities.
     * @param curtime Frame time step in milliseconds.
     */
    virtual void updateEntities(int curtime);

    /**
     * @brief Called periodically by the engine to render game state.
     *
     * The default implementation loops through all entities and calls their
     * render method.
     */
    virtual void render();
    
    /**
     * @brief Inserts an entity into the game.
     * @param entity Entity instance to add.
     * @return Engine entity identifier.
     */
    static int addEntity(Entity *entity);
    /**
     * @brief Inserts an entity into the game at a specific position and orientation.
     * @param entity Entity instance to add.
     * @param pos Spawn position.
     * @param dir Spawn direction represented as yaw, pitch, and roll.
     * @return Engine entity identifier.
     */
    static int addEntity(Entity *entity, Vector pos, Vector dir);
    /**
     * @brief Replaces an existing entity with a new one.
     * @param original Entity currently tracked by the engine.
     * @param replacement New entity that takes the original slot.
     * @return Engine entity identifier for the replacement.
     */
    static int replaceEntity(Entity *original, Entity *replacement);

    /** @brief Starts the game engine main loop. */
    void start();

    /**
     * @brief Handles a key input event.
     * @param code Engine key code.
     * @param isdown True when pressed, false when released.
     * @param modstate Modifier state bitmask.
     */
    virtual void processKey(int code, bool isdown, int modstate);
    /**
     * @brief Handles relative mouse movement input.
     * @param dx Horizontal mouse delta.
     * @param dy Vertical mouse delta.
     */
    virtual void processMouseMove(int dx, int dy);
    /**
     * @brief Runs the default built-in key processing pipeline.
     * @param code Engine key code.
     * @param isdown True when pressed, false when released.
     * @param modstate Modifier state bitmask.
     */
    void builtinProcessKey(int code, bool isdown, int modstate);
    /**
     * @brief Runs the default built-in mouse processing pipeline.
     * @param dx Horizontal mouse delta.
     * @param dy Vertical mouse delta.
     */
    void builtinProcessMouseMove(int dx, int dy);

    //void setCameraMode(int mode, int mask = (POSITION MASK | DIRECTION_MASK));
    //int getCameraMode(int mask = (POSITION MASK | DIRECTION_MASK));
    /**
     * @brief Sets the active camera position.
     * @param x World X coordinate.
     * @param y World Y coordinate.
     * @param z World Z coordinate.
     */
    void setCameraPosition(float x, float y, float z);
    //void setCameraPosition(Vector pos);
    /**
     * @brief Sets the active camera orientation.
     * @param yaw Yaw angle in degrees.
     * @param pitch Pitch angle in degrees.
     * @param roll Roll angle in degrees.
     */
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

