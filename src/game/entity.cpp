#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "gamecore.h"
#include "Entity.h"
#include "Game.h"

Entity::Entity()
{
    dynEntity = new dynent;
}


Entity::~Entity()
{
    delete dynEntity;
    if (modelName) free(modelName);
}


void Entity::update(int curtime)
{
}


void Entity::render()
{
    if (modelName) {
        //printf("TDP: rendering %s\n", modelName);
        vec o(x, y, z);
        rendermodel(modelName, ANIM_MAPMODEL|ANIM_LOOP, o, 0, 0, 0, MDL_CULL_VFC | MDL_CULL_DIST | MDL_CULL_OCCLUDED, dynEntity);
    }

}


bool Entity::loadModel(char *modelname)
{
    preloadmodel(modelname);
    modelName = strdup(modelname);

    return (modelName != NULL);
}


void Entity::setPosition(float xpos, float ypos, float zpos)
{
    x = xpos; y = ypos; z = zpos;
    dynEntity->o = vec(x,y,z);
}


void Entity::setPosition(Vector pos)
{
}


bool Entity::move(float xpos, float ypos, float zpos)
{
    vec dir(xpos, ypos, zpos);
    if (collide(dynEntity, dir)) {
        return false;
    }
    else {
        x += xpos; y += ypos; z += zpos;
        dynEntity->o = vec(x,y,z);
        return true;
    }
}


int Entity::checkMove(Vector move, Entity **ent)
{
    return 0;
}

int Entity::checkCollision(float x, float y, float z, Entity **ent)
{
    return 0;
}

int Entity::checkCollision(Vector pos, Entity **ent)
{
    return 0;
}

