#if !defined(FPSENTITY_H_INCLUDED)
#define FPSENTITY_H_INCLUDED

#include "Entity.h"


/** @brief Entity specialization for FPS gameplay behavior. */
class FpsEntity : public Entity
{
public:
    /** @brief Constructs an FPS-oriented entity wrapper. */
    FpsEntity();
    /** @brief Destroys the FPS-oriented entity wrapper. */
    virtual ~FpsEntity  ();
    /** @brief Initializes FPS entity state. */
    virtual void initialize();
    /**
     * @brief Updates FPS entity state for the current frame.
     * @param curtime Frame time step in milliseconds.
     */
    virtual void update(int curtime);

    /**
     * @brief Handles incoming damage and impact effects.
     * @param damage Damage amount.
     * @param attacker Entity that caused the damage.
     * @param velocity Hit impulse direction and magnitude.
     * @param attack_type Engine attack type identifier.
     * @param info1 Additional attack-specific metadata.
     */
    virtual void onHit(int damage, Entity *attacker, Vector &velocity, int attack_type, float info1);

    /**
     * @brief Indicates whether the entity collided during its latest update.
     * @return True if a collision was detected.
     */
    bool hasCollided() { return collided_; }
    
private:
    gameent_struct *gameent_;
    bool collided_;
};

#endif // FPSENTITY_H_INCLUDED
