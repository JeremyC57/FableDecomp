// CHitLocationsDef::~CHitLocationsDef() -- the compiler-generated destructor: release HitLocations (+0x28), the STLport vector<long>, then the inline base chain down to
//   CDefPointeeBase (its vftable store is the only one left) and the out-of-line ~CResource 0x009FC550 as the tail jump
// Leaf: ??1CHitLocationsDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00453BC4, thiscall; size-optimised def TU (`pop ecx` after free).
// Identity: its only caller is the scalar deleting destructor 0x00453BA8 in slot 0 of vtable 0x01232CB4, RTTI .?AVCHitLocationsDef@@ :
//   CSubDefClassBase : CDefClassBase : CDefPointeeBase : CResource; FableWin.pdb ??1CHitLocationsDef@@UAE@XZ.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), ??_7CDefPointeeBase@@6B@ (the inline ~CDefPointeeBase's vftable store),
//   CResource::~CResource 0x009FC550.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CHitLocationsDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes, F519-3: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable of its own); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCHitLocationsDef(CHitLocationsDef* def)
{
    def->CHitLocationsDef::~CHitLocationsDef();
}
