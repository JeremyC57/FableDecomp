#define FABLE_ACTION_ROW "0092e7e0"
#include "../tests/creature_action_GetInBed_lifetime.h"
// The row compiles the whole unit 0x0092DA20, whose other functions need the engine; the bodies under test are the ones it includes:
#include "engine/CCreatureAction_GetInBed_copy.inl"
