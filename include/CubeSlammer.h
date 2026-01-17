#if !defined(CUBESLAMMER_H_INCLUDED)
#define CUBESLAMMER_H_INCLUDED

#include "World.h"
#include "Game.h"
#include "Entity.h"
#include "Model.h"

#define ABSOLUTE_X          0
#define ABSOLUTE_Y          0
#define ABSOLUTE_Z          0
#define ABSOLUTE_YAW        0
#define ABSOLUTE_PITCH      0
#define ABSOLUTE_ROLL       0
#define ABSOLUTE_POSITION   0
#define ABSOLUTE_DIRECTION  0
#define RELATIVE__X      (1<<0)
#define RELATIVE__Y      (1<<1)
#define RELATIVE__Z      (1<<2)
#define RELATIVE_YAW     (1<<3)
#define RELATIVE_PITCH   (1<<4)
#define RELATIVE_ROLL    (1<<5)
#define RELATIVE_POSITION (RELATIVE__X | RELATIVE__Y | RELATIVE__Z)
#define RELATIVE_DIRECTION (RELATIVE_YAW | RELATIVE_PITCH | RELATIVE_ROLL)
#define MASK_X           (1<<0)
#define MASK_Y           (1<<1)
#define MASK_Z           (1<<2)
#define MASK_YAW         (1<<3)
#define MASK_PITCH       (1<<4)
#define MASK_ROLL        (1<<5)
#define MASK_POSITION  (MASK_X | MASK_Y | MASK_Z)
#define MASK_DIRECTION (MASK_YAW | MASK_PITCH | MASK_ROLL)

#endif // CUBESLAMMER_H_INCLUDED

