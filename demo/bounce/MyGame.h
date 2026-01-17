#if !defined(MYGAME_H_INCLUDED)
#define MYGAME_H_INCLUDED

//#include <vector.h>
#include "Game.h"
#include "Entity.h"

#define INTERVAL_COUNT  5000
#define MAX_BALLS       100

class MyGame : public Game
{
public:
    MyGame();
    virtual ~MyGame();

    virtual void update(int curtime);

protected:
    int countdown;
    int ballcount;
};

#endif // MYGAME_H_INCLUDED
