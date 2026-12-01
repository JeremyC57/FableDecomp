// CKrakenDef::~CKrakenDef() -- release TentacleDefIndex (+0x6C), the STLport vector<long>, then the inline base chain down to
//   CDefPointeeBase (its vftable store is the only one left) and the out-of-line ~CResource 0x009FC550 as the tail jump
// Leaf: ??1CKrakenDef@@UAE@XZ
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E13DF, thiscall; size-optimised def TU (`pop ecx` after free).
// Identity: its only caller is the scalar deleting destructor 0x004E13C3 in slot 0 of vtable 0x01241B2C, RTTI .?AVCKrakenDef@@ :
//   CSubDefClassBase : CDefClassBase : CDefPointeeBase : CResource; Ego_r.pdb / FableWin.pdb ??1CKrakenDef@@UAE@XZ.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), ??_7CDefPointeeBase@@6B@ (the inline ~CDefPointeeBase's vftable store),
//   CResource::~CResource 0x009FC550.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CKrakenDef.h"

CKrakenDef::~CKrakenDef()
{
}
