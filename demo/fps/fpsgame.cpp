#include <iostream>
#include "CubeSlammer.h"
#include "MyGame.h"

using namespace std;


int main(int argc, char **argv)
{
    MyGame game = MyGame();

    game.initializeGame();

    cout << "Starting game" << endl;

    game.start(argc, argv);

    return 0;
}

