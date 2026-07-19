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
        //robot->loadModel("mapmodel/nobiax/gaz_tank");
        switch (frame_count % 6) {
            case 0:
                robot->loadModel("mapmodel/pawn");
                break;
            case 1:
                robot->loadModel("mapmodel/rook");
                break;
            case 2:
                robot->loadModel("mapmodel/bishop");
                break;
            case 3:
                robot->loadModel("mapmodel/knight");
                break;
            case 4:
                robot->loadModel("mapmodel/queen");
                break;
            case 5:
                robot->loadModel("mapmodel/king");
                break;
        }
        robot->setPosition(512,512,540);
        if (addEntity(robot) == 0) {
            printf("Added robot entity.\n");
        }
        countdown = INTERVAL_COUNT; // Reset the countdown
    }
    Game::updateEntities(curtime);
    frame_count++;
}


