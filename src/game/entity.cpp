#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "gamecore.h"
#include "Entity.h"
#include "Game.h"

#define dEnt ((dynent *) dyn_entity_)
extern vector<Entity *> cs_game_entities;

Entity::Entity()
{
    dyn_entity_ = new dynent;
}


Entity::~Entity()
{
    delete dEnt;
    if (model_name_) free(model_name_);
}


void Entity::update(int curtime)
{
}


void Entity::render()
{
    if (model_name_) {
        //printf("TDP: rendering %s\n", model_name_);
        vec o(x_, y_, z_);
        rendermodel(model_name_, ANIM_MAPMODEL|ANIM_LOOP, o, 0, 0, 0,
             MDL_CULL_VFC | MDL_CULL_DIST | MDL_CULL_OCCLUDED, dEnt);
    }
}


bool Entity::loadModel(const char *modelname)
{
    preloadmodel(modelname);
    model_name_ = strdup(modelname);

    return (model_name_ != NULL);
}

float Entity::getX()
{
    return dEnt->o.x;
}

float Entity::getY()
{
    return dEnt->o.y;
}

float Entity::getZ()
{
    return dEnt->o.z;
}

float Entity::getPitch()
{
    return dEnt->pitch;
}

float Entity::getYaw()
{
    return dEnt->yaw;
}

float Entity::getRoll()
{
    return dEnt->roll;
}

void Entity::setX(float x)
{
    dEnt->o.x = x;
}

void Entity::setY(float y)
{
    dEnt->o.y = y;
}

void Entity::setZ(float z)
{
    dEnt->o.z = z;
}

void Entity::setPitch(float pitch)
{
    dEnt->pitch = pitch;
}

void Entity::setYaw(float yaw)
{
    dEnt->yaw = yaw;
}

void Entity::setRoll(float roll)
{
    dEnt->roll = roll;
}

void Entity::setPosition(float xpos, float ypos, float zpos)
{
    x_ = xpos; y_ = ypos; z_ = zpos;
    dEnt->o = vec(x_,y_,z_);
}

void Entity::setPosition(Vector pos)
{
    x_ = pos.x; y_ = pos.y; z_ = pos.z;
    dEnt->o = vec(x_,y_,z_);
}

void Entity::setPosDir(Vector pos, Vector dir)
{
    setPosition(pos);
    setDirection(dir);
}

void Entity::setDirection(float yaw, float pitch, float roll)
{
    dEnt->yaw = yaw;
    dEnt->pitch = pitch;
    dEnt->roll = roll;
}

void Entity::setDirection(Vector dir)
{
    dEnt->yaw = dir.x;
    dEnt->pitch = dir.y;
    dEnt->roll = dir.z;
}

void Entity::move(float x, float y, float z)
{
    x_ += x; y_ += y; z_ += z;
    dEnt->o = vec(x_,y_,z_);
    return;
}

void Entity::move(Vector pos)
{
    move(pos.x, pos.y, pos.z);
    return;
}

int Entity::checkMove(float xpos, float ypos, float zpos, Entity **ent)
{
    float newx = x_ + xpos;
    float newy = y_ + ypos;
    float newz = z_ + zpos;
    int result = checkCollision(newx, newy, newz, ent);
    if (result == 0) {
        x_ = newx; y_ = newy; z_ = newz;
        dEnt->o = vec(x_,y_,z_);
    }
    return result;
}

int Entity::checkMove(Vector pos, Entity **ent)
{
    return checkMove(pos.x, pos.y, pos.z, ent);
}

int Entity::checkCollision(float x, float y, float z, Entity **ent)
{
    int result = checkMapCollision(x, y, z);
    Entity *found = checkEntityCollision(x, y, z);
    if (ent) *ent = found;
    if ((found != NULL))
        result |= 2;  //  TDP TODO: define macro for this
    return result;
}

int Entity::checkCollision(Vector pos, Entity **ent)
{
    return checkCollision(pos.x, pos.y, pos.z, ent);
}

bool Entity::checkMapCollision(float x, float y, float z)
{
    return collide(dEnt, vec(x, y, z));
}

bool Entity::checkMapCollision(Vector pos)
{
    return checkMapCollision(pos.x, pos.y, pos.z);
}

Entity *Entity::checkEntityCollision(float x, float y, float z)
{
    int len = cs_game_entities.length();
    // TDP ugly brute force loop for now to test the basic approach
    for (int k=0; k<len; k++) {
        dynent *other_ball =  (dynent *) cs_game_entities[k]->dyn_entity_;
        if ((other_ball != dEnt) && entity_collide(dEnt, vec(x,y,z), other_ball)) {
            //printf("TDP: Entity collision with entity %d\n", k);
            return cs_game_entities[k];
        }
    }
    
    return NULL;
}

Entity *Entity::checkEntityCollision(Vector pos)
{
    return checkEntityCollision(pos.x, pos.y, pos.z);
}
