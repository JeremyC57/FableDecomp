// CTCDoor::OnCreate() -- seed Opening and Closing from CurrentOpen and clear LastCreatureFoundWF
// Leaf: ?OnCreate@CTCDoor@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00730580, length 17 bytes.
// Identity: CTCDoor vtable 0x01266DE4 slot 4 (rtti-vtables-full: this address in that one slot only), the CTCBase::OnCreate override;
// Ego_r.pdb / FableWin.pdb ?OnCreate@CTCDoor@@UAEXXZ.
// Shape (HP31, 2026-11-30): the retail polymorphic class (FABLE_RETAIL_CTCDOOR, CTCBase base) with the HP31 override declarations;
// engine/CTCDoor.h (PDB): CurrentOpen +0x10, Opening +0x12, Closing +0x13, LastCreatureFoundWF +0x14.
// One byte load reused for both stores, then the immediate zero store; no callees.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCDOOR
#define FABLE_RETAIL_CTCDOOR_HP31_DECLS
#include "engine/CTCDoor.h"

void CTCDoor::OnCreate()
{
    Opening = CurrentOpen;
    Closing = CurrentOpen;
    LastCreatureFoundWF = 0;
}
