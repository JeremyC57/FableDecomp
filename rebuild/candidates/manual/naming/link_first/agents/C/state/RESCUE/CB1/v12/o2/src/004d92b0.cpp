// CCarriedReadableDef::Alloc() -- the factory of the definition class
// Leaf: ?Alloc@CCarriedReadableDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D92B0, 22 bytes, compiled for size: operator new 0x00BFEA1A, then a jump to the constructor 0x004D5ECA.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Class table: 0x0123DB94 (RTTI .?AVCCarriedReadableDef@@).
// Constructor and deleting destructor 0x004D92C6 (with the destructor expanded) are the compiler's own; their rows are this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARRIEDREADABLEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCARRIEDREADABLEDEF_TYPED
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#pragma optimize("s", on)
#include "engine/CCarriedReadableDef.h"

CDefClassBase* FABLE_FASTCALL CCarriedReadableDef::Alloc()
{
    return new CCarriedReadableDef;
}
