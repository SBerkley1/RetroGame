#ifndef DOOR_DEFINITION_H
#define DOOR_DEFINITION_H

#include "DoorState.h"

struct DoorDefinition {
    int row;        // row of vector
    int column;     // column of vector
    DoorState state;
};



#endif // DOOR_DEFINITION_H