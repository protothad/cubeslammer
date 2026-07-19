#if !defined(ENTITY_H_INCLUDED)
#define ENTITY_H_INCLUDED

#include "Geometry.h"
#include "Model.h"

#define dEnt ((dynent *) entity_)

/** @brief High-level entity wrapper over the underlying engine dynent structure. */
class Entity
{
public:
    /** @brief Constructs an engine-backed entity wrapper. */
    Entity();

    // Entity(Vector position, Vector orientation, Vector velocity,
    //        Model *model, int entity_type);

    /** @brief Destroys the entity wrapper. */
    virtual ~Entity();

    /** @brief Initializes entity state after construction. */
    virtual void initialize();
    /**
     * @brief Updates entity simulation for the current frame.
     * @param timeslice Frame time step in milliseconds.
     */
    virtual void update(int timeslice);
    /** @brief Renders this entity for the current frame. */
    virtual void render();
    
    /**
     * @brief Loads and attaches a model by name.
     * @param modelname Engine model resource name.
     * @return True if model loading succeeded.
     */
    bool loadModel(const char *modelname); // deprecate?

    //Model *loadModel(char *modelname);
    //bool attachModel(Model *model);
    //Model *getModel();

    //Entity *getSubEntity(int index);
    //int *getSubEntityCount();
    //int addSubEntity(Entity *subent);
    //Entity *getParentEntity();

    /**
     * @brief Returns the underlying engine entity structure.
     * @return Opaque pointer to the backing engine entity structure.
     */
    inline void *getDynent() { return entity_; }

    /** @name Identity And Classification */
    /// @{
    /** @brief Sets the engine entity identifier. */
    inline void setID(int id) { entity_id_ = id; }
    /** @brief Gets the engine entity identifier. */
    inline int getID() { return entity_id_; }

    /** @brief Sets the engine-defined entity type value. */
    inline void setEntityType(int type) { entity_type_ = type; }
    /** @brief Gets the engine-defined entity type value. */
    inline int getEntityType() { return entity_type_; }
    /// @}

    /**
     * @brief Sets collision and camera bounds for the wrapped entity.
     * @param radius Horizontal collision radius.
     * @param eyeheight Eye height from origin.
     * @param aboveeye Height above eye position.
     */
    inline void setBounds(float radius, float eyeheight, float aboveeye)
    {
        entity_->radius = radius;
        entity_->eyeheight = eyeheight;
        entity_->aboveeye = aboveeye;
    }

    /** @name Spatial Accessors */
    /// @{
    /** @brief Gets a mutable pointer to world position. */
    inline Vector *getPosition()
    {
        return (Vector *) &entity_->o;
    }

    /** @brief Gets a mutable pointer to linear velocity. */
    inline Vector *getVelocity()
    {
        return (Vector *) &entity_->vel;
    }

    //Vector *getOrientation();

    /** @brief Gets world X position. */
    inline float getX()
    {
        return entity_->o.x;
    }

    /** @brief Gets world Y position. */
    inline float getY()
    {
        return entity_->o.y;
    }

    /** @brief Gets world Z position. */
    inline float getZ()
    {
        return entity_->o.z;
    }

    /** @brief Gets pitch in degrees. */
    inline float getPitch()
    {
        return entity_->pitch;
    }

    /** @brief Gets yaw in degrees. */
    inline float getYaw()
    {
        return entity_->yaw;
    }

    /** @brief Gets roll in degrees. */
    inline float getRoll()
    {
        return entity_->roll;
    }
    /// @}

    /** @name Spatial Mutators */
    /// @{
    /** @brief Sets world X position. */
    inline void setX(float x)
    {
        entity_->o.x = x;
    }

    /** @brief Sets world Y position. */
    inline void setY(float y)
    {
        entity_->o.y = y;
    }

    /** @brief Sets world Z position. */
    inline void setZ(float z)
    {
        entity_->o.z = z;
    }

    /** @brief Sets pitch in degrees. */
    inline void setPitch(float pitch)
    {
        entity_->pitch = pitch;
    }

    /** @brief Sets yaw in degrees. */
    inline void setYaw(float yaw)
    {
        entity_->yaw = yaw;
    }

    /** @brief Sets roll in degrees. */
    inline void setRoll(float roll)
    {
        entity_->roll = roll;
    }

    /** @brief Adds a delta to pitch in degrees. */
    inline void changePitch(float change)
    {
        entity_->pitch += change;
    }

