// CPlayerInventoryDef::CPlayerInventoryDef() -- the base, three slot tables of six zeros, six flags of false and the first selected slot 0
// Leaf: ??0CPlayerInventoryDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00459AF3, 96 bytes, thiscall, plain `ret`, returns this.
// Name: Ego_r.pdb and FableWin.pdb. The class table 0x01235274 (RTTI .?AVCPlayerInventoryDef@@) that it stores proves the class.
// Callees: CParentDefClassBase() 0x00430370; vector<long>(int, int) 0x00453659, STLport's constructor from a range, which two int arguments select (three times);
//   vector<bool>(size, value) 0x00451583.
// Shape: the four empty allocators and the `false` share one byte of the frame. VC7.1 does this when it sees that 0x00451583 does not use its allocator, so that
//   constructor is visible in the shared header; the copy in this object is equal to 0x00451583.
// Model: the shared engine/CPlayerInventoryDef.h; the class table has the 25 slots of Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_RANGE_CTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26
#define FABLE_RETAIL_VERTEX_BLOCK_BOOL_FILL_PASS30
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CPlayerInventoryDef.h"

CPlayerInventoryDef::CPlayerInventoryDef()
    : Slot(6, 0), MaxInSlot(6, 0), InitialAmount(6, 0), IsUsable(6, false), InitialSelectedSlot(0)
{
}
