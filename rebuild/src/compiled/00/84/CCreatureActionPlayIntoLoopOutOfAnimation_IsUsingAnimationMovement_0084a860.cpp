// Leaf: ?IsUsingAnimationMovement@CCreatureAction_PlayIntoLoopOutOfAnimation@@UBE_NXZ
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/CCreatureAction_PlayIntoLoopOutOfAnimation.h (opt-ins FABLE_RETAIL_BASE_OBJECT FABLE_RETAIL_CCREATUREACTIONBASE); the member is defined on the real class as the header declares it (NF533-1), the PDB
//   spelling ?IsUsingAnimationMovement@CCreatureAction_PlayIntoLoopOutOfAnimation@@UBE_NXZ.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureAction_PlayIntoLoopOutOfAnimation.h"

bool CCreatureAction_PlayIntoLoopOutOfAnimation::IsUsingAnimationMovement() const { return UseAnimationMovement; }