    /** @brief Adds a delta to yaw in degrees. */
    inline void changeYaw(float change)
    {
        entity_->yaw += change;
    }

    /** @brief Adds a delta to roll in degrees. */
    inline void changeRoll(float change)
    {
        entity_->roll += change;
    }

    /**
     * @brief Sets world position components.
     * @param xpos X position.
     * @param ypos Y position.
     * @param zpos Z position.
     */
    inline void setPosition(float xpos, float ypos, float zpos)
    {
        entity_->o = Vector(xpos, ypos, zpos);
    }

    /** @brief Sets world position from a vector. */
    inline void setPosition(Vector pos)
    {
        entity_->o = pos;
    }

    /**
     * @brief Sets orientation in degrees.
     * @param yaw Yaw angle.
     * @param pitch Pitch angle.
     * @param roll Roll angle.
     */
    inline void setOrientation(float yaw, float pitch, float roll)
    {
        entity_->yaw   = yaw;
        entity_->pitch = pitch;
        entity_->roll  = roll;
    }

    /** @brief Sets orientation from a vector interpreted as yaw, pitch, and roll. */
    inline void setOrientation(Vector orientation)
    {
        entity_->yaw   = orientation.yaw;
        entity_->pitch = orientation.pitch;
        entity_->roll  = orientation.roll;
    }

    /**
     * @brief Builds orientation from a direction vector.
     * @param direction Direction in world space.
     */
    inline void setOrientationFromVector(Vector direction){
        entity_->yaw   = atan2f(-direction.x, direction.y) * 180.0f / M_PI;
        entity_->pitch = asinf(direction.z / sqrtf(direction.x*direction.x + direction.y*direction.y + direction.z*direction.z)) * 180.0f / M_PI;
        entity_->roll  = 0.0f;
    }

    /** @brief Aligns orientation to current velocity direction. */
    inline void setOrientationFromVector()
    {
        setOrientationFromVector(Vector(entity_->vel.x, entity_->vel.y, entity_->vel.z));
    }

    /** @brief Applies an orientation delta represented as yaw, pitch, and roll. */
    inline void changeOrientation(Vector rotation)
    {
        changeOrientation(rotation.yaw, rotation.pitch, rotation.roll);
    }

    /** @brief Applies orientation deltas in degrees. */
    inline void changeOrientation(float yaw, float pitch, float roll)
    {
        entity_->yaw   += yaw;
        entity_->pitch += pitch;
        entity_->roll  += roll;
    }

    /** @brief Rotates orientation to face a world-space target point. */
    inline void lookAt(Vector target) {
        Vector direction = Vector(target).sub(entity_->o);
        setOrientationFromVector(direction);
    }

    /** @brief Rotates orientation to face a world-space target point. */
    inline void lookAt(float x, float y, float z) {
        lookAt(Vector(x, y, z));
    }
    /// @}

    /** @name Velocity Controls */
    /// @{
    /** @brief Sets linear velocity vector. */
    inline void setVelocity(Vector velocity)
    {
        entity_->vel = velocity;
    }

    /** @brief Sets linear velocity components. */
    inline void setVelocity(float xvel, float yvel, float zvel)
    {
        entity_->vel = Vector(xvel, yvel, zvel);
    }

    /** @brief Sets X component of linear velocity. */
    inline void setXVelocity(float xvel)
    {
        entity_->vel.x = xvel;
    }
    /** @brief Sets Y component of linear velocity. */
    inline void setYVelocity(float yvel)
    {
        entity_->vel.y = yvel;
    }
    /** @brief Sets Z component of linear velocity. */
    inline void setZVelocity(float zvel) 
    {
        entity_->vel.z = zvel;
    }

    /** @brief Gets X component of linear velocity. */
    inline float getXVelocity()
    {
        return entity_->vel.x;
    }

    /** @brief Gets Y component of linear velocity. */
    inline float getYVelocity()
    {
        return entity_->vel.y;
    }

    /** @brief Gets Z component of linear velocity. */
    inline float getZVelocity()
    {
        return entity_->vel.z;
    }

    /**
     * @brief Gets movement speed magnitude.
     * @return Magnitude of the current velocity vector.
     */
    inline float getSpeed()
    {
        float vx = entity_->vel.x, vy = entity_->vel.y, vz = entity_->vel.z;
        return sqrtf(vx*vx + vy*vy + vz*vz);
    }

