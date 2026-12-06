# Agent BEH4 (2026-12-06): the behaviour lane's held and remaining tier-1b rows

You continue after agent BEH3 (context ran out; its b1 landed as `batches/2026-12-06_landing_beh3_b1`). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH2.md`, `BRIEF_BEH3.md` (this folder; `<YOU>` = `BEH4`). Workspace `$S/w23/agentBEH4`
   (write only there); worktree `$S/w23/wt_BEH4` (FABLE_ROOT, read-only; HEAD 910a975ff6, its manifest carries the unlanded pool + tier-1 +
   tier-1b rows).
2. Read-only, copy what you use: `$S/w23/agentBEH3/` (NOTES.md, tools/, batches/b2 and b3, HELD.tsv, HEADER_REQUESTS.tsv),
   `$S/w23/agentBEH2/NOTES.md` + tools/, `$S/w23/agentBEH/NOTES.md` + tools/ (scriptform.py, the AUTH30 in-class script form).
3. The landed records `rebuild/candidates/manual/batches/2026-12-06_landing_beh*` (coordinator rulings), especially
   `2026-12-06_landing_beh3_b1/README.md` and its `NESTED_ALLOC_FORM.md`, and `rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md`
   (land_scripted run hand-back shape).

## Rulings you inherit
- Nested entity-script `Alloc`s (`NScript::<Script>::<Entity>::Alloc`) take the **in-class** form (AUTH30 R2 / nf88), like level-script
  Allocs: FableWin marks 581 of 581 inline. Level-script members (WatchFor* etc.) likewise in-class (WaitForBoasts ruling).
- Including a header outside your set unchanged is fine; only edits are governed by the header sets. Do NOT edit DEF's headers
  (engine/*Def.h, CDefClassBase.h, CSubDefClassBase.h, CParentDefClassBase.h, CTCInventoryTrade.h, CConsole*.h, CStringParser.h,
  CGameCameraManager.h, CTCPhotojournalCapture.h, CTCInGameMenu.h, NGlobalConsole.h, CGenericVar.h, CAInputProcess.h) nor
  engine/CCreatureAction_SpiritAttack.h / CCreatureAction_LearnExpression.h (DEF's round-six respell runs).
- R1 (declared vs compiler-generated default ctors) is still open: hold inline-ctor Allocs (e.g. 0x0052AD00 CThingMarker::Alloc).
- Held, do not touch: u3 0x00848730 + 0x0073FCE0 + 0x00742710 (RN-W2B-1); 0x00740340 + 0x00742850 (T3 nf455 b2h).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x0097DCB0 respell run** (queued `land1011bb`): self to `?AIAction_PerformActionTargetFaceAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn
   @@ABVCCreatureActionBase@@V?$CIntelligentPointer@$$CBVCThing@@@@_N@Z` (Ego_r + FableWin), with every landed binder that must follow.
   One land_scripted run, `land_check.py pre <run> --claim BEH --work $A/lc/<run>` run by you from the repo root (read-only; wait while
   `$S/LANDING_IN_PROGRESS` exists), tracker dry run with EXPECTED_MOVES. Then BEH3's b2 (17 rows, `$S/w23/agentBEH3/batches/b2`) regraded
   against the run, plus the 8 larger OpinionReactionRoot updates that call 0x0097DCB0, as batches marked BEST AFTER <run>.
2. **Nested entity-script Allocs in the in-class form:** BEH3's b3 four (CBodyGuard 0x00E5DD60, CTeamSpawn 0x00DCD0E0, CDarkwoodTrader
   0x00E015F0, CBriarRose 0x00D9E8B0) redone in-class through the shared headers, then the other 13 (BEH3 NOTES). CHTG_Audience
   0x00D720E0 needs the ctor respell 0x00D72160 (`PRIORITY beh3` in NAME_FIXES_QUEUE.tsv) as a run first.
3. **engine/CTCWife.h** declarations for WantsNiceGift 0x006CEEF0 / GetAppearanceChangedNoticed 0x006CED50 (BEH3 HEADER_REQUESTS), then
   0x00986140 WifeGiftWantedIsRunnable and 0x00985E90 WifeClothingIsRunnable; and HeroTitleAtHero / HeroTitleToSelf IsRunnable.
4. **New CCreatureAction headers DEF requested** (BEH's set): engine/CCreatureAction_Talk.h (RTTI : CCreatureActionBase; ctor 0x0062E020,
   Ego_r `??0CCreatureAction_Talk@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z`), CCreatureAction_ThrowGameObject.h,
   CCreatureAction_GiveItemToThing.h: retail layout from `struct_layouts_egor.tsv`, a new header prints NEW in hdrcheck2. These unblock
   DEF's held 0x0062A920, 0x006296B0, 0x006297B0, 0x0062A7F0 (you do not author those; list them as unblocked).
5. The 50 level-script members (WatchFor* and others, BEH3 NOTES) in the in-class form, smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check (each external a PDB spelling AND the landed target row's
`// Leaf:` / defined symbol), ppcheck, pk_all on what the leaf calls or reaches. Never run git; write only under `$A`; kill only your
own PIDs. Hand back per batch (`$A/batches/bN/`: rows.tsv, payload.json, vland.log, VERDICTS.tsv, HEADERS_TOUCHED.txt) and per run
(`$A/runs/<name>/`), with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv. End with a short report.
