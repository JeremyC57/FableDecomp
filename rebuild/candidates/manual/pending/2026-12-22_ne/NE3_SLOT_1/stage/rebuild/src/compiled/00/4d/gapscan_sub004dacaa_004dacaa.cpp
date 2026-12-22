// CTCCarriedActionUseLamp::IsUsableWhileThingPerformingAction() const -- true
// Leaf: ?IsUsableWhileThingPerformingAction@CTCCarriedActionUseLamp@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DACAA, thiscall.
// Identity: slot 30 of the class's retail RTTI vftable 0x0123F91C; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
// Model: the class has no shared header; the base is the shared one, the class declares only the member this row defines.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#include "engine/CTCCarriedActionUseBase.h"
class CTCCarriedActionUseLamp : public CTCCarriedActionUseBase {
public:
    virtual bool IsUsableWhileThingPerformingAction() const;   // slot 30
};

bool CTCCarriedActionUseLamp::IsUsableWhileThingPerformingAction() const
{
    return true;
}
