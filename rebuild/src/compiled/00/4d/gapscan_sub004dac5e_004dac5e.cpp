// CTCActionUseKickChicken::IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess() const -- true
// Leaf: ?IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess@CTCActionUseKickChicken@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DAC5E, thiscall.
// Identity: slot 31 of the class's retail RTTI vftable 0x0123F80C; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
// Model: the class has no shared header; the base is the shared one, the class declares only the member this row defines.
// Size mode: 0x004DAC5E is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#include "engine/CTCActionUseBase.h"
class CTCActionUseKickChicken : public CTCActionUseBase {
public:
    virtual bool IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess() const;   // slot 31
};

bool CTCActionUseKickChicken::IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess() const
{
    return true;
}
