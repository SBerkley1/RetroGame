#ifndef DOOR_INTERACTION_RESULT_H
#define DOOR_INTERACTION_RESULT_H

enum class DoorInteractionResult {
    noDoorFound,
    doorOpened,
    lockedDoorOpened,
    lockedDoorNeedsKey
};

#endif // DOOR_INTERACTION_RESULT_H