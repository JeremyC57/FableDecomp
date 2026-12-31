// std::__uninitialized_copy(pair<EPSCType, CComponentInstance>* first, pair<EPSCType, CComponentInstance>* last, pair<EPSCType, CComponentInstance>* result, const __false_type&) -- copy-construct the particle-system component map entries of [first, last) into raw storage at result and return the end of the copies
// Leaf: ??$__uninitialized_copy@PAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@std@@PAU12@@std@@YIPAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@0@PAU10@00ABU__false_type@0@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Block->Info are the header CCountedPointer's (same offsets); the local CCountBlock (= CCPPointerInfo) members unchanged are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF6920, 94 bytes, __fastcall (first ecx, last edx; result and the empty tag on the
//   stack, `ret 8`).
// Callers: the vector<pair<EPSCType, CComponentInstance> > grow/insert paths at 0x00AF74BA, 0x00AF7528, 0x00AF7611 and
//   0x00AF7668 (the Components map of NParticleEngine::CParticleSystem; the fill twin is landed 0x00AF6980).
// Element: std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance> (0x18 bytes): first +0;
//   CComponentInstance (vtable 0x0129F478) +4 = {vptr, CCountedPointer<CPSCBase> Component +4 (Data, Block -> RefCount +0),
//   bool Enabled +0xc, unsigned long InstanceName +0x10}.
// Label: catalog "CopyElements_6DwordStruct" is descriptive.
// Shape: STLport 4.6 __uninitialized_copy verbatim, the placement new keeping its null test; the element copy is the
//   implicit pair / CComponentInstance copy constructors (one vtable store, hoisted into edx) over the counted pointer's
//   user copy constructor (`if (Block) ++Block->RefCount`).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CCountedPointer.h"
#include "engine/CPSCBase.h"
#include "engine/CComponentInstance.h"
#include "stlport/fable_containers.h"

typedef std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance> CComponentPair;
template CComponentPair* __fastcall std::__uninitialized_copy(CComponentPair*, CComponentPair*, CComponentPair*, const std::__false_type&);
