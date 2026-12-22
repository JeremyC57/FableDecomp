// public: void __thiscall std::_Rb_tree<long, struct std::pair<long const, class CBlendedParticleEffectSet>, struct std::_Select1st<struct std::pair<long const, class CBlendedParticleEffectSet>>, struct
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@U?$_Select1st@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00450FAC; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x0045C19F (public: class std::_Rb_tree<long, struct std::pair<long const, class CBlendedParticleEffec) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// Model: the caller 0x0045C19F's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 1f209eb7c7).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x0045185F binds this address as ?CActiveFile_Notify@@YIXPAUCActiveFile@@@Z
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
class CBlendedParticleEffectSet {    
public:
    long Particle1Index;     
    float Particle1Value;    
    long Particle2Index;     
    float Particle2Value;    
};

#pragma optimize("s", on)
template void std::_Rb_tree<long, std::pair<long const, CBlendedParticleEffectSet>, std::_Select1st<std::pair<long const, CBlendedParticleEffectSet> >, std::less<long>, std::allocator<std::pair<long const, CBlendedParticleEffectSet> > >::clear();
