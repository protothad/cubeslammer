#include <iostream>
#include <random>
#include <cmath>
#include "MyGame.h"
#include "Scrap.h"


Scrap::Scrap()
{
    initialize();
    //loadModel("mapmodel/obj_sphere");
    loadModel("mapmodel/scrap");
    setBounds(1.0f, 1.0f, 2.0f);
    entity_type_ = ENTITY_SCRAP;
}

Scrap::~Scrap()
{
}

void Scrap::update(int curtime)
{
    //printf("TDP: in Scrap update\n");

    if (getZVelocity() != 0.0f) {
        changePitch(300.0f * curtime / 1000.0f);
    }
    FpsEntity::update(curtime);
}

