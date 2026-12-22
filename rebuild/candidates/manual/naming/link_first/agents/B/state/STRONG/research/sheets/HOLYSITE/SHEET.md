# HOLYSITE

## Names
- 0048d0d0 std::vector<CThingHolySite*>::_M_insert_overflow(..., const __true_type&, ...). Sources: Ego_r CFillListIfPlayerStart has the member `vector<CThingHolySite*>& Sites`; both callers are the for_each over that functor.
- 0048d5c0 std::for_each<list<CClass*>::const_iterator, CFillListIfPlayerStart>. Sources: FableWin 0x01AD7960 (for_each of the player unit), Ego_r 0x00496560.
- 004adcb0 the same with CFillListIfPlayerStart in the CWorld unit's anonymous namespace. Source: FableWin 0x01B5E8B0, hash ?A0xba32f203. The Leaf line carries that hash; the kit tables keep the hash of the compiled object.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 0048d0d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/HOLYSITE/src/0048d0d0.cpp): replace the whole file body by one explicit instantiation of the shared vector. Same form as landed 00b389d0; the 216 retail bytes of the two are equal apart from the relocated fields.
- 0048d5c0 (recipe that graded: /opt/fable_lane/p9_b5/handoff_HOLYSITE/src/0048d5c0.cpp): use the recipe.
- 004adcb0 (graded recipe, comment line changed only: /opt/fable_lane/sr/sheets/HOLYSITE/src/004adcb0.cpp): use the recipe copy in src/ (only the hash in the Leaf line was changed to the PDB's).

## Headers
- engine/CFillListIfPlayerStart.h and the opt-in FABLE_RETAIL_CTHINGHOLYSITE_ISPLAYERSTART are landed (B_STRONG_HDR_1). No header edit.

## Settled: do not decide again
- Home 0048d0d0: explicit instantiation of a shared-header template, allowed outside rule 3.
- 0048d5c0 and 004adcb0 have the same body. What separates them: 0048d5c0 is called by CPlayer::LocateCharacterStartHolySite 00488b20, 004adcb0 by CWorld::TeleportHeroToHSP 004a0940, and each address lies in its caller's object file.
- 004adcb0's object holds a name with ?A0x<hash of the path>: gate this kit from two root paths.
- Later unit (004a0940 owner, 004adcb0 thin): only after this kit has landed; the two rows 00488b20 / 004a0940 also carry their own 0048cc60 (__find_if) copy. Its element is probably CThingHolySite** too (Ego_r 0x00496310, FableWin 0x01AD7B70): a lead, not proven.

## Read or inferred
- Read: sources, recipes, PDB name lists (through SR4), retail bytes of 0048d0d0 v 00b389d0, both indexes.
- Recipes 0048d5c0 and 004adcb0 graded RELOCATION_MATCH on 5d16e89af8 plus the header stage.
- Inferred: that the 0048d0d0 draft matches.

STATUS: READY TO TRY (compile 0048d0d0 from src/; 00488b20 and 004a0940 stay for a later unit)
