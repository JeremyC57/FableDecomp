// CCountedPointer<NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData>::Reset(NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@@QAEXPAVCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B23240, oracle length 103 bytes, thiscall `ret 4`.
// Name (LF6 link-first, 2026-12-19): Ego_r.pdb 0x00AE4560 + FableWin.pdb 0x02F60740 ?Reset@?$CCountedPointer@VCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@@QAEXPAVCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@Z; the
//   retail callers bind 0x00B23240 under it (link probe wrong binding: they bound the pick-any copy in 0x00B22670). Was a local count-block stand-in.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h Reset (the default body), pick-any like every other instance of the
//   template, as the landed 0x00695A00 / 0x00618660. FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter DeleteData
//   (0x00B231E0, this kit) an external; T is engine/CPSCSplineBase.h's nested CSplineRandomOffsetData.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CPSCSplineBase.h"
template void CCountedPointer<NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData>::Reset(NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData* data);
