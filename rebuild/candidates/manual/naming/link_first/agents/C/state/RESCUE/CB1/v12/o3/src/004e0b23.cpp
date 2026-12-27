// CTCGatherPointRadialArea::CTCGatherPointRadialArea(CThing&) -- the component of a thing
// Leaf: ??0CTCGatherPointRadialArea@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0B23, 24 bytes, `ret 4`, compiled for size. Class table: 0x012422E4 (RTTI .?AVCTCGatherPointRadialArea@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCGatherPointBase::CTCGatherPointBase 0x004E0AAB. The deleting destructor is the compiler's own; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCGatherPointRadialArea.h"

CTCGatherPointRadialArea::CTCGatherPointRadialArea(CThing& thing)
    : CTCGatherPointBase(thing)
{
}
