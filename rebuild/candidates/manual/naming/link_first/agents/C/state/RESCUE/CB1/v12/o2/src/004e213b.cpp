// CVillageDef::Alloc() -- the factory of the definition class
// Leaf: ?Alloc@CVillageDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E213B, 22 bytes, compiled for size: operator new 0x00BFEA1A, then a jump to the constructor 0x004DFF04.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Class table: 0x01241DDC (RTTI .?AVCVillageDef@@).
// Constructor, destructor 0x004E2170 and deleting destructor 0x004E2154 are the compiler's own; their rows are this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CVILLAGEDEF_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CVillageTaskBase.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CVillageDef.h"

CDefClassBase* FABLE_FASTCALL CVillageDef::Alloc()
{
    return new CVillageDef;
}
