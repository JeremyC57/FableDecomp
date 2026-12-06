# runs/spiritinit -- gates (agent BEH5, 2026-12-06; worktree wt_BEH5 6b5c032344)

| gate | HEAD | new |
|---|---|---|
| vland --recheck-landed non-strict (evidence/vland_*_nonstrict.log) | RELOCATION_MATCH PASS, 2 WARN | RELOCATION_MATCH PASS, 0 WARN |
| vland strict headers + leaf (vland_*_strict.log) | HEADER_POLICY (SHARED_HEADER_AVAILABLE CMainGameComponent) | RELOCATION_MATCH PASS, 0 WARN |
| leafcmp HEAD v new (leafcmp.txt) | - | raw EQUAL 30/30, relocation offsets SAME, .drectve EQUAL; renamed: `?g_spiritMul@@3MA` -> `__real@3f333333`, `_SpiritHelper` -> `?Initialise@CCreatureActionBase@@UAEXXZ` |
| object symbols (nm_*.txt) | self `..._Methods@@UAEXXZ`; U `_SpiritHelper`, U `?g_spiritMul@@3MA` | self `?Initialise@CCreatureAction_SpiritAttack@@UAEXXZ`; U `?Initialise@CCreatureActionBase@@UAEXXZ`; R `__real@3f333333` |
| pk_all --leaf=<self> (pk_*.txt) | 0 NEQ | 0 NEQ (one NOADDR: the inline GetConstantFPS COMDAT, as HEAD) |
| relocation-symbol check (xcheck_new.txt) | - | the base Initialise = the landed PDB self of 0x00694D10; `??`: ConstantFPS (data, bound), __ftol2 (CRT); the literal |
| table re-derive | - | TABLE_CHANGES.tsv: 2 removes (lines witnessed only by this row); 0 adds |
| tracker dry run (tracker_*: shadow = wt_BEH5 + the row + self_symbols line + the 2 table removes) | 0x008545F0 rtti_identified, 0x00694D10 split_fixable (2 spellings: + _SpiritHelper), 0x01255318 agree_descriptive | exactly the 3 EXPECTED_MOVES (written before the run): -> agree_pdb, -> agree_pdb, record gone; 0 other moves |
| land_check pre (land_check_pre.txt) | - | screen OK; **holds FAIL**: T3_PORT_QUEUE nf319 / nf322 / nF325 name 0x008545F0 (this run is that port: T3_PULL.tsv). Stages after holds not run by land_check; their HEAD grade / pk were run by hand above |
