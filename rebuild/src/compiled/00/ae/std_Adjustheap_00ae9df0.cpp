// 00ae9df0 std::_Adjust_heap
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Spellings unified: own ??$_Adjust_heap@U?$pair@HU?$CCountedPointer@UCNavConnectorNode@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@UCKeyPairCompareLess@2@@FableHeap_00ae9df0@@YIXPAU?$pair@HU?$CCountedPointer@UCNavConnectorNode@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@@0@HHU10@UCKeyPairCompareLess@0@@Z -> ??$_Adjust_heap@U?$pair@HV?$CCountedPointer@UCNavConnectorNode@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@UCKeyPairCompareLess@2@@FableHeap_00ae9df0@@YIXPAU?$pair@HV?$CCountedPointer@UCNavConnectorNode@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@@0@HHU10@UCKeyPairCompareLess@0@@Z; 00ae98e0: ??4?$pair@HU?$CCountedPointer@UCNavConnectorNode@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@QAEAAU01@ABU01@@Z -> ??4?$pair@HV?$CCountedPointer@UCNavConnectorNode@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@QAEAAU01@ABU01@@Z; 00ae9b00: ??$_Push_heap@U?$pair@HU?$CCountedPointer@UCNavConnectorNode@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@UCKeyPairCompareLess@2@@FableHeap_00ae9df0@@YIXPAU?$pair@HU?$CCountedPointer@UCNavConnectorNode@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@@0@HHU10@UCKeyPairCompareLess@0@@Z -> ??$_Push_heap@U?$pair@HV?$CCountedPointer@UCNavConnectorNode@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@UCKeyPairCompareLess@2@@FableHeap_00ae9df0@@YIXPAU?$pair@HV?$CCountedPointer@UCNavConnectorNode@FableHeap_00ae9df0@@@FableHeap_00ae9df0@@@0@HHU10@UCKeyPairCompareLess@0@@Z
// Layout: 12-byte keyed counted pointer; count+0, callback+4, Data+8; oracle signed key comparison.
// (HEAD stand-in, retired below.)
// PLAN5 round 22 (agent B, kit P4B_R22B): the FableHeap_<addr> local pair / CCountedPointer / comparator models are retired. The
//   row is the STLport 4.6 _heap.c __adjust_heap by explicit instantiation (FABLE_RETAIL_STLP_DECAL_HEAP body; /Gr makes it __fastcall)
//   on the shared stlport std::pair, engine/CCountedPointer.h and engine/CVectorMap.h CKeyPairCompareLess. Its own spelling is the
//   ??$__adjust_heap one the TU's __pop_heap row binds; leaf COMDAT equal to HEAD under the __push_heap and pair operator= pairs; the
//   emitted pair operator= copy is comdat-identical to the landed operator= row of the same element type.
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
namespace NParticleEngine { class CParticleEmitter; }
template void std::__adjust_heap(std::pair<long,CCountedPointer<NParticleEngine::CParticleEmitter> >*,int,int,std::pair<long,CCountedPointer<NParticleEngine::CParticleEmitter> >,CKeyPairCompareLess<long,CCountedPointer<NParticleEngine::CParticleEmitter> >);
