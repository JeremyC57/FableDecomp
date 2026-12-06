// CThing::SerialiseGameState(CPersistContext&) -- the base CThing has no game state of its own to serialise: returns true.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CD1A0, 5 bytes (`mov al,1 ; ret 4`). CThing vftable 0x01239ABC slot 3.
// Name: Ego_r.pdb + FableWin.pdb ?SerialiseGameState@CThing@@UAE_NAAVCPersistContext@@@Z (public virtual), declared by the shared
// engine/CThing.h FABLE_RETAIL_CTHING_ORIGINAL_VTABLE model (agent BEH14 port: the row-local QAE stand-in CThing taking `int` is gone).
// Leaf: ?SerialiseGameState@CThing@@UAE_NAAVCPersistContext@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#include "fable_string.h"
#include "engine/CThing.h"

bool CThing::SerialiseGameState(CPersistContext&)
{
    return true;
}
