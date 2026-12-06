# runs/tfw -- gates (agent BEH5, 2026-12-06; worktree wt_BEH5 6b5c032344; rename only, v00 kept)

| gate | HEAD | new |
|---|---|---|
| vland --recheck-landed non-strict (evidence/vland_head_landcheck.log = land_check pre's HEAD grade; vland_new_nonstrict.log) | RELOCATION_MATCH PASS, 5 WARN | RELOCATION_MATCH PASS, 5 WARN (same 5 SHARED_HEADER_AVAILABLE) |
| vland strict headers + leaf (vland_new_strict.log) | HEADER_POLICY (the same 5) | HEADER_POLICY, the same 5 (not worse; row-local model kept: a rename does not port) |
| leafcmp HEAD v new (leafcmp.txt) | - | raw EQUAL 674/674, relocation offsets SAME, .drectve EQUAL; renamed: the vftable only |
| object symbols (nm_head.txt / nm_new.txt) | - | a 1:1 rename: `CIntelligentPointerConstThing` -> `?$CIntelligentPointer@$$CBVCThing@@@@` in every symbol (incl. undefined `?v00@...@@UAEXXZ`) + the self; nothing added or dropped |
| pk_all --leaf=<new self> (pk_head.txt = land_check's pk_head_0097dcb0.tsv, pk_new.txt) | 2 NEQ (DeleteData 0x00668610 / 0x0085A5A0, leafref n, reach y) | the same 2 NEQ (debt, HEAD has it); the renamed pointer ctor / operator= copies read EQ (0x0048A400, 0x0056C860, 0x005ED300). pk_all does not list the vftable (data) |
| relocation-symbol check (xcheck_new.txt) | - | `??` items: IsStopping 0x008FD010 (PDB IBE_NXZ; the landed self is the stand-in QBEJXZ: already queued c626 / c637, HEAD has the same reference), Reset 0x00668D90 (FableWin only, folded 0x00905FD0), the vftable 0x01237F1C (data, bound), operator delete (CRT) |
| table re-derive | - | 0 changes: the new self pair is in the table (witness 0x00979F70); the vftable `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` is already bound |
| tracker dry run (naming_status --dump-rec: wt_BEH5 v a symlink shadow = wt_BEH5 + the new row + its self_symbols.tsv line; tracker_*) | 0x0097DCB0 split_fixable (2 spellings) | exactly 1 move of 64,278, 0x0097DCB0 -> agree_pdb (= EXPECTED_MOVES.tsv); agree_pdb 33,372 -> 33,373, split_fixable 3,472 -> 3,471 |
| vftable slots (debt) | `??_7CIntelligentPointerConstThing@@6B@`: 2 slots | `??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@`: 2 slots (retail 0x01237F1C: 1). Kept per ruling 1; port onto the header later |
| land_check pre (land_check_pre.txt) | - | PASS (re-run on the final folder) |

Not run: name_gate, definer link, witness501s (land_check post).
