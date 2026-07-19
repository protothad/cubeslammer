#if !defined(GAMEENTITY_H_INCLUDED)
#define GAMEENTITY_H_INCLUDED

#include "Entity.h"

/** @brief Wrapper class for the Tesseract gameent structure. */

class GameEntity : Entity
{
public:
    /** @brief Constructs a game-entity wrapper. */
    GameEntity();
    /** @brief Destroys a game-entity wrapper. */
    virtual ~GameEntity();

    /**
     * @brief Updates game-entity state for the current frame.
     * @param curtime Frame time step in milliseconds.
     */
    virtual void update(int curtime);
    /** @brief Renders the game entity for the current frame. */
    virtual void render();

protected:
    //entity_struct *entity_;
};

#endif // ENTITY_H_INCLUDED
