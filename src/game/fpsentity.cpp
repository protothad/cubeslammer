#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "gamecore.h"
#include "FpsEntity.h"
#include "Game.h"


// TODO: Move this to a more appropriate shared location
bool moveplayer(physent *pl, int moveres, bool local);


FpsEntity::FpsEntity()
{
    printf("TDP: FpsEntity constructor\n");
    collided_ = false;
}


FpsEntity::~FpsEntity  ()
{
}


void FpsEntity::initialize()
{
    gameent_ = (gameent_struct *) new gameent;
    entity_ = (entity_struct *) gameent_;
    entity_->backref = this;
}


void FpsEntity::update(int timeslice)
{
    ((dynent *)entity_)->newpos = ((dynent *)entity_)->o;
    physent *ent = NULL;
    //printf("TDP: vel = %f, %f, %f\n", ((dynent *)entity_)->vel.x, ((dynent *)entity_)->vel.y, ((dynent *)entity_)->vel.z);
    bool collided = !moveplayer((dynent *)entity_, 10, true, timeslice, &ent);
    Entity *other_entity = (Entity *) (ent ? ent->backref : NULL);
    if (collided) {
        onCollision(other_entity ? CS_COLLISION_ENTITY : CS_COLLISION_MAP, other_entity);
        if (other_entity) {
            other_entity->onImpact(CS_COLLISION_ENTITY, this);
        }
    }
    else if (other_entity)
    {
        onCollision(CS_COLLISION_AVOID, other_entity);
        other_entity->onImpact(CS_COLLISION_AVOID, this);
    }
}

void FpsEntity::onHit(int damage, Entity *attacker, Vector &velocity, int attack_type, float info1)
{
    // Default implementation does nothing
}
