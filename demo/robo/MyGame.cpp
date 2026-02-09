#include "MyGame.h"
#include <stdio.h>
#include "Robot.h"

int frame_count = 0;

MyGame::MyGame()
{
    countdown = INTERVAL_COUNT;
}


MyGame::~MyGame()
{
}


void MyGame::updateEntities(int curtime)
{
    countdown -= curtime;
    if (countdown <= 0) {
        printf("Countdown reached!\n");
        Robot *robot = new Robot();
        robot->loadModel("mapmodel/nobiax/gaz_tank");
        //robot->loadModel("mapmodel/obj_sphere");
        robot->setPosition(512,512,540);
        if (addEntity(robot) == 0) {
            printf("Added robot entity.\n");
        }
        countdown = INTERVAL_COUNT; // Reset the countdown
    }
    Game::updateEntities(curtime);
    frame_count++;
}


