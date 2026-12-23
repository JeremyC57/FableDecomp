// CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph >::UpperBound(const key&) const -- binary search of the sorted 12-byte entries
// Leaf: ?UpperBound@?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@QBEPBU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086A8D0, thiscall `ret 4`; the iterator is a plain pointer in eax.
// Identity: called by GetRandomTextureMorphs 0x0086B810 (landed, binds this name); FableWin.pdb and Ego_r.pdb hold UpperBound const of this map.
// Model: the shared engine/CVectorMap.h and one explicit instantiation of the member (form of landed 0x0086A980).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND_BODY
#include "engine/CRandomAppearanceMorph.h"
template std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph > const* CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph> >::UpperBound(unsigned long const&) const;
