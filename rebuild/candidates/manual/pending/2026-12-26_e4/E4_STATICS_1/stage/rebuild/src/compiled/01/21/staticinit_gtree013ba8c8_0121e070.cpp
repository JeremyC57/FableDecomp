// `dynamic initializer for 'CCreatureActionBase::RegisteredActions'' (0x013BA8C8) -- builds the empty STLport map (header node from malloc); registers the exit destructor 0x012292E0 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121E070, 60 bytes.
// Name: Ego_r.pdb creature_action_base.obj and FableWin.pdb have `dynamic initializer for 'CCreatureActionBase::RegisteredActions''; second source: the landed 0x006F5C10 StatRegisterClass fills it (kit E4_STATICS_1).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_REGISTEREDACTIONS
#include "engine/CCreatureActionBase.h"

std::map<EActionRegisteredType, CCountedPointer<CCreatureActionBase> > CCreatureActionBase::RegisteredActions;   // 0x013BA8C8
