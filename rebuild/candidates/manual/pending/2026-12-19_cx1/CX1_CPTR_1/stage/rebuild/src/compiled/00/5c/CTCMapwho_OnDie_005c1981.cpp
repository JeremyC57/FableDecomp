// CCountedPointer<std::vector<CCharString> >::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded; the vector's destructor is called out of line, then operator delete
// Leaf: ?DeleteData@?$CCountedPointer@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@@SIXPAX@Z
#pragma optimize("s",on)
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C1981, 21 bytes, a static __fastcall member (data in ecx), plain `ret`. Callees: the
//   std::vector<CCharString> destructor 0x00414EA0 (out of line in this size-optimised TU), operator delete 0x00BFE9BC.
// Names (CX1, link-first group 1): Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@@SIXPAX@Z;
//   its one reference is the store in that instantiation's Reset 0x005C1E91, which already binds this spelling.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<std::vector<CCharString> >::DeleteData(void*);
