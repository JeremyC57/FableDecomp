# LF21_DELDATA_1: Five of the six ?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z stand-ins become the CCountedPointer<T>::DeleteData instances their own counted-pointer users bind (FableWin spellings), and CCountedPointer<CCombatSequenceBase>'s constructor sees the class so its DeleteData copy matches

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_DELDATA_1.tsv`, `logs/edits.patch`). Built at bb7d19e6d7. Gated at bb7d19e6d7: `KIT_LF21_DELDATA_1_GATES_PASS` (`logs/land_check.log`).

**Rows (6).** 0x0067F650 `?DeleteData@?$CCountedPointer@VCPhysicalPrimitiveBase@NHitLocations@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`), 0x00694EF0 `?DeleteData@?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`), 0x006EE3D0 `?DeleteData@?$CCountedPointer@VCCombatSequenceBase@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`), 0x007180C0 `?DeleteData@?$CCountedPointer@VCActionBase@CTCScriptedControl@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`), 0x00763A20 `?DeleteData@?$CCountedPointer@VCSubdivisionTriangle@NShape@@@@SIXPAX@Z` (was `?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z`).

**Headers.** none. Explicit instantiations of engine/CCountedPointer.h DeleteData (the landed 0x008364B0 form) over the shared class headers; one caller opts in to the existing FABLE_RETAIL_CCOMBATSEQUENCEBASE class model.

**Basis: one-PDB spellings, each placed by its own binders.** The stand-in bodies are byte-identical 11-byte deleters, so the name of each address comes from the counted-pointer code that stores it: every row is referenced (push imm) only from the landed CCountedPointer<T> users of one T, and those rows bind exactly ?DeleteData@?$CCountedPointer@<T>@@SIXPAX@Z at that address (curbind, current sha). FableWin.pdb names every one; the tracker's pdb_spelling agrees. The symbol map has four OPEN and 0x006EE3D0 as a Dinkumware CAND (?Delete@CIVCountedPointeeBase), not used.
**The sixth definer.** 0x0098BA10 (B band, B_LIST) keeps ?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z; after this kit it is the spelling's only definer, so the group-1 collision is cleared.
**Identical-copy caller edit** (EXTRA_RULES advisor LF6_ISALIVE_1): 0x006EF6F0 now sees the CCombatSequenceBase class model; its DeleteData copy equals the home. The other binders' copies (0x0067F9B0, 0x006932B0, 0x007137D0, 0x007634E0) are EQ at HEAD.
**Manifest relabel.** 0x0067F650's catalog entry is the stand-in DeleteViaVtable0_0067f650 (_global); without a relabel the tracker reads the new self as a catalog stand-in. MANIFEST_RELABEL gives it DeleteData / CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>, as the catalog already spells its siblings (0x00694EF0, 0x007180C0, 0x00763A20). 0x006EE3D0 stays split_fixable: its other binder 0x006EC4F0 still names it by a made-up spelling.
**Rows.** All five grade MATCH (try at HEAD); .text align 16 as at HEAD. Row-local AutoTinyVirtualObject models leave.
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (7).** group 1 collision cleared: ?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z (6 -> 1 definer, 0x0098BA10 left); wrong bindings fixed (each bound a non-row pick-any copy): 0x0067F9B0 / 0x0067FC10 -> 0x0067F650, 0x006932B0 / 0x00695A00 -> 0x00694EF0, 0x006EF6F0 -> 0x006EE3D0, 0x007137D0 -> 0x007180C0, 0x007634E0 -> 0x00763A20; one differing referenced pick-any copy made identical.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 0067f650 split_fixable -> agree_pdb; 00694ef0 split_fixable -> agree_pdb; 007180c0 split_fixable -> agree_pdb; 00763a20 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Five of the six ?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z stand-ins become the CCountedPointer<T>::DeleteData instances their own counted-pointer users bind (FableWin spellings), and CCountedPointer<CCombatSequenceBase>'s constructor sees the class so its DeleteData copy matches, 6 rows, 4 tracker moves (LF3 kit LF21_DELDATA_1)`
- Body: `Five per-type deleters of the counted pointer (hit-location primitives, creature action events, combat sequences, scripted-control actions, subdivision triangles) take their real names, each identified by the counted-pointer code that stores it. Built at bb7d19e6d7: 4 tracker moves expected (EXPECTED_MOVES.tsv).`
