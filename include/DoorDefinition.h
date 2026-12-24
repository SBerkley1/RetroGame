#ifndef DOOR_DEFINITION_H
#define DOOR_DEFINITION_H

#include "DoorState.h"

struct DoorDefinition {
    int row;
    int column;
    DoorState state;
};



#endif // DOOR_DEFINITION_H