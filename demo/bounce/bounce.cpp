#include <iostream>
#include "CubeSlammer.h"
#include "MyGame.h"

using namespace std;


int main(int argc, char **argv)
{
    MyGame game = MyGame();

    game.initialize(&game, argc, argv);
    game.setCameraPosition(50,512,700);
    game.setCameraDirection(270,-45,0);
    
    cout << "Starting game" << endl;

    game.start();

    return 0;
}

