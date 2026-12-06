# runs/namefix2 -- gates (agent BEH2, 2026-12-06; worktree wt_BEH2 c8e607f2cb; orig/ and head/payload.json checked against repo HEAD by land_check pre)

| gate | HEAD | new |
|---|---|---|
| vland --recheck-landed non-strict (evidence/vland_*_nonstrict.log) | 3 RELOCATION_MATCH PASS, 10 WARN | 3 RELOCATION_MATCH PASS, 10 WARN |
| vland strict headers + leaf (evidence/vland_*_strict.log) | 3 HEADER_POLICY | 3 HEADER_POLICY (not worse; row-local models kept: rename only) |
| leafcmp HEAD v new (evidence/leafcmp.txt) | - | 3/3 raw EQUAL (38 / 188 / 292), relocation offsets SAME, .drectve EQUAL; renamed: the SitFloor vftable, the IceTroll ctor spelling in the binder |
| pk_all --leaf=<self> (evidence/pk_*.txt) | 0 NEQ | 0 NEQ (identical counts) |
| table re-derive (tools/pairs.py) | - | one pair missing: the binder's new ctor spelling -> 0x008C7C00, added by the replace |
| apply_table --dry | - | 1 delete + 1 replace, 0 misses, multi-target 22 -> 22 |
| tracker (naming_status --dump-rec of the worktree into $A/lc) | 0x008AC3C0 split_fixable, 0x008C7C00 split_unknown, 0x01267BBC split_fixable | EXPECTED_MOVES.tsv: all three -> agree_pdb |
| old-spelling census | - | census mu2 (116 rows naming the classes) + rows landed since: no other emitter of `??_7CModeSitFloor@@6B@` or of the global IceTroll ctor spelling |
| land_check pre (evidence/land_check_pre.txt) | - | see file |

Not run: name_gate, definer link (note in README: 0x0093B1D0 holds a pick-any COMDAT copy of the new SitFloor spelling), tracker dry run against a shadow, witness501s.
