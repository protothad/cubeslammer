#if !defined(ENTITY_H_INCLUDED)
#define ENTITY_H_INCLUDED

#include "Geometry.h"
#include "Model.h"

#define dEnt ((dynent *) entity_)

class Entity
{
public:
    Entity();
    //Entity(... params ...);
    virtual ~Entity();

    virtual void initialize();
    virtual void update(int timeslice);
    virtual void render();
    
    bool loadModel(const char *modelname); // deprecate?
    //Model *loadModel(char *modelname);
    //bool attachModel(Model *model);
    //Model *getModel();

    //Entity *getSubEntity(int index);
    //int *getSubEntityCount();
    //int addSubEntity(Entity *subent);
    //Entity *getParentEntity();

    // This returns a pointer to the entity_struct used by the underlying Tesseract engine.
    // It will likely become deprecated as functionality moves into the Entity class itself.
    inline void *getDynent() { return entity_; }

    inline void setID(int id) { entity_id_ = id; }
    inline int getID() { return entity_id_; }

    inline void setEntityType(int type) { entity_type_ = type; }
    inline int getEntityType() { return entity_type_; }

    inline void setBounds(float radius, float eyeheight, float aboveeye)
    {
        entity_->radius = radius;
        entity_->eyeheight = eyeheight;
        entity_->aboveeye = aboveeye;
    }

    inline Vector *getPosition()
    {
        return (Vector *) &entity_->o;
    }

    inline Vector *getVelocity()
    {
        return (Vector *) &entity_->vel;
    }

    //Vector *getOrientation();

    inline float getX()
    {
        return entity_->o.x;
    }

    inline float getY()
    {
        return entity_->o.y;
    }

    inline float getZ()
    {
        return entity_->o.z;
    }

    inline float getPitch()
    {
        return entity_->pitch;
    }

    inline float getYaw()
    {
        return entity_->yaw;
    }

    inline float getRoll()
    {
        return entity_->roll;
    }

    inline void setX(float x)
    {
        entity_->o.x = x;
    }

    inline void setY(float y)
    {
        entity_->o.y = y;
    }

    inline void setZ(float z)
    {
        entity_->o.z = z;
    }

    inline void setPitch(float pitch)
    {
        entity_->pitch = pitch;
    }

    inline void setYaw(float yaw)
    {
        entity_->yaw = yaw;
    }

    inline void setRoll(float roll)
    {
        entity_->roll = roll;
    }

    inline void changePitch(float change)
    {
        entity_->pitch += change;
    }

    inline void changeYaw(float change)
    {
        entity_->yaw += change;
    }

    inline void changeRoll(float change)
    {
        entity_->roll += change;
    }

    inline void setPosition(float xpos, float ypos, float zpos)
    {
        entity_->o = Vector(xpos, ypos, zpos);
    }

    inline void setPosition(Vector pos)
    {
        entity_->o = pos;
    }

    inline void setOrientation(float yaw, float pitch, float roll)
    {
        entity_->yaw   = yaw;
        entity_->pitch = pitch;
        entity_->roll  = roll;
    }

    inline void setOrientation(Vector orientation)
    {
        entity_->yaw   = orientation.yaw;
        entity_->pitch = orientation.pitch;
        entity_->roll  = orientation.roll;
    }

    inline void setOrientationFromVector(Vector direction){
        entity_->yaw   = atan2f(-direction.x, direction.y) * 180.0f / M_PI;
        entity_->pitch = asinf(direction.z / sqrtf(direction.x*direction.x + direction.y*direction.y + direction.z*direction.z)) * 180.0f / M_PI;
        entity_->roll  = 0.0f;
    }

    inline void setOrientationFromVector()
    {
        setOrientationFromVector(Vector(entity_->vel.x, entity_->vel.y, entity_->vel.z));
    }

    inline void changeOrientation(Vector rotation)
    {
        changeOrientation(rotation.yaw, rotation.pitch, rotation.roll);
    }

    inline void changeOrientation(float yaw, float pitch, float roll)
    {
        entity_->yaw   += yaw;
        entity_->pitch += pitch;
        entity_->roll  += roll;
    }

    inline void lookAt(Vector target) {
        Vector direction = Vector(target).sub(entity_->o);
        setOrientationFromVector(direction);
    }

    inline void lookAt(float x, float y, float z) {
        lookAt(Vector(x, y, z));
    }

    inline void setVelocity(Vector velocity)
    {
        entity_->vel = velocity;
    }

    inline void setVelocity(float xvel, float yvel, float zvel)
    {
        entity_->vel = Vector(xvel, yvel, zvel);
    }

    inline void setXVelocity(float xvel)
    {
        entity_->vel.x = xvel;
    }
    inline void setYVelocity(float yvel)
    {
        entity_->vel.y = yvel;
    }
    inline void setZVelocity(float zvel) 
    {
        entity_->vel.z = zvel;
    }

    inline float getXVelocity()
    {
        return entity_->vel.x;
    }

    inline float getYVelocity()
    {
        return entity_->vel.y;
    }

    inline float getZVelocity()
    {
        return entity_->vel.z;
    }

    // Get the speed of the entity, which is the magnitude of the velocity vector.
    inline float getSpeed()
    {
        float vx = entity_->vel.x, vy = entity_->vel.y, vz = entity_->vel.z;
        return sqrtf(vx*vx + vy*vy + vz*vz);
    }

    // Set the speed while maintaining direction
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

    // Increment or decrement speed while maintaining direction
    inline void changeSpeed(float delta)
    {
        setSpeed(getSpeed() + delta);
    }

    inline void move(int timeslice)
    {
        entity_->o.x += entity_->vel.x * timeslice / 1000.0f;
        entity_->o.y += entity_->vel.y * timeslice / 1000.0f;
        entity_->o.z += entity_->vel.z * timeslice / 1000.0f;
        return;
    }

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

    inline void move(float x, float y, float z)
    {
        entity_->o.x += x;
        entity_->o.y += y;
        entity_->o.z += z;
        return;
    }

    inline void move(Vector pos)
    {
        move(pos.x, pos.y, pos.z);
        return;
    }

    int checkMove(float x, float y, float z, Entity **ent = NULL);
    int checkMove(Vector pos, Entity **ent = NULL);
    int checkCollision(float x, float y, float z, Entity **ent = NULL);
    int checkCollision(Vector pos, Entity **ent = NULL);
    bool checkMapCollision(float x, float y, float z);
    bool checkMapCollision(Vector pos);
    Entity *checkEntityCollision(float x, float y, float z);
    Entity *checkEntityCollision(Vector pos);

    virtual void onHit(int damage, Entity *attacker, Vector &velocity, int attack_type, float info1);
    virtual void onCollision(int collision_type, Entity *other_entity);
    virtual void onImpact(int collision_type, Entity *other_entity);

    // These methods rotate the entity's orientation by a specified number of degrees
    // around the X, Y, and Z axes in local space. The velocity vector is unchanged.
    // Local axes: X = right, Y = forward, Z = up.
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

    inline void rotate(Vector rotation)
    {
        rotate(rotation.x, rotation.y, rotation.z);
    }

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
    char *model_name_;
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
