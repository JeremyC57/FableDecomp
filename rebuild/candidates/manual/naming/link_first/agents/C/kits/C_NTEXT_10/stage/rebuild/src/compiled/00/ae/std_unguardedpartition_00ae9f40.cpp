// std::__unguarded_partition(pair* first, pair* last, pair pivot, CKeyPairCompareLess comp) -- (pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> >) Hoare partition around the pivot's key: swap out-of-place pairs inward and return the split point
// Leaf: ??$__unguarded_partition@PAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@U12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@std@@YIPAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE9F40, 103 bytes, `__fastcall` (first in ecx, last in edx; the 12-byte pivot and the empty comparator on the stack, `ret 10h`), returns first in eax.
// Identity (proven): std::__unguarded_partition<pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> >*, pair<...>, CKeyPairCompareLess<...> > (STLport 4.6 _algo.c; the PDB builds are Dinkumware); evidence: its only caller is the introsort loop 0x00AEA780 (J055), called by sort 0x00AEA880, the sort of CParticleEmitterDatabase::Emitters (sorted by 0x00AE8C30): CVectorMap<long, CCountedPointer<NParticleEngine::CParticleEmitter> > (J050 proves the element type from that sort's owner); it swaps through 0x00AE9970 and drops its by-value pivot's counted pointer at the end
// Label: the manifest's "QuickSort_Partition_Ptr12Byte" is invented (family J052: five byte-identical bodies, one per element type; retail has no identical-code folding).
// Callees: std::swap(pair&, pair&) 0x00AE9970 (__fastcall, out of line) through the inline iter_swap, the pivot's count-block DeleteFunc and operator delete 0x00BFE9BC (~pivot).
// Body: `for (;;) { while (__comp(*__first, __pivot)) ++__first; --__last; while (__comp(__pivot, *__last)) --__last;
//   if (!(__first < __last)) return __first; iter_swap(__first, __last); ++__first; }`, the signed key compare only, then ~pivot.
// Layout: pair<K, CCountedPointer<V> > is 12 bytes {first +0, second.Data +4, second.Info +8}; CCPPointerInfo {RefCount +0, DeleteFunc +4, Data +8}.
// Model: J050 (agent950's landed CCountedPointer, key-only CKeyPairCompareLess).
#define FABLE_RETAIL_STLP_SORT_INTERNALS   // the bodies of __unguarded_partition and iter_swap
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
namespace NParticleEngine { class CParticleEmitter; }
namespace std {
typedef pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> > _Entry;
template<> void __fastcall swap<_Entry>(_Entry& a, _Entry& b);   // 0x00AE9970, out of line
template _Entry* __fastcall __unguarded_partition<_Entry*, _Entry, CKeyPairCompareLess<long, CCountedPointer<NParticleEngine::CParticleEmitter> > >(_Entry*, _Entry*, _Entry, CKeyPairCompareLess<long, CCountedPointer<NParticleEngine::CParticleEmitter> >);
}   // namespace std