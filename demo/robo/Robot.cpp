#include <iostream>
#include <random>
#include <cmath>
#include "MyGame.h"
#include "Robot.h"
#include "Scrap.h"


Robot::Robot()
{
    initialize();
    xspeed = ((float) (rand() % MAX_SPEED) + 5.0) * ((rand()%2)*2-1.0);
    yspeed = ((float) (rand() % MAX_SPEED) + 5.0) * ((rand()%2)*2-1.0);
    setXVelocity(xspeed);
    setYVelocity(yspeed);
    setOrientationFromVector();

    //setBounds(4.0f, 2.0f, 12.0f);
    setBounds(4.0f, 4.0f, 6.0f);
    alive = true;
    trigger = rand() % 1000 + 500; // Random initial countdown
    entity_type_ = ENTITY_ROBOT;
}

Robot::~Robot()
{
}

void Robot::update(int curtime)
{
    //printf("TDP: in Robot update\n");
    if (!alive) return;
    if (!trigger) {
        xspeed = ((float) (rand() % MAX_SPEED) + 5.0) * ((rand()%2)*2-1.0);
        yspeed = ((float) (rand() % MAX_SPEED) + 5.0) * ((rand()%2)*2-1.0);
        setXVelocity(xspeed);
        setYVelocity(yspeed);
        setOrientationFromVector();
        trigger = rand() % 1000 + 500; // Reset the countdown
    }
    else {
        setXVelocity(xspeed);
        setYVelocity(yspeed);
    }
    trigger--;
    Entity *entity = checkEntityCollision(getX(), getY(), getZ()-1.0f);
    if (entity && entity->getEntityType() == ENTITY_SCRAP) {
        printf("TDP: Robot collided with scrap in update!\n");
        entity->setEntityType(-1);
    }
    FpsEntity::update(curtime);
}

void Robot::onHit(int damage, Entity *attacker, Vector &velocity, int attack_type, float info1)
{
    Scrap *scrap;
    printf("TDP: Entity onHit damage=%d attacker=%p velocity=(%f, %f, %f) attack_type=%d info1=%f\n",
           damage, attacker, velocity.x, velocity.y, velocity.z, attack_type, info1);
    for (int i=0; i<3; i++) {
        printf("TDP: Creating scrap %d\n", i);
        scrap = new Scrap();
        scrap->setPosition(getX()+2.1f*(i-1), getY()+2.1f*(i-1), getZ()+2.1f*(i+1));
        scrap->setXVelocity(getXVelocity() + ((float) (rand() % 25) - 50.0f));
        scrap->setYVelocity(getYVelocity() + ((float) (rand() % 25) - 50.0f));
        scrap->setZVelocity(100.0f);
        scrap->setOrientationFromVector();
        printf("TDP: scrap velocity=(%f, %f, %f)\n", scrap->getXVelocity(), scrap->getYVelocity(), scrap->getZVelocity());
        printf("TDP: scrap orientation=(%f, %f, %f)\n", scrap->getYaw(), scrap->getPitch(), scrap->getRoll());
        printf("TDP: scrap position=(%f, %f, %f)\n", scrap->getX(), scrap->getY(), scrap->getZ());
        Game::addEntity(scrap);
    }
    scrap = new Scrap();
    Game::replaceEntity(this, scrap);
    scrap->setZVelocity(40.0f);
    scrap->setZ(scrap->getZ() + 4.0f);
    scrap->setOrientationFromVector();

    //alive = false;
}



void Robot::onCollision(int collision_type, Entity *other_entity)
{
    //printf("TDP: Robot onCollision type=%d other_entity=%p\n", collision_type, other_entity);
    if (other_entity && other_entity->getEntityType() == ENTITY_SCRAP) {
        printf("TDP: Robot collided with scrap!\n");
        other_entity->setEntityType(-1);
    }
}

