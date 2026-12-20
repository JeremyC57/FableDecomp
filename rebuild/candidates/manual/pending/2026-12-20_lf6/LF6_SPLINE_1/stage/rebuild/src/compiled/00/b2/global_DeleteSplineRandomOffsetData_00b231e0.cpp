// CCountedPointer<NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData>::DeleteData(void* data) -- the count block's per-type deleter: destroys the offset record (its four CArray buffers) and frees it
// Leaf: ?DeleteData@?$CCountedPointer@VCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B231E0, oracle length 82 bytes, static __fastcall (pointer in ecx).
// Retail bytes:  push esi ; mov esi,ecx ; test esi,esi ; je R ; free [esi+3Ch], [esi+30h], [esi+18h], [esi+4] (each null-checked) ;
//   push esi ; call operator delete ; add esp,4 ; R: pop esi ; ret
// Name (LF6 link-first, 2026-12-19): Ego_r.pdb 0x00AE4540 + FableWin.pdb 0x02F609F0 ?DeleteData@?$CCountedPointer@VCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@@SIXPAX@Z;
//   CCountedPointer<NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData>::Reset 0x00B23240 stores 0x00B231E0 as the count block's delete function. Was a free stand-in over a local record model.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`), pick-any like every
//   other instance of the template; T is engine/CPSCSplineBase.h's nested CSplineRandomOffsetData (SERIAL_PASS29: the implicit destructor
//   runs the two CCardinalSplines' and two CArrays' destructors), with the smallest include set that completes it.
#define FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CPSCSplineBase.h"
template void CCountedPointer<NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData>::DeleteData(void* data);
