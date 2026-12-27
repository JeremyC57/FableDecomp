// CFireheartMinigameDef::Alloc() -- the factory of the definition class
// Leaf: ?Alloc@CFireheartMinigameDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D982F, 22 bytes, compiled for size: operator new 0x00BFEA1A, then a jump to the constructor 0x004D6638.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Class table: 0x0123E584 (RTTI .?AVCFireheartMinigameDef@@).
// Constructor, destructor 0x004D9861 and deleting destructor 0x004D9845 are the compiler's own; their rows are this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CFIREHEARTMINIGAMEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CFIREHEARTMINIGAMEDEF_TYPED
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CFireheartMinigameDef.h"

CDefClassBase* FABLE_FASTCALL CFireheartMinigameDef::Alloc()
{
    return new CFireheartMinigameDef;
}
