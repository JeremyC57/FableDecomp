# Agent DEF18 (2026-12-06): the def lane after DEF17 (worktree $S/w23/wt_DEF18, HEAD 1e7af89edf)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/def19 | 0x00678250 self -> Ego_r + FableWin `?TransferBinaryOut@?$CPersistTraits@V?$list@PAVCReactionMatch@@V?$allocator@..@std@@@std@@@@QAEXAAVCDataOutputStream@@ABV..@Z`; 0x004AC800 ~COpinionReactionManager onto engine/COpinionReactionManager.h + TABLE_CHANGES delete x2 + header diff | **READY**: RM PASS strict x2, pk 0 NEQ x2, relsym 0, vtgate2 OK, hdrcheck2 =same (only the new macro DIFF), 34 includers 0 differing, land_check pre: claim-only FAIL, rest PASS; EXPECTED_MOVES 2 |
| runs/vp2 | 0x013B8AAC campaign run 2 (def8) + 0x0041DA2D's def7 spelling: 0x0053E950, 0x0053FC10, 0x0053FC20, 0x0053FC30, 0x0053EBF0, 0x0041DA2D + TABLE_CHANGES delete x5 + DESCRIPTIVE_NAMES delete x1 + two header diffs | **READY**: RM PASS strict x6 (3 were HEADER_POLICY at HEAD), pk 0 NEQ x6, relsym 0, vtgate 0 unbound (vtgate2: no MI form; by-hand slot diff empty), hdrcheck2 =same, 371 includers 0 differing, land_check rest PASS; EXPECTED_MOVES 1 (0x013B8AAC agree_descriptive -> agree_pdb) |
| held | 0x0062A180 + quest-script rows (not run, context), 0x0062AE50 / 0x0062D190 (no new lever), 0x0062B8E0 / BB70 / CBB0 and 0x0040EFB0 (as DEF17) | HELD.tsv |

I ran no git command, wrote only under $A, killed no process (all waits were on my own PIDs or on LANDING_IN_PROGRESS), and every grade /
compile / land_check waited while LANDING_IN_PROGRESS existed (BEH21 landed during my first compile). One near-miss: cl1.sh with a relative
output path; it did not write into the worktree (checked).

**Landing order:** runs/def19 (one commit: 2 rows, COpinionReactionManager_DTOR.diff, TABLE_CHANGES). Then runs/vp2 as one commit and one unit (UNITS.tsv unit `vp2` x6; 6 rows, the
two NUISystem header diffs, TABLE_CHANGES 5 deletes, the HAND_TABLE_CHANGES descriptive_names delete, the derived line). They are independent (no shared row, header or
table line).

**Headers:** COpinionReactionManager.h (granted). NUISystem_CScrollingViewport.h and NUISystem_CManager.h are not in my set; I checked BRIEF_BEH21.md
(BEH set: CAIStateGroup* / NCreatureMode* / CTCCreatureModeManager* / NScript* / CScript* / CThing* + CThingGameObject / CThingVillage /
CClassFactory / CEnginePrimitivePrepareInfo): neither is there, so I edited them add-only (README rule) and hand back unified diffs. Each diff was
made against the worktree copy, which equals the main tree copy at hand-back.

**T3_PORT_QUEUE:** no line keyed on any run address. runs/vp2 touches nf480 lines 3123 / 3125 (family; 0x0053FC30 in their row lists: made-up
sub-vftable bases): 0x0053FC30 now emits the shared header's ??_7 spellings and its three made-up vftable binder lines are deleted; the family
lines stay open (other rows). runs/def19 completes DEF17's NAME_FIXES 2 / 3 (0x00678250 self, ??1CReactionMatchList).

## Findings / recipes
- **~COpinionReactionManager needs no list opt-in.** With the shared header's STLport lists and default inlining, VC7.1 keeps the reaction list's
  whole ~_List_base<CReactionMatch*> out of line (0x004AB420, clear inlined in it) and inlines the opinion-source list's ~list / ~_List_base around
  an out-of-line clear (0x0043F230, the head reloaded and null-tested before free): retail's exact shape, first compile.
- **PDB method attributes:** llvm-pdbutil cannot read the raw PDBs ("Too many directory blocks"); agentBEH/pdbq/{Ego_r,FableWin}_types.txt are the
  repacked dumps, and gen/pdbcls.py reads them (`pdbcls.py <types.txt> <Class>`).
- **0x0053FC30 (??_G) is the dtor TU:** compiling 0x0053E950's source emits ??_G with the destructor inlined, byte-shape equal to retail; no factory
  needed. Same for any ??_G whose class has an out-of-line virtual dtor row on a shared header.
- **0x0041DA2D:** the shared NUISystem headers carry every virtual it calls: CDraggable::IsDragged (NUISystem_CScrollBar.h slot 150), CList::GetScrollBar,
  CComponent slot 33 = ChangeTargetPositionDelta (the old row-local model called slot 33 "ChangePositionDelta", the header's slot 32). cmpfn strips
  displacements: compare `[reg+0x..]` operands separately (they caught the slot-32/33 miss). Header includes before a row's `#pragma optimize`
  keep inline COMDATs at /O2 /Oy (pk caught two iterator COMDATs built /Os with frame pointers).
- **FABLE_STATIC_ASSERT moves with its line:** an opt-in above it changes every includer's preprocessed output (typedef name); pin with
  FABLE_STATIC_ASSERT_AT(<old line>, ...).
- **vtgate2** stops on multiple-inheritance vftables ("BAD unhandled vftable form", HEAD objects too); compare the ??_7 relocation lists by hand.
- gen/ = DEF17's set retargeted (agentDEF18, wt_DEF18). trk/ deleted after measuring (moves kept in runs/*/evidence/TRACKER_MOVES.txt).

## Next (0x013B8A98 campaign)
0x013B8AAC is done with vp2. 0x013B8A98 keeps 11 spellings: run 3 (list registry: 0x00536A30, 0x0053852B, 0x0053B7F0, 0x00587A41, 0x0053673B,
0x005367F3, 0x0053D200, 0x0053DDD0), run 4 (front end: 0x0047E07F, 0x0059C8AE, 0x00621720, 0x00621C80), run 5 (2V: 0x0053A0A1, 0x0053B321, 0x00549440,
0x00555CF0, 0x0041E6D3, plus 0x0056BE00 / 0x00625ED0). The 0x0041DA2D recipe (FABLE_RETAIL_CLIST + FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT,
GetPreviousSelected) is the template for the list ports.
- **Re-measured after review:** def19's moves hold with only its own derived line (~_List_base -> 004ab420); vp2's hold with SELF_SYMBOLS applied
  (5 of its 6 addresses had no self_symbols line at HEAD). Other includers of NUISystem_CScrollingViewport.h (0x0041D21B, 0x0053F1C0) compiled: no
  viewport-global symbol. Follow-up: make the Ego_d static the header's default path once vp2 lands (the #else path keeps the made-up extern).
