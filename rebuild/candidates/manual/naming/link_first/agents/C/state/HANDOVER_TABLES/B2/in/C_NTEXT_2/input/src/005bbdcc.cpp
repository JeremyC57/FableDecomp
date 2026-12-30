// Leaf: ??$__destroy_aux@PAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@std@@YIXPAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@0@0ABU__false_type@0@@Z
// void std::__destroy_aux<std::vector<std::pair<long, long>, std::allocator<std::pair<long, long>>> *>(std::vector<std::pair<long, long>, std::allocator<std::pair<long, long>>> *, std::vector<std::pair<long, long>, std::allocator<std::pair<long, long>>> *, std::__false_type const &)
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BBDCC, 29 bytes, `__fastcall` (first ecx, last edx), `ret 4`.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void __fastcall std::__destroy_aux<std::vector<std::pair<long, long>, std::allocator<std::pair<long, long> > > *>(std::vector<std::pair<long, long>, std::allocator<std::pair<long, long> > > *, std::vector<std::pair<long, long>, std::allocator<std::pair<long, long> > > *, std::__false_type const &);
