// CAIStateGroup_OpinionReactionRoot::HideUpdate() -- the update handler of the Behaviours table's hide reaction: does nothing, returns false
// Leaf: ?HideUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00982DF0, 3 bytes: xor al,al ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?HideUpdate@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ (private bool, thiscall); its address is in the
//   Behaviours table (dynamic initializer row 0x01221D20).
// Model: engine/CAIStateGroup_OpinionReactionRoot.h, the polymorphic _WIFEUPDATE branch, with the add-only nested opt-in
//   FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_BEHAVIOURHANDLERS (agent BEH2) declaring the handler.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_BEHAVIOURHANDLERS
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"
bool CAIStateGroup_OpinionReactionRoot::HideUpdate()
{
    return false;
}