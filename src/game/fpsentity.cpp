#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "gamecore.h"
#include "FpsEntity.h"
#include "Game.h"


// TODO: Move this to a more appropriate shared location
void moveplayer(physent *pl, int moveres, bool local);


FpsEntity::FpsEntity()
{
    printf("TDP: FpsEntity constructor\n");
    //entity_ = (entity_struct *) new dynent;
}


FpsEntity::~FpsEntity  ()
{
    //delete dEnt;
    //if (model_name_) free(model_name_);
}


void FpsEntity::update(int timeslice)
{
    ((dynent *)entity_)->newpos = ((dynent *)entity_)->o;
    //printf("TDP: vel = %f, %f, %f\n", ((dynent *)entity_)->vel.x, ((dynent *)entity_)->vel.y, ((dynent *)entity_)->vel.z);
    //if (entity_->state!=CS_ALIVE) 
    moveplayer((dynent *)entity_, 10, true);
}



