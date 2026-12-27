// CBossDef::Alloc() -- the factory of the definition class
// Leaf: ?Alloc@CBossDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0D4C, 22 bytes, compiled for size: operator new 0x00BFEA1A, then a jump to the constructor 0x004DE8C2.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Class table: 0x0124185C (RTTI .?AVCBossDef@@).
// Constructor, destructor 0x004E0D7E and deleting destructor 0x004E0D62 are the compiler's own; their rows are this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CBossDef.h"

CDefClassBase* FABLE_FASTCALL CBossDef::Alloc()
{
    return new CBossDef;
}
