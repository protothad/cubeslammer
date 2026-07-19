#include "MyGame.h"
#include "Ball.h"
#include <stdio.h>

int frame_count = 0;

MyGame::MyGame()
{
    countdown = INTERVAL_COUNT;
    ballcount = 0;
}


MyGame::~MyGame()
{
}


void MyGame::update(int curtime)
{
    if (ballcount < MAX_BALLS) {
        countdown -= curtime;
        if (countdown <= 0) {
            printf("Countdown reached!\n");
            Ball *ball = new Ball();
            ball->loadModel("mapmodel/obj_sphere");
            ball->setPosition(512,512,508);
            if (addEntity(ball) == 0) {
                ballcount++;
                ball->ball_id = ballcount;
            }
            countdown = INTERVAL_COUNT; // Reset the countdown
        }
    }
    Game::update(curtime);
    frame_count++;
}
