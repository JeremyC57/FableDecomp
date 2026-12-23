// std::fill(first, last, x) on std::pair<EBodyLocation, CWoundMorphs::CEntry> -- STLport 4.6 _algobase.h: assign x to every element of [first, last)
// Leaf: ??$fill@PAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@U12@@std@@YIXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@0@0ABU10@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00758220, 40 bytes, __fastcall `ret 4`.
// Identity (proven): called only by _M_fill_insert 0x00759290, twice; 44-byte elements.
// Callees: none.
// Form: explicit instantiation of the template of stlport/fable_containers.h on the element of engine/CWoundMorphs.h; it had an element class of its own.
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"
template void std::fill<std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry> >(std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry> const &);
