# LF6_MMSRESET_1: CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::Reset becomes an explicit instantiation of the shared header under its PDB spelling

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_MMSRESET_1.tsv`, `logs/edits.patch`). Built at 70bc6a5083. Gated at 70bc6a5083: `KIT_LF6_MMSRESET_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x007222F0 `?Reset@?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAEXPAVCMeshMorphSet@CTCAppearanceMorphBase@@@Z` (was `?Destroy_007222b0@@YIXPAX@Z`).

**Headers.** None changed. The row explicitly instantiates engine/CCountedPointer.h's Reset with FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (the stored deleter stays an external) and FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (the release with Data zeroed before Info, as retail 0x0071E8A0). T is the nested class from engine/CTCAppearanceMorphBase.h, using the define set of the DeleteData row 0x007222B0.

**Route A** (coordinator ruling 2026-12-19: explicit instantiation from the shared header; not rule 3), as LF6_FACESEG_1's 0x00A6E9A0. Probe: RELOCATION_MATCH (103 bytes), the HEAD grade.
**Was.** The local count-block stand-in view CCountedPointer_007222b0::Reset(void*), one of the 121 generated bodies of this shape. Its block stored the made-up deleter ?Destroy_007222b0@@YIXPAX@Z, which no landed object defines. The leaf now stores DeleteData under its PDB spelling (HAND callee pair, LEAFEQ).
**Copies.** The new self is comdat_cmp IDENTICAL to the pick-any Reset copies in 0x007222B0 (the class's explicit instantiation) and 0x00728000. The object also emits a ReleaseData copy. With FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA it is EQ to retail 0x0071E8A0 and comdat_cmp IDENTICAL to the landed home 0x0071E8A0's object. Without the define it was the header default (Info zeroed first): NEQ, which respell_batch's pk_all check would refuse.
**Pre-existing, not touched.** The ReleaseData copies in 0x007222B0 and 0x00728000 are comdat_cmp DIFFERENT from the home 0x0071E8A0 (the default zeroing order). This kit neither adds nor reaches them.
**Left.** 0x007222F0 keeps two other caller spellings: 0x007275C0's ?Reset@?$CCountedPointer@UCMeshMorphSet@@@@QAEXPAUCMeshMorphSet@@@Z and 0x0071E180's ?Reset@CCountedPointerMeshMorphSet@@QAEXPAUCMeshMorphSet@@@Z. Both come from local models and need ports onto the nested class; they are out of this kit's scope. The address stays split_fixable.
**File name.** The row keeps its file name (CCountedPointer007222b0_Reset_007222f0.cpp). **Tests.** The row keeps its HEAD test, which is self-contained.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 1, NOADDR 1); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 1 new selves, 2 objects outside the kit define them, 2 of those copies identical; step 7d LEAFEQ PASS on 0x007222F0; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Link items cleared (1).** group 2 / 3: 0x007222F0 now defines its PDB spelling, so callers that bind it no longer resolve to the pick-any copies in 0x007222B0 / 0x00728000. The made-up, unresolved ?Destroy_007222b0@@YIXPAX@Z leaves, and 0x007222B0 keeps only its PDB name.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 007222b0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::Reset becomes an explicit instantiation of the shared header under its PDB spelling, 1 rows, 1 tracker moves (LF6 kit LF6_MMSRESET_1)`
- Body: `Link-first: CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::Reset 0x007222F0 was a generated count-block stand-in, and its block named the deleter 0x007222B0 by a made-up spelling. It is now an explicit instantiation of the shared engine/CCountedPointer.h under its PDB spelling, and it stores DeleteData under the PDB name the row 0x007222B0 defines. Built at 70bc6a5083: 1 moves expected (split_fixable -> agree_pdb).`
