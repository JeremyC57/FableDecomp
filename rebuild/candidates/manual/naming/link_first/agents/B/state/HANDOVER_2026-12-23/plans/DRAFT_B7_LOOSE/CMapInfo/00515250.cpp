// std::__destroy_aux<CMapInfo*>(CMapInfo* first, CMapInfo* last, const __false_type&) -- run the inlined ~CMapInfo over [first, last)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00515250, length 101 bytes (padded to 112).
// Leaf: ??$__destroy_aux@PAVCMapInfo@@@std@@YIXPAVCMapInfo@@0ABU__false_type@0@@Z
// Label: the catalog "_Destroy_range<std::allocator<CMapInfo>>" is right about the element: the stride is 0x48 and the
// destroyed members sit exactly where Ego_r.pdb puts CMapInfo's (72 bytes): SerialiseScript +0x2c, LevelScriptName +0x1c,
// LevelName +0x18 (three ~CCharString @ 0x0099EAE0) and PMap +0x10 (CCountedPointer<CMap>: object, count block).
// Convention: __fastcall (a /Gr TU) -- first in ecx, last in edx, the tag by reference on the stack (`ret 4`).
// Callees: CCharString::~CCharString @ 0x0099EAE0, operator delete @ 0x00BFE9BC (count block).
// Shape: the implicit CMapInfo destructor is inlined: members in reverse order, the counted pointer releases through
// its block (decrement, at zero call the block's destroy function with the object in ecx, delete the block) and then
// nulls both words. VC strength-reduces the element to `esi = &first->PMap.Block` (stepped with edi).
// Name: STLport 4.6 _construct.h, as the landed callers 0x00519800 and 0x0051A350 bind it. Form: explicit instantiation of the shared header's body.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CMapInfo.h"
#include "stlport/fable_containers.h"
template void __fastcall std::__destroy_aux(CMapInfo*, CMapInfo*, const std::__false_type&);
