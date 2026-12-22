// CTCActionUseBuyOrSteal::OnActionUse(CThing& user) -- empty override
// Leaf: ?OnActionUse@CTCActionUseBuyOrSteal@@UAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0072A610, thiscall.
// Identity: slot 28 of the class's retail RTTI vftable 0x0126679C; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
// Model: the class has no shared header; the base is the shared one, the class declares only the member this row defines.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#include "engine/CTCActionUseBase.h"
class CTCActionUseBuyOrSteal : public CTCActionUseBase {
public:
    virtual void OnActionUse(CThing& user);   // slot 28
};

void CTCActionUseBuyOrSteal::OnActionUse(CThing&)
{
}
