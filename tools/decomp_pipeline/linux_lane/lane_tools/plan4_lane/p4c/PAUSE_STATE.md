# Agent C (PLAN5 lane C) pause state, round 6, 2026-12-17

Round-5 note: PAUSE_STATE_round5.md (earlier: _round4.._round1). Owner rule: agents never commit or push; kits go to $S/p4c/kits/<KIT>/ + SendMessage "main".
Round-6 scripts: gate6.sh / dry6.sh / dry_check6.sh / reset6.sh (worktree $S/wt_p4c6, removed at pause; recreate:
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4c6 origin/FullDecomp`). Run under $S/gate_slot.sh, in background.
Work dirs: $S/p4c/heap2 (P5C_HEAP_2; drv.py lane census copy, census/, mirror/ = census cache + lane entries), $S/p4c/cva (P5C_CVA_1; build.sh, dg.sh).
New rule (coordinator): before picking records run `python3 tools/decomp_pipeline/naming_status.py --out $S/p4c/open_now` in the worktree; skip records not in open_now/OPEN.tsv.

## Round 6 kits
| kit | base gated | rows | moves | status |
|---|---|---|---|---|
| P5C_HEAP_2 | 2754b8e4b9 | 7 | 9 (0129f650, 012a20f0, 00b48d40 -> agree_pdb; 00b495f0 standin -> agree_pdb; 00af8bc0, 00af8c50 -> agree_unverified; 0122ac70/90/b0 split_unknown -> standin) | committed d8084381a9 |
| P5C_CVA_1 | 87ce3ed452 | 9 | 5 (013b8a2c -> agree_std; 013b8a28 -> agree_pdb; 00af8860/8bc0/8c50 -> agree_descriptive) | handed to coordinator |

## Lessons (round 6)
- VC7.1 vftable slot 0 always relocates to ??_E (weak external, default ??_G defined in the same object). A ??_G copy reached through a
  vftable whose home row has no self_symbols line is NOADDR + reached -> gate step 5 stops. Fix: NOHOME_BOOK.tsv `addr:<home>` (N1_E1FIX precedent).
- respell_batch skips rows with no rename ("no kit pair is respelt"): add a model-only row by hand (OWNERS + FILES + stage + LEAFEQ identity line).
- Rows with no census entry: lane drv.py (copy $S/p4c/heap2/drv.py, set C, mkdir census/{cache,logs,work}) on a clean HEAD worktree, then a mirror dir.
- DESCRIPTIVE delete/replace needs `was:<old symbol>` in the note column.
- An atexit row that defines its static a second time (LNK2005 at HEAD) gains LNK2005 when the static is respelt: make it an Option S thin
  row of the initializer (RENAME lines -> LEAFEQ lines with the map; OPTION_S line). Same fix as 0122ac70.. in HEAP_2.
- _$E2 at several thin rows needs SELF_MULTI_OK.tsv lines.
- Basis rulings: template members whose class comes from retail RTTI -> `best-evidence:rtti-type-descriptor` (cite TD address). Vector
  spellings from the Ego_d carved set -> basis `std`.
- Tests that link the row object must follow a model change (0x00AF8B40 test moved onto the header, Release stub).

## Queue (next)
1. C3 identifier records left (check OPEN.tsv first): 013d2890 (?Identity@CMatrix4x4@@2V1@B const; binders 01224340 local class `static
   CMatrix4x4 Identity` -> const, 00adf300 `extern const CMatrix4x4 g_ParticleDragReference` -> class static const), 01399d44
   (?ZBUFFER_PARTITION_MAIN_SCENE_START@@3MB; Ego_r has per-TU `dynamic initializer for 'ZBUFFER_PARTITION_MAIN_SCENE_START'`, so it is a
   header const with dynamic init; binder 00b314e0 `extern float g_DefaultZBufferStart` -> `extern const float ZBUFFER_PARTITION_MAIN_SCENE_START`,
   00b31160 already spells it). No-PDB ties: 01382998, 0137cdf0/fc/08, 013984d0, 013ca868, 013ca8a0, 013ca9f8, 013d2e08, 013b8b04, 0129ba48.
   T3: 013bae1b, 013bae1c, 013833d8. Five or more moves per kit.
2. Header rounds by unit (CDefinitionManager 69 first; CInitBaseClass closed by agent A's P4A_CIE1). B7 0125FEE4 (CParticleUpdateParamDesc
   vftable family) takes 0x006E1F80 and 0x00B0F670 in the same kit (coordinator, shared with B; skip if off OPEN.tsv).
3. Brief item 4 open addresses (0121a040 / 0121a360 / 0121ed80, 0121e260, 0122a680 / 01229ba8, 0x01375550 ConstantFPS with 0121f260 / 0121f7e0).

## Coordinator holds (end of round 6)
- Do not stage 0x008E0780, 0x0090FB60, 0x00BFD290 until agent A's P4A_C7I (queued at f81499a865) lands; then rebase onto it.
