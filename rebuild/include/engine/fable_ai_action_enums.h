#ifndef FABLE_AI_ACTION_ENUMS_H
#define FABLE_AI_ACTION_ENUMS_H
// Exact original Ego_r enum records and native action arguments.
#include "engine/EMovementType.h"
enum EAIActionReturn { AI_ACTION_NULL=0,AI_ACTION_TERMINATE_PROCESS=1,AI_ACTION_FINISHED=2,AI_ACTION_FAILED=3,AI_ACTION_IN_PROGRESS=4 };
enum EAIActionRepeat { ACTION_REPEAT_UNTIL_FINISHED=1,ACTION_REPEAT_CALLBACK=2 };
#endif
