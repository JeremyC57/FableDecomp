# C32X run g1n: Codex pass 32 row 0x0062CBB0 CWorld::EATempWorldEventForWhateverYouWant (new row; cleared by run g1)

Row: 0x0062CBB0 `?EATempWorldEventForWhateverYouWant@CWorld@@QAEXPBVCGameEvent@@@Z`, Codex t1b. New row, C32V run form. Codex's source and test
are unchanged. No BOUNDS line: the extent ends in PAD. PDB sets: egor, fablewin.
STATUS before: HELD on TRK:0x0062E840 (the callee's stand-in self symbol would have moved standin -> split_fixable). Run g1 clears that.

## Gates
- Grade: RELOCATION_MATCH PASS, strict and plain (evidence/GRADE_strict.txt, GRADE_nonstrict.txt). Purity is genuine. No banned text.
- pk_all: 18 EQ, 77 NOADDR, no NEQ.
- Full-definer /FORCE link: 18 definers, 0 own duplicates at HEAD. Relinked with g1's new 0x0062E840 object: 0 duplicates
  (evidence/LINK_with_g1.txt).
- objcheck9: at HEAD, 1 bad (`?GDummyBool@@3_NA`, an Ego_d PUB32-only name in one PDB set, egod_carved_names). With g1 + g1n table changes
  and g1's self symbol applied: 0 bad (evidence/OBJCHECK9_after_g1.txt).
- Test: Codex's test is model-only (R-HOSTMODEL). DEBT.tsv carries the line.
- MANIFEST_RELABEL: `_t1b / sub_0062cbb0` -> `CWorld / EATempWorldEventForWhateverYouWant`.

## Table (TABLE_CHANGES.tsv: two adds, witness 0x0062CBB0)
- `?GDummyBool@@3_NA` -> 0x013B83C4 (one PDB set: Ego_d).
- `??$GetAllThings@VCThingMarker@@V?$vector@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@VCThingFilter_HasScriptName@@@CThingSearchTools@@QBEXABVCThingFilter_HasScriptName@@AAV?$vector@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@@Z` -> 0x0062E840
  (g1's new self spelling).

## Tracker
- evidence/TRACKER_SIM.tsv (read by the lander) holds only this run's increment on top of g1: 0x013B83C4 `-` -> agree_pdb.
- evidence/TRACKER_SIM_combined_g1_g1n.tsv holds g1 + g1n together: 0x0062E840 standin -> agree_pdb and 0x013B83C4 `-` -> agree_pdb.
  0x0062E190 stays split_unknown.

## T3_PORT_QUEUE lines settled
None (the queue has no line for 0x0062CBB0). T3_PULL.tsv is empty.

## Landing order
After g1.
