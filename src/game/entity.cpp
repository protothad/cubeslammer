#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "gamecore.h"
#include "Entity.h"
#include "Game.h"

Entity::Entity()
{
    entity = new dynent;
}


Entity::~Entity()
{
    delete entity;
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
        rendermodel(modelName, ANIM_MAPMODEL|ANIM_LOOP, o, 0, 0, 0, MDL_CULL_VFC | MDL_CULL_DIST | MDL_CULL_OCCLUDED, entity);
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
}


bool Entity::move(float xpos, float ypos, float zpos)
{
    x += xpos; y += ypos; z += zpos;
    return true;
}


