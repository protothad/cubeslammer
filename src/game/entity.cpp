#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "gamecore.h"
#include "Entity.h"
#include "Game.h"

extern vector<Entity *> cs_game_entities;

Entity::Entity()
{
    printf("TDP: Entity constructor\n");
    model_name_ = NULL;
    entity_ = (entity_struct *) new dynent;
    printf("TDP: entity type=%d radius=%f eye=%f above eye=%f\n", entity_->type, entity_->radius, entity_->eyeheight, entity_->aboveeye);
}


Entity::~Entity()
{
    delete dEnt;
    if (model_name_) free(model_name_);
}


void Entity::update(int timeslice)
{
    printf("TDP: Entity update with timeslice %d\n", timeslice);
}


void Entity::render()
{
    if (model_name_) {
        vec *o = (vec *) &entity_->o;
        rendermodel(model_name_, ANIM_MAPMODEL|ANIM_LOOP, *o, 0, 0, 0,
             MDL_CULL_VFC | MDL_CULL_DIST | MDL_CULL_OCCLUDED, dEnt);
    }
}


bool Entity::loadModel(const char *modelname)
{
    preloadmodel(modelname);
    model_name_ = strdup(modelname);

    return (model_name_ != NULL);
}

int Entity::checkMove(float xpos, float ypos, float zpos, Entity **ent)
{
    float newx = entity_->o.x + xpos;
    float newy = entity_->o.y + ypos;
    float newz = entity_->o.z + zpos;
    int result = checkCollision(newx, newy, newz, ent);
    if (result == 0) {
        entity_->o.x = newx; entity_->o.y = newy; entity_->o.z = newz;
    }
    return result;
}

int Entity::checkMove(Vector pos, Entity **ent)
{
    return checkMove(pos.x, pos.y, pos.z, ent);
}

int Entity::checkCollision(float x, float y, float z, Entity **ent)
{
    int result = 0;
    if (checkMapCollision(x, y, z))
        result = 1;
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
        dynent *other_ball =  (dynent *) cs_game_entities[k]->entity_;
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
