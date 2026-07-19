#if !defined(FPSGAME_H_INCLUDED)
#define FPSGAME_H_INCLUDED
#include <Game.h>

/** @brief FPS-oriented Game implementation. */
class FpsGame : public Game
{
public:
    /** @brief Constructs an FPS game implementation. */
    FpsGame();
    /** @brief Destroys the FPS game implementation. */
    virtual ~FpsGame();

    //virtual bool initialize();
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

    // Should this go in the Game base class instead?
    //void showHudGun(bool show);

protected:
};

#endif // FPSGAME_H_INCLUDED

