#if !defined(WORLD_H_INCLUDED)
#define WORLD_H_INCLUDED

class World
{
public:
    World();
    virtual ~World();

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
