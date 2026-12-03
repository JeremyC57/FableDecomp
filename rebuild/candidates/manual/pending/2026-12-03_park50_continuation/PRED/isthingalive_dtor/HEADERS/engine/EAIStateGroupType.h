#ifndef FABLE_ENGINE_EAISTATEGROUPTYPE_H
#define FABLE_ENGINE_EAISTATEGROUPTYPE_H
// EAIStateGroupType enumerators (Ego_d.pdb LF_ENUM; CScriptThing::GetCurrentStateGroupType 0x004AAA90 returns 0 on a null thing;
// GuardChatter 0x00DA71E0 compares 1 and 2). engine/fable_nscript_forward.h forward-declares the enum (MS extension); this
// completes it.
#include "engine/fable_nscript_forward.h"
#if defined(_MSC_VER)
enum EAIStateGroupType { AI_STATE_NONE=0, AI_STATE_FIGHTING=1, AI_STATE_FOLLOWING=2, AI_STATE_MISC=3 };
#else
// GNU: fable_nscript_forward.h defines an empty EAIStateGroupType; give the enumerators as typed constants.
const EAIStateGroupType AI_STATE_NONE = EAIStateGroupType(0);
const EAIStateGroupType AI_STATE_FIGHTING = EAIStateGroupType(1);
const EAIStateGroupType AI_STATE_FOLLOWING = EAIStateGroupType(2);
const EAIStateGroupType AI_STATE_MISC = EAIStateGroupType(3);
#endif
#endif // FABLE_ENGINE_EAISTATEGROUPTYPE_H