    /**
     * @brief Sets movement speed while preserving velocity direction.
     * @param speed New speed magnitude.
     */
    inline void setSpeed(float speed)
    {
        float current = getSpeed();
        if (current > 0.0f) {
            float scale = speed / current;
            entity_->vel.x *= scale;
            entity_->vel.y *= scale;
            entity_->vel.z *= scale;
        }
    }

    /**
     * @brief Adds a delta to movement speed while preserving direction.
     * @param delta Signed speed delta.
     */
    inline void changeSpeed(float delta)
    {
        setSpeed(getSpeed() + delta);
    }
    /// @}

    /** @name Movement And Collision */
    /// @{
    /**
     * @brief Integrates position from velocity.
     * @param timeslice Time step in milliseconds.
     */
    inline void move(int timeslice)
    {
        entity_->o.x += entity_->vel.x * timeslice / 1000.0f;
        entity_->o.y += entity_->vel.y * timeslice / 1000.0f;
        entity_->o.z += entity_->vel.z * timeslice / 1000.0f;
        return;
    }

    /**
     * @brief Tries movement and applies it only if no collision occurs.
     * @param timeslice Time step in milliseconds.
     * @param ent Receives colliding entity when collision type is entity.
     * @return Collision code from the CS_COLLISION_* enum.
     */
    inline int checkMove(int timeslice, Entity **ent)
    {
        float newx = entity_->o.x + entity_->vel.x * timeslice / 1000.0f;
        float newy = entity_->o.y + entity_->vel.y * timeslice / 1000.0f;
        float newz = entity_->o.z + entity_->vel.z * timeslice / 1000.0f;
        int result = checkCollision(newx, newy, newz, ent);
        if (result == 0) {
            entity_->o.x = newx; entity_->o.y = newy; entity_->o.z = newz;
        }
        return result;
    }

    /** @brief Applies a positional offset in world units. */
    inline void move(float x, float y, float z)
    {
        entity_->o.x += x;
        entity_->o.y += y;
        entity_->o.z += z;
        return;
    }

    /** @brief Applies a positional offset vector in world units. */
    inline void move(Vector pos)
    {
        move(pos.x, pos.y, pos.z);
        return;
    }

    /**
     * @brief Tries movement by offset vector while checking collisions.
     * @param x X movement offset.
     * @param y Y movement offset.
     * @param z Z movement offset.
     * @param ent Receives colliding entity when collision type is entity.
     * @return Collision code from the CS_COLLISION_* enum.
     */
    int checkMove(float x, float y, float z, Entity **ent = NULL);
    /**
     * @brief Tries movement by offset vector while checking collisions.
     * @param pos Position delta vector.
     * @param ent Receives colliding entity when collision type is entity.
     * @return Collision code from the CS_COLLISION_* enum.
     */
    int checkMove(Vector pos, Entity **ent = NULL);
    /**
     * @brief Tests collision at a world position.
     * @param x World X coordinate.
     * @param y World Y coordinate.
     * @param z World Z coordinate.
     * @param ent Receives colliding entity when collision type is entity.
     * @return Collision code from the CS_COLLISION_* enum.
     */
    int checkCollision(float x, float y, float z, Entity **ent = NULL);
    /**
     * @brief Tests collision at a world position.
     * @param pos World position.
     * @param ent Receives colliding entity when collision type is entity.
     * @return Collision code from the CS_COLLISION_* enum.
     */
    int checkCollision(Vector pos, Entity **ent = NULL);
    /**
     * @brief Tests collision with static map geometry.
     * @return True if map geometry intersects this entity at the target position.
     */
    bool checkMapCollision(float x, float y, float z);
    /**
     * @brief Tests collision with static map geometry.
     * @return True if map geometry intersects this entity at the target position.
     */
    bool checkMapCollision(Vector pos);
    /**
     * @brief Finds an entity that collides with this entity at a target position.
     * @return Pointer to the colliding entity, or NULL if none is found.
     */
    Entity *checkEntityCollision(float x, float y, float z);
    /**
     * @brief Finds an entity that collides with this entity at a target position.
     * @return Pointer to the colliding entity, or NULL if none is found.
     */
    Entity *checkEntityCollision(Vector pos);
    /// @}

