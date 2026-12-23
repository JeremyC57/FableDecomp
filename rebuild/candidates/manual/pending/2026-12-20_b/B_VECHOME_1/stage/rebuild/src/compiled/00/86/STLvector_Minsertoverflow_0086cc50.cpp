// std::vector<std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> >::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport growth: a new block, the head, n copies of x, the tail unless atEnd; the old block goes
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@V?$allocator@U?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@@2@@std@@IAEXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086CC50, 213 bytes, thiscall, `ret 14h`.
// Identity: STLport 4.6 stl/_vector.c. The vector of CRandomAppearanceMorph::SkeletalMorphs, CVectorMap<long, CSkeletalMorph> (Ego_r.pdb);
//   called by AddSkeletalMorph 0x0086BB60, by the map's Insert 0x0086D740 and by the vector's _M_fill_insert 0x0086CD70.
// Callees: __uninitialized_copy 0x0086ABF0 (twice) and __uninitialized_fill_n 0x0086AC40, both __fastcall (the unit is /Gr).
// Text: the shared STLport and CRandomAppearanceMorph headers.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CRandomAppearanceMorph.h"

typedef std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> CValue;
template void std::vector<CValue>::_M_insert_overflow(CValue*, const CValue&, const std::__false_type&, unsigned int, bool);
