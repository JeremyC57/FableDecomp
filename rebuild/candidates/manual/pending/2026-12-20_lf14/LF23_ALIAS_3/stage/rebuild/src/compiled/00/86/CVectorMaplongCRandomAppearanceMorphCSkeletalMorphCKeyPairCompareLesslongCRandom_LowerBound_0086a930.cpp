// public: struct std::pair<long, class CRandomAppearanceMorph::CSkeletalMorph> const * __thiscall CVectorMap<long, class CRandomAppearanceMorph::CSkeletalMorph, class CKeyPairCompareLess<long, class CRa
// Leaf: ?LowerBound@?$CVectorMap@JVCSkeletalMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@@QBEPBU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086A930; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x0086B9D0 (CRandomAppearanceMorph::GetRandomSkeletalMorph) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?LowerBound@?$CVectorMap@JUSValue@@V?$CKeyPairCompareLess@JUSValue@@@@@@QAEPAU?$pair@JUSValue@@@std@@ABJ@Z.
// Model: the caller 0x0086B9D0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 6ddb236f0f).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x0086A9D0 binds this address as ?LowerBound@?$CVectorMap@JVCSkeletalMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@@QBEPBU?$SVectorM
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

template std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> const * CVectorMap<long, CRandomAppearanceMorph::CSkeletalMorph, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph> >::LowerBound(long const &) const;
