# LF6_FACESEG_1: CCountedPointer<const CIPhysicsFacesSegmentBase>'s DeleteData and Reset become explicit instantiations of the shared header under their PDB spellings

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_FACESEG_1.tsv`, `logs/edits.patch`). Built at 3e06f98004. Gated at 3e06f98004: `KIT_LF6_FACESEG_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00A6DD80 `?DeleteData@?$CCountedPointer@$$CBVCIPhysicsFacesSegmentBase@@@@SIXPAX@Z` (was `@CallIfSet@4`), 0x00A6E9A0 `?Reset@?$CCountedPointer@$$CBVCIPhysicsFacesSegmentBase@@@@QAEXPBVCIPhysicsFacesSegmentBase@@@Z` (was `?Destroy_00a6dd80@@YIXPAX@Z`).

**Headers.** None changed. DeleteData takes T from engine/CIPhysicsFacesSegmentBase.h (virtual destructor in slot 3: the polymorphic `delete`, as the landed 0x008364B0); Reset uses FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (T only declared). The caller 0x00A6DA40 defines the existing opt-in FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY before the header (R4b).

**Route A** (coordinator ruling 2026-12-19: explicit instantiation from the shared header; not rule 3). Probes: 0x00A6DD80 MATCH, 0x00A6E9A0 RELOCATION_MATCH (0 differing instructions).
**Ruling R4b** (EXTRA_RULES "2026-12-19 night advisor ruling R4b", one hop per the coordinator's 2026-12-20 ruling): gate step 6b stopped the first gate: CPhysicsMesh::CPhysicsMesh 0x00A6DA40's pick-any copy of the deleter spelling was comdat_cmp DIFFERENT from the new self 0x00A6DD80.
**Caller edit** (caller: spelling -> home; caller copy size v retail home size): 0x00A6DA40 CPhysicsMesh::CPhysicsMesh: ?DeleteData@?$CCountedPointer@$$CBVCIPhysicsFacesSegmentBase@@@@SIXPAX@Z -> 0x00A6DD80; 8 v 12 bytes. Departed helpers: none (only the copy leaves; leaf unchanged, decl_check.rest_equal).
**One hop** (R4B.tsv `via=00a6e9a0`): the leaf's census names Reset 0x00A6E9A0 (`?Reset@?$CCountedPointer@$$CBVCIPhysicsFacesSegmentBase@@@@QAEXPBVCIPhysicsFacesSegmentBase@@@Z`), not the deleter; the caller's pick-any Reset copy stores the deleter and the build checks it comdat_cmp IDENTICAL to 0x00A6E9A0's new object; 0x00A6E9A0's own census pair for the stored deleter targets 0x00A6DD80. Hop: 0x00A6DA40 -> Reset copy = 0x00A6E9A0 -> DeleteData 0x00A6DD80.
**Cause of 8 v 12.** In 0x00A6DA40 CIPhysicsFacesSegmentBase is only declared, so its copy is a plain operator delete; retail's home 0x00A6DD80 runs the virtual deleting destructor (T complete). Retail stores the home from this caller's Reset, so the copy was never retail's.
**Why together.** The deleter 0x00A6DD80 (a gap-scan placeholder defining the extern "C" `@CallIfSet@4`) is stored only by Reset 0x00A6E9A0, which bound it under a free `Destroy_00a6dd80` stand-in; the Reset now binds the deleter's PDB spelling (HAND callee pair, LEAFEQ).
**Tests.** The rows keep their HEAD tests.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 2, NOADDR 32); step 6b 3 row objects, 0 clashes, 0 HEAD debt, 2 new selves, 1 objects outside the kit define them, 1 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7d LEAFEQ PASS on 0x00A6DA40, 0x00A6E9A0; step 7b owner link 0 LNK2005 gained; step 8 moves 2 expected 2.

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00A6DD80 (`sub_00a6dd80` -> `CCountedPointer<const CIPhysicsFacesSegmentBase>::DeleteData`), 0x00A6E9A0 (`CCountedPointer_00a6dd80::Reset` -> `CCountedPointer<const CIPhysicsFacesSegmentBase>::Reset`).

**Link items cleared (2).** group 2 wrong binding: 0x00A6E9A0 now defines the Reset spelling its callers bind (they bound the pick-any copy in 0x00A6DA40); the deleter 0x00A6DD80 leaves its placeholder; 0x00A6DA40 now references the deleter home 0x00A6DD80 instead of its own copy (R4b one hop).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00a6dd80 split_unknown -> agree_pdb; 00a6e9a0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<const CIPhysicsFacesSegmentBase>'s DeleteData and Reset become explicit instantiations of the shared header under their PDB spellings, 2 rows, 2 tracker moves (LF6 kit LF6_FACESEG_1)`
- Body: `Link-first group 2: CCountedPointer<const CIPhysicsFacesSegmentBase>::Reset 0x00A6E9A0 and its polymorphic deleter 0x00A6DD80 were stand-ins (a local count-block model and an extern "C" placeholder), so callers bound a pick-any copy in 0x00A6DA40. Both are now explicit instantiations of the shared header under their PDB spellings. Built at 3e06f98004: 2 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
