// CTCActivationReceptorBase::GetInterfaceType() const -- the component's interface type: 101 (0x65), shared by every activation receptor
// Leaf: ?GetInterfaceType@CTCActivationReceptorBase@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE643, 4 bytes (`push 65h; pop eax; ret`).
// Identity: slot 21 of the retail RTTI vftables of CTCActivationReceptorBase 0x01271F7C and of all four subclasses: CreatureGenerator 0x012413EC, Door 0x0124146C,
//   Relay 0x012414EC, Chest 0x01242084. None of them overrides it. Ego_r.pdb, FableWin.pdb and Ego_d.pdb name GetInterfaceType for this class and for no receptor
//   subclass. Was CTCActivationReceptorCreatureGenerator::GetInterfaceType, a guess from one table.
// The enumerators of ETCInterfaceType are not in the name sets, so the value is written as a cast.
#pragma optimize("s", on)                                    // the TU is size-optimised (push/pop for the constant), as landed
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_CTOR_DTOR
#include "engine/CTCActivationReceptorBase.h"

ETCInterfaceType CTCActivationReceptorBase::GetInterfaceType() const
{
    return (ETCInterfaceType)0x65;
}
