#if !defined(WORLD_H_INCLUDED)
#define WORLD_H_INCLUDED

/** @brief World-level runtime wrapper for map and environment systems. */
class World
{
public:
    /** @brief Constructs a world wrapper instance. */
    World();
    /** @brief Destroys the world wrapper instance. */
    virtual ~World();

    /** @brief Initializes world resources and runtime state. */
    void initialize();
    //void setCameraPosition(vec pos);
    //void setCameraOrientation(vec orient);
    //void setCamera(vec pos, vec orient);
    //void changeCameraPosition(float x, float y, float z);
    //void changeCameraOrientation(float yaw, float pitch, float roll);

    //setSkybox(char *skyname);

    //virtual void processKey(val);
    //virtual void processMouse(val);
protected:

};

#endif // WORLD_H_INCLUDED
