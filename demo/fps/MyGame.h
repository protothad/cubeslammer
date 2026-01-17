#if !defined(MYGAME_H_INCLUDED)
#define MYGAME_H_INCLUDED

#include "FpsGame.h"

#define INTERVAL_COUNT  20000

class MyGame : public FpsGame
{
public:
    MyGame();
    virtual ~MyGame();

protected:
    int countdown;
};

#endif // MYGAME_H_INCLUDED