    /**
     * @brief Called when this entity receives damage.
     * @param damage Damage amount.
     * @param attacker Entity that caused the hit.
     * @param velocity Hit impulse direction and magnitude.
     * @param attack_type Engine attack type identifier.
     * @param info1 Additional attack-specific metadata.
     */
    virtual void onHit(int damage, Entity *attacker, Vector &velocity, int attack_type, float info1);
    /**
     * @brief Called when a collision is detected.
     * @param collision_type Collision code from the CS_COLLISION_* enum.
     * @param other_entity Other entity involved in the collision, if any.
     */
    virtual void onCollision(int collision_type, Entity *other_entity);
    /**
     * @brief Called when a collision impact is resolved.
     * @param collision_type Collision code from the CS_COLLISION_* enum.
     * @param other_entity Other entity involved in the impact, if any.
     */
    virtual void onImpact(int collision_type, Entity *other_entity);

    /** @name Local-Space Rotation */
    /// @{
    /**
     * @brief Rotates orientation around local X (right) axis.
     * @param degrees Rotation amount in degrees.
     */
    inline void rotateX(float degrees)
    {
        float yaw_rad   = entity_->yaw   * M_PI / 180.0f;
        float pitch_rad = entity_->pitch * M_PI / 180.0f;
        float roll_rad  = entity_->roll  * M_PI / 180.0f;
        Vector fwd(yaw_rad, pitch_rad);
        Vector up(sinf(yaw_rad)*sinf(pitch_rad), -cosf(yaw_rad)*sinf(pitch_rad), cosf(pitch_rad));
        up.rotate(cosf(roll_rad), sinf(roll_rad), fwd);
        Vector right; right.cross(fwd, up);
        float a = degrees * M_PI / 180.0f;
        fwd.rotate(cosf(a), sinf(a), right);
        up.rotate(cosf(a), sinf(a), right);
        setOrientationFromBasis(fwd, up);
    }

    /**
     * @brief Rotates orientation around local Y (forward) axis.
     * @param degrees Rotation amount in degrees.
     */
    inline void rotateY(float degrees)
    {
        float yaw_rad   = entity_->yaw   * M_PI / 180.0f;
        float pitch_rad = entity_->pitch * M_PI / 180.0f;
        float roll_rad  = entity_->roll  * M_PI / 180.0f;
        Vector fwd(yaw_rad, pitch_rad);
        Vector up(sinf(yaw_rad)*sinf(pitch_rad), -cosf(yaw_rad)*sinf(pitch_rad), cosf(pitch_rad));
        up.rotate(cosf(roll_rad), sinf(roll_rad), fwd);
        float a = degrees * M_PI / 180.0f;
        up.rotate(cosf(a), sinf(a), fwd);
        setOrientationFromBasis(fwd, up);
    }

    /**
     * @brief Rotates orientation around local Z (up) axis.
     * @param degrees Rotation amount in degrees.
     */
    inline void rotateZ(float degrees)
    {
        float yaw_rad   = entity_->yaw   * M_PI / 180.0f;
        float pitch_rad = entity_->pitch * M_PI / 180.0f;
        float roll_rad  = entity_->roll  * M_PI / 180.0f;
        Vector fwd(yaw_rad, pitch_rad);
        Vector up(sinf(yaw_rad)*sinf(pitch_rad), -cosf(yaw_rad)*sinf(pitch_rad), cosf(pitch_rad));
        up.rotate(cosf(roll_rad), sinf(roll_rad), fwd);
        float a = degrees * M_PI / 180.0f;
        fwd.rotate(cosf(a), sinf(a), up);
        setOrientationFromBasis(fwd, up);
    }

    /**
     * @brief Rotates orientation around all local axes.
     * @param xdeg Rotation around local X axis in degrees.
     * @param ydeg Rotation around local Y axis in degrees.
     * @param zdeg Rotation around local Z axis in degrees.
     */
    inline void rotate(float xdeg, float ydeg, float zdeg)
    {
        float yaw_rad   = entity_->yaw   * M_PI / 180.0f;
        float pitch_rad = entity_->pitch * M_PI / 180.0f;
        float roll_rad  = entity_->roll  * M_PI / 180.0f;
        Vector fwd(yaw_rad, pitch_rad);
        Vector up(sinf(yaw_rad)*sinf(pitch_rad), -cosf(yaw_rad)*sinf(pitch_rad), cosf(pitch_rad));
        up.rotate(cosf(roll_rad), sinf(roll_rad), fwd);
        Vector right; right.cross(fwd, up);
        if (xdeg != 0.0f) {
            float a = xdeg * M_PI / 180.0f;
            fwd.rotate(cosf(a), sinf(a), right);
            up.rotate(cosf(a), sinf(a), right);
            right.cross(fwd, up);
        }
        if (ydeg != 0.0f) {
            float a = ydeg * M_PI / 180.0f;
            up.rotate(cosf(a), sinf(a), fwd);
        }
        if (zdeg != 0.0f) {
            float a = zdeg * M_PI / 180.0f;
            fwd.rotate(cosf(a), sinf(a), up);
        }
        setOrientationFromBasis(fwd, up);
    }

