# LF6_ANIMSEQ_1: CCountedPointer<C3DAnimationSequence> and <C3DAnimationSequenceData>'s DeleteData and Reset become explicit instantiations of the shared header under their PDB spellings

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_ANIMSEQ_1.tsv`, `logs/edits.patch`). Built at 916418ed28. Gated at 916418ed28: `KIT_LF6_ANIMSEQ_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00A51190 `?DeleteData@?$CCountedPointer@VC3DAnimationSequence@@@@SIXPAX@Z` (was `?FreeSelf_00a51190@CClass_00a51190@@QAEXXZ`), 0x00A511A0 `?DeleteData@?$CCountedPointer@VC3DAnimationSequenceData@@@@SIXPAX@Z` (was `?FreeSelf_00a511a0@CClass_00a511a0@@QAEXXZ`), 0x00A52CE0 `?Reset@?$CCountedPointer@VC3DAnimationSequence@@@@QAEXPAVC3DAnimationSequence@@@Z` (was `?Destroy_00a51190@@YIXPAX@Z`), 0x00A52D90 `?Reset@?$CCountedPointer@VC3DAnimationSequenceData@@@@QAEXPAVC3DAnimationSequenceData@@@Z` (was `?Destroy_00a511a0@@YIXPAX@Z`).

**Headers.** None changed. Each row explicitly instantiates engine/CCountedPointer.h; DeleteData takes T from engine/C3DAnimationSequence.h / engine/C3DAnimationSequenceData.h (no destructor declared; retail's deleter calls operator delete only), Reset uses FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (T only declared).

**Route A** (coordinator ruling 2026-12-19: an explicit instantiation of a body already in the shared header is not a home change; not rule 3).
**Why together.** Each deleter is stored only by its Reset, which bound it under a free `Destroy_<addr>` stand-in over a local count-block model; the Reset rows now bind the deleters' PDB spellings (HAND callee pairs, LEAFEQ), as CX1_DELDATA_1.
**Defined externals.** The Reset objects also emit the inline ReleaseData<T> and CCPPointerInfo constructor COMDATs, pick-any and unreferenced, as every Reset instance does.
**Tests.** The rows keep their HEAD tests.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 4); step 6b 4 row objects, 0 clashes, 0 HEAD debt, 4 new selves, 4 objects outside the kit define them, 4 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7d LEAFEQ PASS on 0x00A52CE0, 0x00A52D90; step 7b owner link 0 LNK2005 gained; step 8 moves 4 expected 4.

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00A51190 (`_unattributed::FreeSelf_00a51190` -> `CCountedPointer<C3DAnimationSequence>::DeleteData`), 0x00A511A0 (`_unattributed::FreeSelf_00a511a0` -> `CCountedPointer<C3DAnimationSequenceData>::DeleteData`).

**Link items cleared (4).** group 2 wrong bindings: 0x00A52CE0 and 0x00A52D90 now define the Reset spellings their callers bind (they bound the pick-any copies in 0x00A4FE60); the deleters 0x00A51190 / 0x00A511A0 leave their free stand-ins.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 00a51190 split_unknown -> agree_pdb; 00a511a0 split_unknown -> agree_pdb; 00a52ce0 split_fixable -> agree_pdb; 00a52d90 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<C3DAnimationSequence> and <C3DAnimationSequenceData>'s DeleteData and Reset become explicit instantiations of the shared header under their PDB spellings, 4 rows, 4 tracker moves (LF6 kit LF6_ANIMSEQ_1)`
- Body: `Link-first group 2: the C3DAnimationSequence and C3DAnimationSequenceData counted-pointer Resets (0x00A52CE0, 0x00A52D90) and their deleters (0x00A51190, 0x00A511A0) were stand-ins over local count-block models, so callers bound pick-any copies in 0x00A4FE60. All four are now explicit instantiations of the shared header under their FableWin spellings. Built at 916418ed28: 4 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
