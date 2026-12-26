// CAnimComponentFlags::Clone() const -- a fresh component from the virtual Alloc, then Flags copied
// Leaf: ?Clone@CAnimComponentFlags@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DB1D0, thiscall; slot 5 of the class table 0x01255850.
// Name: Ego_r.pdb and FableWin.pdb. The row was a free function with a made-up name.
// Callee: Alloc, slot 4, through the class table.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentFlags.h"

CAnimComponentBase* CAnimComponentFlags::Clone() const
{
    CAnimComponentFlags* component = (CAnimComponentFlags*)Alloc();
    component->Flags = Flags;
    return component;
}
