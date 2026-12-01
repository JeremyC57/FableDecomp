// CVillagePeopleDef::~CVillagePeopleDef() -- the compiler-generated destructor: release GuardRespawnQuantity (+0xB4) and GuardRespawnType (+0xA8), the two STLport vector<long> members, then the inline base chain down to
//   CDefPointeeBase (its vftable store is the only one left) and the out-of-line ~CResource 0x009FC550 as the tail jump
// Leaf: ??1CVillagePeopleDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00453B15, thiscall; size-optimised def TU (`pop ecx` after free).
// Identity: its only caller is the scalar deleting destructor 0x00453AF9 in slot 0 of vtable 0x01232C4C, RTTI .?AVCVillagePeopleDef@@ :
//   CSubDefClassBase : CDefClassBase : CDefPointeeBase : CResource; Ego_r.pdb / FableWin.pdb ??1CVillagePeopleDef@@UAE@XZ.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), ??_7CDefPointeeBase@@6B@ (the inline ~CDefPointeeBase's vftable store),
//   CResource::~CResource 0x009FC550.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CREATE_VILLAGER_PASS27
#include "fable_string.h"
#include "engine/CVillagePeopleDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes, F519-3: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable of its own); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCVillagePeopleDef(CVillagePeopleDef* def)
{
    def->CVillagePeopleDef::~CVillagePeopleDef();
}
