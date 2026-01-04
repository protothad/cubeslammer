#include "MyGame.h"
#include <stdio.h>


MyGame::MyGame()
{
    countdown = INTERVAL_COUNT;
}


MyGame::~MyGame()
{
}


void MyGame::updateGame(int curtime)
{
    countdown -= curtime;
    if (countdown <= 0) {
        printf("Countdown reached!\n");
        // Do some sort of customization here
        countdown = INTERVAL_COUNT; // Reset the countdown
    }
}

