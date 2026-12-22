// `anonymous namespace'::AdjustMorphsOfLowerPriority(long count, vector<pair<CSkeletalMorphs::CEntry,float>>& morphs, long priority, float multiplier) -- scale the weight of every one of the first count morphs whose priority is below the given one
// Leaf: ?AdjustMorphsOfLowerPriority@?A0x2a675dd1@@YIXJAAV?$vector@U?$pair@VCEntry@CSkeletalMorphs@@M@std@@V?$allocator@U?$pair@VCEntry@CSkeletalMorphs@@M@std@@@2@@std@@JM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071C120, length 195 bytes (+ int3 padding). `__fastcall` (count in ecx, morphs in
//         edx), `ret 8`. Ego_r.pdb: `?AdjustMorphsOfLowerPriority@?A0x990af2a9@@YIXJAAV?$vector@U?$pair@VCEntry@CSkeletalMorphs@@M@std@@...@std@@JM@Z`
//         (a file-local helper of the CTCHeroMorph TU).
// Callees: none.
// Identity: the manifest label matches the PDB name. Single caller 0x0071E094 (the hero skeletal-morph update). The element
//   is pair<CSkeletalMorphs::CEntry, float> (12 bytes: CEntry = CDefString MorphName, short Priority +4, bool +6 -- the
//   model of the landed _Push_heap 0x0071ECF0; the weight at +8).
// Shape: `for (i = 0; i < count; ++i) if (morphs[i].first.Priority < priority) morphs[i].second *= multiplier;` -- VC7.1
//   unrolls it four times (`(count - 4) >> 2` + 1 passes, then the remainder loop), re-reads the vector start for every
//   element (the float store may alias it) and loads the multiplier first (`fld [esp+..] ; fmul [edi+8]`).
// Emission: the `_Use` caller sits before the definition (VC7.1 would discard the unreferenced internal function).
// B_SH_MORPHS (2026-12-22): this row is now an Option S thin row of 0x0071DE80 (CTCHeroMorph::UpdateTextureMorphs), whose file holds the body; the notes above describe the former row-local text.
// `anonymous namespace'::AdjustMorphsOfLowerPriority
// Option S thin row: an ordinary function of the translation unit of CTCHeroMorph::UpdateTextureMorphs 0x0071DE80; that unit holds the body and this row has no code of its own.
#include "../src/compiled/00/71/CTCHeroMorph_UpdateTextureMorphs_0071de80.cpp"
