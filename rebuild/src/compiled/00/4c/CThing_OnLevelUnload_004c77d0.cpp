// CThing::OnLevelUnload() -- mark the thing as unloading with its level, forbid adding components, tell every live component the level
// is unloading (CTCBase::OnLevelUnload, vftable slot 15, +0x3C; components marked ToBeRemoved skipped), then permit adding again.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C77D0, 67 bytes. CThing vftable 0x01239ABC slot 43.
// Name: Ego_r.pdb + FableWin.pdb ?OnLevelUnload@CThing@@UAEXXZ (public virtual), declared by the shared engine/CThing.h
// FABLE_RETAIL_CTHING_ORIGINAL_VTABLE model; the component virtual is engine/CTCBase.h's ?OnLevelUnload@CTCBase@@UAEXXZ (slot 15).
// Agent BEH14 port: the row-local CThing / CTCBase / pair models (and the QAE stand-in spelling) are gone.
// Shape: LevelIsUnloading (bit 4) and AddingTCsPermitted (bit 6) of the +0x93 byte merge into one `and 0BFh ; or 10h` store; the restore
// after the loop is `or byte ptr [..],40h`; Components begin +0x44 / end +0x48, the end pointer re-read after every call.
// Leaf: ?OnLevelUnload@CThing@@UAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_SERIALISE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#include "fable_string.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"

void CThing::OnLevelUnload()
{
    LevelIsUnloading = true;
    AddingTCsPermitted = false;
    for (CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >::iterator it = Components.begin();
         it != Components.end(); ++it) {
        CTCBase* tc = it->second;
        if (!tc->IsToBeRemoved())
            tc->OnLevelUnload();
    }
    AddingTCsPermitted = true;
}
