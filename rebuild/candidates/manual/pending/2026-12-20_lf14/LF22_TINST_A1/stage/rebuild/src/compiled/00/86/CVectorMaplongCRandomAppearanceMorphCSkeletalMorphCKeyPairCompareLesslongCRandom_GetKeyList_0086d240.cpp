// public: void __thiscall CVectorMap<long, class CRandomAppearanceMorph::CSkeletalMorph, class CKeyPairCompareLess<long, class CRandomAppearanceMorph::CSkeletalMorph>>::GetKeyList(class std::vector<long
// Leaf: ?GetKeyList@?$CVectorMap@JVCSkeletalMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@@QBEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086D240; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x0086B9D0 (CRandomAppearanceMorph::GetRandomSkeletalMorph) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ?GetKeyList@?$CVectorMap@JUSValue@@V?$CKeyPairCompareLess@JUSValue@@@@@@QBEXAAV?$vector@JV?$allocator@J@std@@@....
// Model: the caller 0x0086B9D0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND_BODY
#define FABLE_RETAIL_CVECTORMAP_COUNT
#define FABLE_RETAIL_CVECTORMAP_GETKEYLIST
#define FABLE_RETAIL_CVECTORMAP_GETKEYLIST_BODY
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_SKELETAL
#include "engine/CRandomAppearanceMorph.h"
#include "engine/GFRandom.h"
template void CVectorMap<long, CRandomAppearanceMorph::CSkeletalMorph, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph> >::GetKeyList(std::vector<long, std::allocator<long> > &) const;
