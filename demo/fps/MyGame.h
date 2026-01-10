#if !defined(MYGAME_H_INCLUDED)
#define MYGAME_H_INCLUDED

//#include <vector.h>
#include "Game.h"
#include "Entity.h"

#define INTERVAL_COUNT  20000

class MyGame : public Game
{
public:
    MyGame();
    virtual ~MyGame();

    virtual void updateGame(int curtime);

protected:
    int countdown;
    //std::vector<Entity> myEntities;
};

#endif // MYGAME_H_INCLUDED
