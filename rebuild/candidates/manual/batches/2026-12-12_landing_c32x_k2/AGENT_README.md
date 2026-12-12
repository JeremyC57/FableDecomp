# k2 (in-place, 12 PDB / STLport respells), 2026-12-12

Graded against Fable.exe (fx/full.sh k2): plain 12/12, strict 12/12 (HEAD strict: 0/12). Every row was also compared with HEAD's
object (work/ccpair.sh + objcmp): all SAME, only target spellings change (evidence $A/x/k2c, k2d).

| row | change | source |
|---|---|---|
| 008fcf60 | ?GetThingManager@CAIStateGroupBase@@IBEAAVCThingManager@@XZ | Codex respell verbatim |
| 0091b890 | for_each<list<CTCPerceiveThing*>::iterator, mem_fun_t> | Codex respell verbatim |
| 0091b910 | ~_List_base<CTCPerceiveThing*> | Codex respell verbatim |
| 007f7e70 | unary_negate<CIsTriggerActivated>::operator() | Codex respell verbatim |
| 007f7870 | calls the STLport __find_if instantiations (0x007F7C10 / 0x007F7EF0) | Codex respell verbatim |
| 006ce230 / 006ce2a0 / 006ce2b0 | vector<const CThingCreatureBase*>::reserve / _M_clear / _M_allocate_and_copy (class allocator, protected) | Codex respell verbatim |
| 0062e7e0 | vector<CThingMarker*>::push_back | Codex respell verbatim |
| 007304f0 | random_shuffle<CThingMarker**> | Codex respell verbatim |
| 006ce210 | explicit instantiation of vector<const CThingCreatureBase*>::vector(const allocator&) | hand respell |
| 006ce220 | explicit instantiation of vector<const CThingCreatureBase*>::~vector() | hand respell |

006ce210 / 006ce220 identity: the Codex T3 nf396 RESOLVED.tsv of their caller 0x006CDDF0 binds +0x162 to the vector ctor and
+0x3E9 / +0x405 to ~vector.

TABLE_CHANGES: the two FindIf* made-up names become the __find_if instantiations the row emits (COMDAT, so tabdiff does not list
them as NEW); the two vector members take their class-allocator / protected spellings. CATALOG_CHANGES: seven catalog names that
named another function or a made-up helper (the tracker had 0062e7e0, 006ce220 and 008fcf60 as catalog_standin; 006ce2a0's made-up FreeMember0_006ce2a0 added in the fix pass, no tracker change).
Tracker (TRACKER_SIM.tsv): no split left; 007f7ef0 becomes agree_std through the __find_if line.
Link: tools/linkdup.sh on the strict objects: 0 duplicates against every landed definer.
Gained: no holds.
Tests (RESULTS.c32w.tsv test column, from the 03:53 regrade): 12/12 PASS. 008fcf60's HEAD test linked against the old row symbol
(CPixelShader_CountReferences), so the respelled row no longer satisfied it (LINK_FAIL in the first grade, which my first hand-back
missed). It is replaced by tests/008fcf60_test.cpp: defines FABLE_TEST_LINK_SUBJECT, takes CAIStateGroupBase / CAIBrain from the
shared headers, calls the real GetThingManager through a using-declaration probe and links with the row object; 64 owner/brain/
manager combinations, prints OK_008fcf60. The other 11 HEAD tests are model-only (no row symbol referenced) and kept: 11 R-HOSTMODEL
lines in DEBT.tsv.
Land files: RESULTS.tsv (address verdict old new reason, all ACCEPT), RESULTS.c32w.tsv (grade table), relabel.tsv (address module
name, 7 lines = CATALOG_CHANGES), SELF_SYMBOLS.tsv (self_symbols.tsv format, 11 lines), EXPECTED_MOVES.tsv (12 real moves).
