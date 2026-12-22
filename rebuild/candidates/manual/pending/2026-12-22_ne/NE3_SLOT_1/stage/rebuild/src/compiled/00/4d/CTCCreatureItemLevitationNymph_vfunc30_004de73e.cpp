// CTCCreatureItemLevitationNymph::GetMaxNumItems() const -- 3
// Leaf: ?GetMaxNumItems@CTCCreatureItemLevitationNymph@@MBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE73E, thiscall.
// Identity: slot 30 of the class's retail RTTI vftable 0x012415F4; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
// Model: the class has no shared header; the base is the shared one, the class declares only the member this row defines.
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureItemLevitationBase.h"
#pragma optimize("s", on)                         // the TU is size-optimised (push/pop for the constant)
class CTCCreatureItemLevitationNymph : public CTCCreatureItemLevitationBase {
protected:
    virtual long GetMaxNumItems() const;   // slot 30
};

long CTCCreatureItemLevitationNymph::GetMaxNumItems() const
{
    return 3;
}
