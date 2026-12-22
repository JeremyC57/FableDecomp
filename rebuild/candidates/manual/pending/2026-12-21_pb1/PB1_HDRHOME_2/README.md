# PB1_HDRHOME_2: Four self rows take the PDB spellings their landed callers already bind, each emitting the body exactly as the caller's own identical pick-any copy compiles it

PB1 link-first hand kit (PDB-named rows, groups 1-2). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/PB1_HDRHOME_2.tsv`, `logs/edits.patch`). Built at 8c41dbf96b. Pre-check at 2ffecfea4c: `KIT_PB1_HDRHOME_2_PRECHECK_PASS` (`logs/precheck.log`); the full gate runs once, at landing.

**Rows (4).** 0x00411980 `?clear@?$vector@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@QAEXXZ` (was `?CComponent_SetParentColour@@YIXPAUCComponent@@@Z`), 0x0048C740 `??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThingPlayerCreature@@@@@@YI_NABV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z` (was `?IsThingAlive_0048c740@@YI_NAAV?$CIntelligentPointer@VCThing@@@@@Z`), 0x00656197 `?push_back@?$list@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@Z` (was `?ListPushFrontWrapper_00656197@ListWrapper_00656197@@QAEXK@Z`), 0x00941BE0 `??RCIsFreeHopscotchBoard@@QBE_NABVCThingObject@@@Z` (was `??RCIsFreeHopscotchBoard@@QAE_NPAUCThing_Retail@@@Z`).

**Headers.** none. Each row is compiled from its copy owner's own declarations (directives, forward declarations and type definitions; no function bodies, the FZ2 decls-only extraction) plus one emitter: an explicit instantiation for a member template, else an address-of scaffolding helper (rule-3 inline + address-of home, approved at scale).

**Recipe (HDRHOME, decls-only form).** For each row the 12-19 link probe named an object holding a pick-any copy of the row's PDB spelling; compiled at HEAD, that copy grades EQ to retail at the row's address. The row takes that object's declarations and emits the same body; its COMDAT is comdat_cmp IDENTICAL to the owner's copy, the row grades MATCH / RELOCATION_MATCH in a HEAD probe and gains no NEQ copy against its HEAD object.
**Home changes (rule 3, inline + address-of form):** the non-template rows of this kit (see each row's Name fix line); copies retired: none, every other copy is identical pick-any. Template rows are explicit instantiations (not rule 3).
**Callee spellings.** Four rows' leaf COMDATs are byte-identical to HEAD but call helpers under their shared-header spellings (STLport vector/list members, CThingFilter_HasTCOfLeafType<T>::operator()); HAND_ADD.tsv lists each callee pair and the gate proves it by leafeq (LEAFEQ.tsv).
**Tests unchanged.** The behaviour tests carry self-contained models.

**Link items cleared (4).** wrong bindings fixed: each row's callers bound a non-row pick-any copy of the PDB spelling; the target row now defines it.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 00411980 split_fixable -> agree_pdb; 00656197 split_fixable -> agree_pdb; 00941be0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Four self rows take the PDB spellings their landed callers already bind, each emitting the body exactly as the caller's own identical pick-any copy compiles it, 4 rows, 3 tracker moves (PB1 kit PB1_HDRHOME_2)`
- Body: `Four functions take their PDB names and emit the same bodies their callers already compile, so every caller now reaches the right address. Built at 8c41dbf96b: 3 tracker moves expected (EXPECTED_MOVES.tsv).`
