// Leaf: ??$sort@PAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@0@0V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@Z
// SGI sort<SElement12*, Compare>(12-byte elements) -- introsort loop @ 0x00AEA780 to depth 2*lg(n), then the final insertion sort @ 0x00AEA680
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEA880, oracle length 82 bytes.
// SGI-STL `sort(first, last, comp)`: for a non-empty range run `__introsort_loop(first, last,
// (T*)0, __lg(last - first) * 2, comp)` (`__lg` is the shift-count loop) and then
// `__final_insertion_sort` out of line @ 0x00AEA680.
// The comparator is a 4-byte functor passed by value. /Gr TU (__fastcall: first in ecx, last
// in edx, comp on the stack). Labels (`make_heap`, `HeapSort`, `Introsort_TripletPartition`) are
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
namespace NParticleEngine { class CParticleEmitter; }

typedef std::pair<long, CCountedPointer<NParticleEngine::CParticleEmitter> > TEmitterPair;
typedef CKeyPairCompareLess<long, CCountedPointer<NParticleEngine::CParticleEmitter> > TEmitterLess;
template void __fastcall std::sort<TEmitterPair*, TEmitterLess>(TEmitterPair*, TEmitterPair*, TEmitterLess);
