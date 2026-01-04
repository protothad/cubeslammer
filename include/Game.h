#if !defined(GAME_H_INCLUDED)
#define GAME_H_INCLUDED

int engine_main(int argc, char **argv);

class Entity;

class Game
{
public:
    Game();
    virtual ~Game();

    bool initializeGame();

    // Called periodically by the game engine.
    // The default loops through all entities, calling their update method.
    // Override this to add additional custom game behavior.
    virtual void updateGame(int curtime);

    // Called periodically by the game engine.
    // Loops through all entities, calling their render method.
    virtual void renderGame();

    // Insert an entity into the game.
    int addEntity(Entity *entity);
    // Insert an entity into the game at the specified position.
    //int addEntity(Entity *entity, vec pos);

    void start(int argc, char **argv);

protected:
    Entity *oneent;
};

#endif // GAME_H_INCLUDED

