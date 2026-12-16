# PLAN4 agent A: state, round 9 (2026-12-16; paused between kits for context)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round8.md .. _round2.
Worktree wt_p4a9 removed at handback. To resume: fetch, `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a10 origin/FullDecomp`, then
`sed s/wt_p4a9/wt_p4a10/` on gate9.sh -> gate10.sh, vft2/env9.sh -> env10.sh, c7a/cmpall.sh + f1a/cmpall.sh + c7h/cmpall.sh (source env9),
c7/*.py and f1a/edit.py (W default).

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_F1A | 0bf15a0f89 | PASS run 2 on 2b948622ee (no kit file changed to 641c2ebe6e) | 30 (agree_unverified -> agree_pdb) | pushed; reported to main |

Run 1 lesson: rows with pre-existing local models of headered classes fail strict-header regrade (HEADER_POLICY) unless listed in
HDR_AS_HEAD.txt (cfg/hdr_as_head.txt); 1e decides the gain (0). Always fill hdr_as_head.txt with every row.

## Rulings received this round
- C7-H1 (option b): one kit P4A_C7H claims CGameEventPackageSet.h, CEnginePrimitiveManagerRepeatedZSprites.h, CEnginePrimitiveRenderer2D.h,
  CAIStateGroup_ApprenticeHero.h, CThingDeadCreature.h (claims on origin 5b293aed18 / 9fefddcbf8). Each header independently droppable (4b change or
  NEQ -> T3 line). Declarations exactly the PDB's. Deferred with one T3 line each in C7H's T3_ADD: CDataOutputStream.h (503 includers, SPixelFormat
  16 v CPixelFormat 4 -> identity list), CTCActivationReceptorBase.h (new virtual not add-only -> vftable unit), CNavQuadTree.h (one row),
  CLandscapeBackgroundTreeNode.h (one row, model port). C7B (<5) folds into C7H.
- P4B_EP9 landed 641c2ebe6e: the three home ctors' vtgate2 thin-row fix is UNBLOCKED (gate on a tip >= 641c2ebe6e). I told main: files disjoint
  from B's GScratchBuffer thunk 0x0122A9F0 kit (both only #include initializer 0x01224270); whichever lands second regates.

## C7H probes (lane only, c7h/new, cmpall EQ against HEAD at 2b948622ee) -- 4 selves, so still under 5: add rows before staging
- 0x007EDB80 -> ?IsWallMountTargeted@CTCCarriedActionUseFish@@IBE_NABVCThing@@@Z (FindEntry made const); binders 0x007EDBE0 (protected decl),
  0x007EDCD0 (protected decl, call `(const CThing&)*user`). EQ 3/3. Tables: replace QBE_NABV line (witness 007edbe0) -> new; delete the
  QAE_NPAVCThingCreatureBase line (witness 007edcd0). Note symdiff: row-local inline ?FindEntry@CThing@@QAE.. -> QBE (pick-any helper).
- 0x007DFF90 -> ?StartTeleporting@CTCTeleporter@@AAEXAAVCThingPlayerCreature@@@Z (fwd-decl CThingPlayerCreature, `CThing& hero = (CThing&)player`);
  binders 0x007DF6A0 (friend class CTCWallMountEffects + private decl, `*(CThingPlayerCreature*)hero`), 0x007E00D0 (private decl, `*hero` x2).
  EQ 3/3. Table: replace ?StartTeleporting@CTCTeleporter@@QAEXPAVCThingPlayerCreature@@@Z (witness 007df6a0) -> new.
- 0x009E4AE0 -> ?DriveExists@CDriveManager@@QAE?AW4EDriveReturn@@G@Z (catalog flags '/O2 /Oy /W3 /GS': no /Zc:wchar_t, so `G` not the hint's
  `_W`; the binder 0x009E4DA0's table line already has this spelling). EQ. Tracker move UNMEASURED (R6b: wchar re-mangling may stay open).
- 0x009F16F0 -> ?AddPackage@CGameEventPackageSet@@QAEXPBVCGameEventPackage@@@Z via new guarded opt-in FABLE_RETAIL_CGAMEEVENTPACKAGESET_ADDPACKAGE
  in engine/CGameEventPackageSet.h (c7h/hdr/; probe copy at c7h/new/engine/ so quoted includes resolve there first); binder 0x004AEAA0
  (const pointer). EQ 2/2. Table: replace the QAEXPAV line (witness 004aeaa0) -> new. Header has 6 includers (4b must show them unchanged).
- Costed and NOT done: 0x00BAA6A0 (default class variant of CEnginePrimitiveManagerRepeatedZSprites.h is GENERATED "do not edit": the
  declaration needs a guarded opt-in inside the generated variant; binder 0x00BABB50 has its own local model: make its BuildBuffers private);
  0x00929F70 / 0x0092A0C0 / 0x0092A220 (GetDummy inlines a static IsDummyTypeLegal copy and calls FindDummy = GetObjectWithScriptName 0x00929FC0
  through the Methods stand-in: moving IsDummyTypeLegal to a member makes two strong definers, EnterCrowdState shape; expensive);
  0x00669230 (needs a port onto engine/CThingDeadCreature.h with KILLER_PASS26: expensive); 0x00B4A670 (unopened);
  0x0075D940 (EnterCrowdState unit with binder 0x0075DAA0: binder's strong noinline stand-in body; the unit TU needs CThing.h GETTC_EXPANDED,
  CIntelligentPointer.h retail branch and the packed CTCBuildingOwned; parent choice open; one round).
  Cheapest way to 5: add 0x00B4A670 (check it) or 0x00BAA6A0.

## F1 left (c7/f1sel_info.tsv, 71 = 9 A + 62 B with check; plus B! 0x00948D40 = the brief's 63rd, held: conflict mark)
- P4A_F1B (next): signature-change rows with binders (from census pairs, not reloc_bindings: e.g. 0x009D52D0 has binders 009d5440 / 009d5970 /
  009d5b60, 0x009385F0 has 0090fdb0 / 009387c0); friend lines need PDB access proof (0x008CFF60 private ctor from CGameScriptThingManager,
  0x009D52D0 from CBankFileAsyncEntry). Rows: 004175e5 0055d4d0 005d9430 006116c0 00662850 006c0810 006ca120 006e0470 00705b00 007234c0
  00723570 0072a620 0072e940 007327b0 007de530 00830260 00843510 008bfa60 008bfac0 008bfb20 008c4f50 008cff60 008e9850 009385f0 009444e0
  00965f30 0098f0f0 009d52d0 009d5970 00a241e0 00a2e860 00a91180 00a92740 00bfb210 (+ check each self exists: 8 rows have no self_symbols line).
- Dropped from F1A (header round needed): 0075d8f0 00661fc0 007e8460 0077b0d0 007d8140 (vptr word in a shared header); 00802420 (const callee);
  00a10720 (`_W`, R6b).

## Exact next step
1. Homes kit (unblocked): 0x00413200 / 0x009F49B0 / 0x009F4A00 as Option S thin rows including initializers 0x01219F00 / 0x01224250 / 0x01224270
   (B measured: GATE2 OK, ??_E bytes EQ (30); 0x00413230 bound to ?ScalarDeletingDestructor@CGame@@QAEPAXI@Z in the table). Includer grep first;
   VT_ACCEPT only if improvement-only; gate on tip >= 641c2ebe6e.
2. P4A_C7H: the 4 probed selves + one or more of the costed rows to reach >= 5; T3_ADD the 4 deferred headers.
3. P4A_F1B.
