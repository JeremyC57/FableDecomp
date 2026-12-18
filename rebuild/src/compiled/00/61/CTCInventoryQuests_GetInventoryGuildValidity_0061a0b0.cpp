// CTCInventoryQuests::GetInventoryGuildValidity() -- the quests screen's override: forwards to NInventory::CTCInventoryBase::GetInventoryGuildValidity (0x005BDC77), compiled as a tail call
// Leaf: ?GetInventoryGuildValidity@CTCInventoryQuests@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0061A0B0, 5 bytes (`jmp rel32` to 0x005BDC77). Virtual slot 49 of the CTCInventoryQuests vtable 0x012585B4; the base body
//   0x005BDC77 is slot 49 of the CTCInventoryBase vtables (rebuild/include/engine/NInventory_CTCInventoryBase.h slot list).
// Names (PLAN6 producer P3): Ego_r.pdb / FableWin.pdb ?GetInventoryGuildValidity@CTCInventoryQuests@@UAE_NXZ; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_005bdc77.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_OPENPC
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCInventoryQuests.h"

bool CTCInventoryQuests::GetInventoryGuildValidity()
{
    return NInventory::CTCInventoryBase::GetInventoryGuildValidity();
}
