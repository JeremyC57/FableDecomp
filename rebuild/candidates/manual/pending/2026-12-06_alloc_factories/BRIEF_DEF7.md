# Agent DEF7 (2026-12-06): the def lane after DEF6

You replace agent DEF6 (its 7 rows landed, `batches/2026-12-06_landing_def6_b1`; your worktree HEAD is that commit). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF6.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF7`). Workspace
   `$S/w23/agentDEF7` (write only there); worktree `$S/w23/wt_DEF7` (FABLE_ROOT, read-only; its manifest carries the unlanded rows).
2. **`$S/w23/agentDEF6/`** (NOTES.md, HELD.tsv, gen/: vtgate.py with the every-`??_7` check, cl1.sh, ctor0.sh), read-only: copy what you use.
   Also `$S/w23/agentDEF5/` and `$S/w23/agentDEF3/` NOTES (the 0x013B8A98 census).
3. **`rebuild/candidates/manual/batches/2026-12-06_landing_def6_b1/README.md`** (rulings 1-2) and `2026-12-06_landing_beh8_b1/README.md`
   (ruling 9: every emitted `??_7`, base vftables included, may relocate only to PDB-set / bound / landed names or `??_G` / `??_E`).

## Rules you inherit
R1; NF532-4 with the byte-identity waiver; RN-W2B-1 / RN-DEF3-1 / RN-DEF4-1; R-WFB1-AMBIG; R524-1 (a slot-0 `??_G` NOADDR may land; any other
vftable slot over a landed stand-in holds the row until the stand-in is respelt); ruling 9. One PDB set = a proven name: check Ego_r,
FableWin and egod_carved before calling a name unfound. Table verbs `add` / `delete` / `replace` / `rewitness`; HAND lines for outside witnesses.
**Header set:** the def headers as before, plus (coordinator grant, 2026-12-06) exactly these six from the BEH set, for the respells in
item 1 only: CCreatureAction_ActivateZTarget.h, CCreatureAction_SheatheItemToInventory.h, CCreatureAction_HeroRangedWeaponUseDummy (where
it is modelled), CCombatAction_ControlledStrafeJump.h, CCreatureAction_UnsheatheItemFromInventory.h, CCreatureAction_UseObject.h. BEH9 runs at
the same time and has been told to leave those six alone; touch no other BEH header (ask in HEADER_REQUESTS.tsv).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The `PRIORITY def9` respells** (NAME_FIXES_QUEUE.tsv, 10 lines) as runs grouped by header: the CUIIconsDef / CHeroPostcardGeneratorDef
   stand-ins 0x00431DD0 / 0x00431C20 / 0x00456948, then 0x00432E00 CUIIconsDef::Alloc BEST AFTER; the reference-form ctors 0x00842460 /
   0x0069FFD0 / 0x0062E9B0 / 0x0085C190 and dtors 0x005CC091 (its table lines need a `replace`, QAE -> UAE) / 0x006290E0, then the CWorld
   rows they unblock (0x0062AE50, 0x0062CA20, 0x0062D190, 0x0062D3D0, 0x0062BB70, 0x0062B8E0, 0x0062B5B0) as BEST AFTER batches;
   0x013B8B04 one spelling (verify from the declaring type first).
2. **0x0062CBB0** (its blocker 0x0062E840 has landed).
3. **0x00404C70 CIME::ProcessWinMessage** (ruling 2): the DXUT ImeUi callees 0x00CB48A0 ImeUi_ProcessMessage and 0x00CB3570
   ImeUi_ToggleLanguageBar are ordinary rows; name them from the DirectX SDK's `ImeUi.h` / `ImeUi.cpp` (linkage and signature as the SDK
   declares them; the catalog name is the second source), author them as C++, then the row.
4. 0x0062A180 (0x00661E80 IsInMelee and its other callees), 0x0062AA70 / 0x0062AB00 (name 0x00746EB0 first).
5. **0x013B8A98, the rest** (`PRIORITY def7`) and 0x013B8AAC (`PRIORITY def8`), then the R1 follow-up (def side), as in BRIEF_DEF6.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, the every-`??_7` vftable gate; hdrcheck2
`=same`. land_check pre run by you for every respell run; no git; write only under `$A`; kill only your own PIDs; wait while
`$S/LANDING_IN_PROGRESS` exists. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv.
End with a short report.
