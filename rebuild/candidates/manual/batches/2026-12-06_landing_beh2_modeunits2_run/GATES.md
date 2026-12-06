# runs/modeunits2 -- gates (agent BEH2, 2026-12-06; worktree wt_BEH2 27633fdab9 for compiles; orig/ and head/payload.json checked against repo HEAD by land_check pre)

| gate | HEAD | new |
|---|---|---|
| vland --recheck-landed strict headers + strict leaf (evidence/vland_head_strict.log / vland_new_strict.log) | 3 HEADER_POLICY (8 WARN) | 3 RELOCATION_MATCH PASS, 0 WARN |
| vland --recheck-landed non-strict (evidence/vland_new_nonstrict.log; HEAD = the census compiles) | 3 RELOCATION_MATCH PASS | 3 RELOCATION_MATCH PASS |
| leafcmp HEAD v new (evidence/leafcmp.txt) | - | 3/3 leaf bytes raw EQUAL (146 / 116 / 116), relocation offsets SAME, .drectve EQUAL; renamed relocations only: vftable / base-ctor stand-in spellings and `""` -> `?NullChar@CCharString@@1DB` (same target 0x0129AAF4, already in the table) |
| pk_all --leaf=<self> (evidence/pk_head.txt / pk_new.txt) | 2 rows with one NEQ copy (row-local CAnimFilterOfGroup ctor), leafref n / reach n | 0 NEQ (EQ 8/7/7, NOADDR 9/9/6) |
| table re-derive (every (symbol, target) the new leaves relocate; reloc_identity via tools/pairs.py) | - | the only pair missing from the table is the namespaced CarryingPlateStand vftable, added by the replace line |
| old-spelling census (116 landed rows compiled at HEAD) | - | no landed object outside the run references or defines an old ctor spelling; `??_7CModeSitFloor@@6B@` is still emitted by 0x008AC3C0 (HAND rewitness) |
| apply_table --dry (repo table) | - | TABLE_CHANGES: 1 replace, 0 misses; HAND_TABLE_CHANGES: 1 rewitness, 0 misses; multi-target 22 -> 22 both |
| tracker statuses (naming_status --dump-rec of the worktree, written to $A/lc only) | 0x007413C0 agree_unverified, 0x0073FC10 / 0x0073FF70 agree_descriptive, vftable 0x01267AA0 agree_std, 0x01267BBC split_fixable | EXPECTED_MOVES.tsv: the three ctors and 0x01267AA0 -> agree_pdb; 0x01267BBC stays split (0x008AC3C0 still binds the global vftable spelling) |
| land_check pre (evidence/land_check_pre.txt) | - | PASS (screen, holds, results, stale, HEAD graded + pk) |

The census is exhaustive for these spellings: no header defines any of the three classes, so every object that emits a ctor or vftable spelling of
one of them names the class in its own row text, and all 116 such landed rows were compiled.

Known debt (same as the landed modeunits rows, e.g. 0x00741040): the `NO_CONTAINERS` view of CModeStandBase declares fewer virtuals than retail, so the vftable
COMDAT the ctor emits has 3 slots (dtor, GetType, GetAnimFilter at slot 2; retail GetAnimFilter is slot 4). Pick-any data, not graded; tools/vtslots.py shows it.
Not run: name_gate (writes under the shared $S/wine/ng), definer link, the tracker dry run against a landed shadow (statuses above are read, not moved), witness501s (land_check post).
vtslots.py's slot-0 DIFF is a tool artefact (the object's slot 0 is `??_E...`, which has no Leaf line); the real finding is the 3-slot table.
