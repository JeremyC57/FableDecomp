# runs/ctorref -- gates (agent BEH4, 2026-12-06)

| gate | HEAD | new |
|---|---|---|
| vland --recheck-landed non-strict (evidence/vland_*_nonstrict.log) | 2 RELOCATION_MATCH PASS, 10 WARN (SHARED_HEADER_AVAILABLE, RELOC_NAME GetRandomLoadedAnim) | 2 RELOCATION_MATCH PASS, 0 WARN |
| vland strict headers + leaf (evidence/vland_*_strict.log) | 2 HEADER_POLICY | 2 RELOCATION_MATCH PASS, 0 WARN |
| leafcmp HEAD v new (evidence/leafcmp.txt) | - | raw EQUAL 90/90 and 155/155, relocation offsets SAME, .drectve EQUAL; renamed: 0x00843470's two callee spellings (stand-in -> PDB) |
| pk_all --leaf=<self> (evidence/pk_*.txt) | 0 NEQ | 0 NEQ; gained copies all leafref n / reach n (NOADDR, or EQ: the CIntelligentPointer<T>(T*) ctors, ??_G of LearnExpression) |
| relocation-symbol check (tools/xcheck.py) | - | every call target a PDB spelling (Ego_r + FableWin) defined by its landed row; `??` lines are vftable data (bound) |
| table re-derive | - | 0 changes: the three lines witnessed by these rows (their vftables) still reproduce; the new callee pairs are already bound (witnesses 0x008435B0, 0x0062D890, 0x008421E0) |
| tracker dry run (symlink shadow = worktree + runs/tfw + these 2 rows + self_symbols lines) | 0x008546C0, 0x00843470 agree_unverified | exactly 2 moves, both -> agree_pdb (= EXPECTED_MOVES.tsv) |
| hdrcheck2 (evidence/hdrcheck2.txt) | - | CCreatureActionBase.h, _SpiritAttack.h, _LearnExpression.h: default=same, every macro =same |
| land_check pre (evidence/land_check_pre.txt) | - | see file |

| vftable slots (tools/vtslots.py, evidence/vtslots_*.txt) | HEAD: row-local stand-in vftables (v00 slots) | SpiritAttack: the _CTOR opt-in also declares the overrides retail's 0x01275D74 holds (Clone 11, Initialise 12, FinishAction 4, FrameUpdate 56; PDB spellings), regraded: every slot's target = retail's; slot 12 names ?Initialise@CCreatureAction_SpiritAttack@@UAEXXZ while the landed 0x008545F0 still defines the stand-in ?Initialise@CCreatureAction_SpiritAttack_Methods@@UAEXXZ (NAME_FIXES.tsv): do not derive a table line from that slot until it is respelled. LearnExpression: all slots agree. (Slots 0/2/5 print `?` only for want of a landed address; their symbols are the right ones.) |

Not run: name_gate, definer link, witness501s (land_check post); layout gate laymove (R484-1): not run -- the headers' own `sizeof == 0xb8` asserts hold for both classes and both leaves are raw-equal to HEAD (RHP37-1's condition).
HEAD objects / headwd were deleted for disk after the pre PASS: re-run `land_check pre` before post.
