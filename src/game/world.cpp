#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "World.h"
#include "gamecore.h"

World *world_obj = NULL;

World::World()
{
}

World::~World()
{
}

void World::initialize()
{
    world_obj = this;
}


