# LF21_RTCLEAR_6: The map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> > tree's _M_erase takes STLport's private spelling (NAME_FIXES), and its two clear bodies take best-guess map::clear / _Rb_tree::clear spellings (R-B1-4 order)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_RTCLEAR_6.tsv`, `logs/edits.patch`). Built at 8680c4a2ec. Gated at 8680c4a2ec: `KIT_LF21_RTCLEAR_6_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x004ADC70 `?clear@?$map@VCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@4@@std@@QAEXXZ` (was `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z`), 0x006C3560 `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@@std@@QAEXXZ` (was `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z`), 0x004AD690 `?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@2@@Z` (was `?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@@std@@QAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@2@@Z`).

**Headers.** none. Explicit instantiations of the shared stlport/fable_map.h map::clear / set::clear / _Rb_tree::clear (FABLE_RETAIL_STLP_MAP; set::clear under FABLE_RETAIL_STLP_TREE_ERASE; FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY) over shared headers or forward declarations (the LF21_RTCLEAR_2 form).

**Source list.** GEN3 AGENT_ROWS (coordinator 2026-12-21, regenerated file): callee_fixes_T clear rows; where GEN3 listed one body of a pair, its byte twin over the same callee is taken too (main's R-B1-4 approval; partners are GEN3 held-family stand-ins). All addresses in LF1. Checked against B_RTREECLEAR_2..7 / CX1_RTREECLEAR_1, inflight, B and held lists.
**NAME_FIXES respell.** 0x004AD690 _M_erase QAE -> AAE (self, rename equality: the body is unchanged) and its QAE binder 0x006C35E0 (UnloadBoneConfigs, leaf unchanged). The other two objects that bind 0x004AD690 use made-up spellings (?Erase@CRetailTree_erase004ad690@@ in 0x004ADFF0 and the held 0x004AE200) and are not touched. 0x004AD690 is not B's (B_LIST, band) and not held.
**Pairs (lower = container clear, higher = _Rb_tree::clear).** map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> > 0x004ADC70 / 0x006C3560 (_M_erase 0x004AD690).
**Which bodies.** An exe scan of every rel32 call to each callee, checking the full 51-byte clear shape (all bytes but the call displacement), finds exactly the two bodies of each pair; the other callers are destructors, erase paths and the recursion. Some pairs sit in different compilands; neighbour order is not used for clear pairs.
**Order (R-B1-4).** No pair has a binding (no call or address reference to any body), $MAP OPEN, no PDB set holds STLport clear names. Best guess from the one bound clear pair (0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear); set trees take set::clear for the container.
**Callee respell.** Each row's call moves from the row-local ?Detach_<callee>@CTCCarryable@@QAEXI@Z to the landed _M_erase self (HAND lines); each object's undefined _M_erase symbol equals the callee's census self.
**Rows.** All grade RELOCATION_MATCH (try at HEAD); no NEQ pick-any copy. Container rows also emit an identical pick-any copy of the tree's clear (the higher row's spelling).
**Home changes:** none. **Header changes:** none.

**Link items cleared (2).** group 1 collision definers removed: ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z loses 2 addresses; the row-local Detach callee spellings give way to the landed _M_erase selves of 1 callees. 0x004AD690 respelt QAE -> AAE with its binder 0x006C35E0.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 004adc70 standin -> agree_descriptive; 006c3560 standin -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> > tree's _M_erase takes STLport's private spelling (NAME_FIXES), and its two clear bodies take best-guess map::clear / _Rb_tree::clear spellings (R-B1-4 order), 4 rows, 2 tracker moves (LF3 kit LF21_RTCLEAR_6)`
- Body: `The skeletal morph target map's erase routine takes STLport's private spelling, and its two identical clear helpers take the container and tree clear names, with the pair order a recorded best guess. Built at 8680c4a2ec: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