    /** @brief Rotates orientation by a vector interpreted as X, Y, and Z axis degrees. */
    inline void rotate(Vector rotation)
    {
        rotate(rotation.x, rotation.y, rotation.z);
    }
    /// @}

    // These methods attempts to rotate the entity around the X, Y, and Z axes in local
    // space by a specified number of degrees, only rotating if it does not result in a
    // collision. It returns CS_COLLISION_NONE, CS_COLLISION_MAP, or CS_COLLISION_ENTITY
    // depending on the type of collision that would occur.
    //int checkRotate(Vector rotation, Entity **ent = NULL);
    //int checkRotate(float x, float y, float z, Entity **ent = NULL);

    // These set the entity's angular velocity around the yaw, pitch, and roll axes
    // in local space. Speed is measured in degrees per second.
    //void setYawVelocity(float vyaw);
    //void setPitchVelocity(float vpitch);
    //void setRollVelocity(float vroll);
    //float getYawVelocity();
    //float getPitchVelocity();
    //float getRollVelocity();
    //void setAngularVelocity(Vector vangular);
    //Vector *getAngularVelocity();

    // Set and the entity's collision type.
    // This determines how the entity collides with other entities and the map.
    //void setCollideNone();
    //void setCollideSphere(float radius);
    //void setCollideEllipse(...);
    //void setCollideBox(...);
    //void setCollideCylinder(...);

    // Get the entity's collision type, one of CS_COLLIDE_NONE,
    // CS_COLLIDE_SPHERE, CS_COLLIDE_ELLIPSE, CS_COLLIDE_BOX, or
    // CS_COLLIDE_CYLINDER
    //int getCollideType();

    // Multiply the entities colliosion bounds by the specified amount and also
    // scale the model when rendering if applicable.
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
private:
    // Reconstruct yaw, pitch, and roll from a forward direction vector and an up vector.
    // Both vectors should form an orthonormal pair (they are normalized internally).
    inline void setOrientationFromBasis(Vector fwd, Vector up)
    {
        fwd.normalize();
        up.normalize();
        float new_yaw_rad   = atan2f(-fwd.x, fwd.y);
        float clamped_z     = fwd.z < -1.0f ? -1.0f : fwd.z > 1.0f ? 1.0f : fwd.z;
        float new_pitch_rad = asinf(clamped_z);
        entity_->yaw   = new_yaw_rad   * 180.0f / M_PI;
        entity_->pitch = new_pitch_rad * 180.0f / M_PI;
        // Zero-roll up vector for the new yaw/pitch
        Vector up_noroll(
             sinf(new_yaw_rad) * sinf(new_pitch_rad),
            -cosf(new_yaw_rad) * sinf(new_pitch_rad),
             cosf(new_pitch_rad)
        );
        // Roll = signed angle from up_noroll to up, measured around fwd
        Vector cross_vec; cross_vec.cross(up_noroll, up);
        entity_->roll = atan2f(cross_vec.dot(fwd), up_noroll.dot(up)) * 180.0f / M_PI;
    }
    
protected:
    entity_struct *entity_;
    char *model_name_;  // TODO: Deprecated: use model_ instead
    //entity_struct *entity_;
    // Eventual Member Variables to replace entity_struct fields
    int entity_id_;
    int entity_type_;
    int collide_type_;
    //Vector position_; // x, y, z
    //Vector velocity_; // x, y, z
    //Vector orientation_; // yaw, pitch, roll
    Vector angular_velocity_; // yaw, pitch, roll
    Model *model_;
    Entity *parent_entity_;
    Entity **sub_entities_;
    int sub_entity_count_;
};

#endif // ENTITY_H_INCLUDED
