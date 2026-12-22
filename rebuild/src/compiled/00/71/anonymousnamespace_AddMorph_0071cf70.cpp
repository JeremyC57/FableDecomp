// `anonymous namespace'::AddMorph(const CSkeletalMorphs& morphs, EHeroMorphType type, float weight, vector<pair<CSkeletalMorphs::CEntry,float>>& out) -- append every skeletal morph of the given hero-morph type, paired with the weight, to out
// Leaf: ?AddMorph@?A0x3760d57d@@YIXABVCSkeletalMorphs@@W4EHeroMorphType@@MAAV?$vector@U?$pair@VCEntry@CSkeletalMorphs@@M@std@@V?$allocator@U?$pair@VCEntry@CSkeletalMorphs@@M@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071CF70, length 174 bytes (+ int3 padding). `__fastcall` (morphs in ecx, type in
//         edx), `ret 8`. Ego_r.pdb: `?AddMorph@?A0x990af2a9@@YIXABVCSkeletalMorphs@@W4EHeroMorphType@@MAAV?$vector@U?$pair@VCEntry@CSkeletalMorphs@@M@std@@...@Z`.
// Callees: CSkeletalMorphs::GetAllMorphsOfType(unsigned long, vector<CEntry>&) const @ 0x0081AE50,
//          vector<pair<CEntry,float> >::_M_insert_overflow(pos, x, __false_type, 1, true) @ 0x00720F40, free (CRT import
//          thunk) @ 0x00BFEA14 (the local vector).
// Identity: the manifest label matches the PDB name. Single caller 0x0071DF0C (the hero skeletal-morph update).
// Shape: a local STLport vector<CEntry> (three zero stores), `if (GetAllMorphsOfType(type, entries))` then an iterator
//   loop pushing `pair<CEntry, float>(*it, weight)` (STLport pair with its explicit copy constructor); the inline
//   push_back placement-copies the pair (null test, `add [edi+4],0Ch`), the overflow takes the empty tag in the dead
//   `weight` slot; then ~vector's `if (p != 0) free(p)`. The overflow is a same-TU stand-in body under auto_inline(off):
//   with a declaration only VC7.1 rewrites the temporary's weight every pass and copies through the temporary
//   (179 v 174 bytes); with the body it hoists the weight store and copies the words straight from the source.
// Emission: the `_Use` caller sits before the definition (VC7.1 would discard the unreferenced internal function).
// B_SH_MORPHS (2026-12-22): this row is now an Option S thin row of 0x0071DE80 (CTCHeroMorph::UpdateTextureMorphs), whose file holds the body; the notes above describe the former row-local text.
// `anonymous namespace'::AddMorph
// Option S thin row: an ordinary function of the translation unit of CTCHeroMorph::UpdateTextureMorphs 0x0071DE80; that unit holds the body and this row has no code of its own.
#include "../src/compiled/00/71/CTCHeroMorph_UpdateTextureMorphs_0071de80.cpp"
