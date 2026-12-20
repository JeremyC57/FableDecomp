# LF6_ANIMENTRY_1: CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>'s DeleteData, constructor and Reset become explicit instantiations of the shared header under their PDB spellings

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_ANIMENTRY_1.tsv`, `logs/edits.patch`). Built at 0341fc64ff. Gated at 0341fc64ff: `KIT_LF6_ANIMENTRY_1_GATES_PASS` (`logs/land_check.log`).

**Rows (3).** 0x0073CC90 `?DeleteData@?$CCountedPointer@VCAnimEntryLite@NAnimationEntryBodge@@@@SIXPAX@Z` (was `?FreeSelf_0073cc90@CClass_0073cc90@@QAEXXZ`), 0x0073D180 `??0?$CCountedPointer@VCAnimEntryLite@NAnimationEntryBodge@@@@QAE@PAVCAnimEntryLite@NAnimationEntryBodge@@@Z` (was `?Destroy_0073cc90@@YIXPAX@Z`), 0x00863090 `?Reset@?$CCountedPointer@VCAnimEntryLite@NAnimationEntryBodge@@@@QAEXPAVCAnimEntryLite@NAnimationEntryBodge@@@Z` (was `?Destroy_0073cc90@@YIXPAX@Z`).

**Headers.** None changed. Each row explicitly instantiates engine/CCountedPointer.h; DeleteData takes T from engine/NAnimationEntryBodge_CAnimEntryLite.h (no destructor), the constructor and Reset use FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (T only declared).

**Route A** (coordinator ruling 2026-12-19: an explicit instantiation of a body already in the shared header is not a home change; not rule 3). Each probe grades RELOCATION_MATCH (0 differing instructions).
**Why together.** The deleter 0x0073CC90 is stored by the constructor 0x0073D180 and by Reset 0x00863090, which bound it under a free stand-in over local count-block models; respelling the deleter alone would leave them unresolved, and the two template rows bind the deleter's PDB spelling (LF4 held 0x00863090 for exactly this).
**Defined externals.** The constructor and Reset objects also emit the inline CCPPointerInfo constructor and (Reset) ReleaseData<T> COMDATs, pick-any and unreferenced, as every instance does; ReleaseData<T> has no retail row (inline everywhere).
**Tests.** The rows keep their HEAD tests.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 3); step 6b 3 row objects, 0 clashes, 0 HEAD debt, 3 new selves, 4 objects outside the kit define them, 4 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7d LEAFEQ PASS on 0x0073D180, 0x00863090; step 7b owner link 0 LNK2005 gained; step 8 moves 3 expected 3.

**Oracle names (3).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x0073CC90 (`_unattributed::FreeSelf_0073cc90` -> `CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::DeleteData`), 0x0073D180 (`CCountedPointer_0073cc90::CCountedPointer_0073cc90` -> `CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::CCountedPointer`), 0x00863090 (`CCountedPointer_0073cc90::Reset` -> `CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>::Reset`).

**Link items cleared (3).** group 2 wrong bindings: 0x0073D180 and 0x00863090 now define the spellings their callers bind (they bound pick-any copies in 0x00752640 / 0x008621A0); the deleter 0x0073CC90 leaves its free stand-in.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 0073cc90 split_unknown -> agree_pdb; 0073d180 split_fixable -> agree_pdb; 00863090 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>'s DeleteData, constructor and Reset become explicit instantiations of the shared header under their PDB spellings, 3 rows, 3 tracker moves (LF6 kit LF6_ANIMENTRY_1)`
- Body: `Link-first group 2: CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>'s deleter 0x0073CC90, constructor 0x0073D180 and Reset 0x00863090 were stand-ins over local count-block models, so callers bound pick-any copies elsewhere. All three are now explicit instantiations of the shared header under their PDB spellings (Ego_r/FableWin constructor, FableWin DeleteData and Reset). Built at 0341fc64ff: 3 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
