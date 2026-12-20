# LF6_RELINIT_1: CCountedPointer<CThingAICreature::CRelationshipsInit>'s DeleteData and Reset become explicit instantiations of the shared header under their PDB spellings

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_RELINIT_1.tsv`, `logs/edits.patch`). Built at 598b6dec4b. Gated at 598b6dec4b: `KIT_LF6_RELINIT_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00834970 `?DeleteData@?$CCountedPointer@VCRelationshipsInit@CThingAICreature@@@@SIXPAX@Z` (was `?FreeSelf_00834970@CClass_00834970@@QAEXXZ`), 0x00834D30 `?Reset@?$CCountedPointer@VCRelationshipsInit@CThingAICreature@@@@QAEXPAVCRelationshipsInit@CThingAICreature@@@Z` (was `?Destroy_00834970@@YIXPAX@Z`).

**Headers.** None changed. DeleteData takes T from engine/CThingAICreature.h's nested CRelationshipsInit (LEVELSCRIPT opt-in: five unsigned __int64 UIDs, no destructor); Reset uses FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY.

**Route A** (coordinator ruling 2026-12-19: explicit instantiation from the shared header; not rule 3).
**Why together.** The deleter 0x00834970 is stored only by Reset 0x00834D30, which bound it under a free `Destroy_00834970` stand-in; the Reset now binds the deleter's PDB spelling (HAND callee pair, LEAFEQ).
**Tests.** The rows keep their HEAD tests.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 2); step 6b 2 row objects, 0 clashes, 0 HEAD debt, 2 new selves, 2 objects outside the kit define them, 2 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7d LEAFEQ PASS on 0x00834D30; step 7b owner link 0 LNK2005 gained; step 8 moves 2 expected 2.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00834970 (`_unattributed::FreeSelf_00834970` -> `CCountedPointer<CThingAICreature::CRelationshipsInit>::DeleteData`).

**Link items cleared (2).** group 2 wrong binding: 0x00834D30 now defines the Reset spelling its callers bind (they bound the pick-any copy in CThingAICreature::InitialActivate 0x00832260); the deleter 0x00834970 leaves its free stand-in.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00834970 split_unknown -> agree_pdb; 00834d30 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<CThingAICreature::CRelationshipsInit>'s DeleteData and Reset become explicit instantiations of the shared header under their PDB spellings, 2 rows, 2 tracker moves (LF6 kit LF6_RELINIT_1)`
- Body: `Link-first group 2: CCountedPointer<CThingAICreature::CRelationshipsInit>::Reset 0x00834D30 and its deleter 0x00834970 were stand-ins over local models, so callers bound a pick-any copy in 0x00832260. Both are now explicit instantiations of the shared header under their FableWin spellings. Built at 598b6dec4b: 2 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
