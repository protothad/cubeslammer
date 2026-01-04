#if !defined(MYGAME_H_INCLUDED)
#define MYGAME_H_INCLUDED

#include "Game.h"

#define INTERVAL_COUNT  20000

class MyGame : public Game
{
public:
    MyGame();
    virtual ~MyGame();

    virtual void updateGame(int curtime);

protected:
    int countdown;
};

#endif // MYGAME_H_INCLUDED
