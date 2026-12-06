# Agent BEH9 (2026-12-06): the behaviour lane after BEH8

You replace agent BEH8 (context ran out; 20 of its 24 matched rows landed, `batches/2026-12-06_landing_beh8_b1`; your worktree HEAD is that
commit). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH8.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH9`). Workspace
   `$S/w23/agentBEH9` (write only there); worktree `$S/w23/wt_BEH9` (FABLE_ROOT, read-only; its manifest carries the unlanded rows).
2. **`$S/w23/agentBEH8/NOTES.md`** (the intermediate-base recipe, `qchk.sh`, `gcheck.py`, `vopt.py`, `realmem.py`) and **`HELD.tsv`** (36 held,
   2 not done), read-only: copy what you use. Also `$S/w23/agentBEH7/NOTES.md` (R1 recipe, vtgate).
3. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh8_b1/README.md`**: rulings 1-10 on BEH8's questions, including two new ones.

## Rules you inherit
- **R1** (owner): default ctors the way retail does them; implicit form, /Os, `return new C;`, base ctor kept out of line via the base header's
  real-member branch; `#ifndef ..._R1_IMPLICIT_CTOR` wrappers are the accepted add-only form (also on CG copy ctors / dtors, ruling 2).
- **Ruling 9 (new): every `??_7` a row's object emits, base vftables included, may relocate only to a PDB-set name, a bound name, a landed
  `// Leaf:` or a `??_G` / `??_E`.** BEH7's vtgate checks only the row class's vftable; extend it (llvm-objdump -r over every `??_7` section)
  and run it on every inline row.
- NF532-4 / RN-W2B-1 / R-WFB1-AMBIG / R524-1 (NOADDR may land) as before. Table verbs `add` / `delete` / `replace` / `rewitness`; HAND lines for
  outside witnesses. One PDB set = proven name (owner, 2026-11-30); check all three sets (Ego_r, FableWin, egod_carved) before calling a name
  unfound (BEH8 missed the FableWin template ctor, ruling 3).
- Header sets as before; DEF6 runs at the same time (def headers, CWorld / CPlayer / CTCInventory* / NUISystem_*).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The four Hover rows** 0x0090295A HoverWander, 0x009029C6 HoverKeepInArea, 0x0090297E HoverAttack, 0x009029EA HoverAttackArea (BEH8 b3,
   held at landing by ruling 9): an add-only opt-in in CAIStateGroup_EnemyCreatureBase.h's `_VSLOTS` branch declaring slot 20
   `virtual bool IsCombatStateGroup() const = 0;` (retail 0x0128B8BC slot 20 = `_purecall` 0x00BFEA08; FableWin LF_ONEMETHOD pure), then
   regrade with the extended gate. Check the landed `_VSLOTS` includers stay `=same`.
2. **The `PRIORITY beh8` respells** (NAME_FIXES_QUEUE.tsv, 54 lines: BEH8's 52, 0x008FE95B onto FableWin's protected template ctor
   `??0?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE@XZ`, 0x0093D720 OnReadyToAttack `UAE` -> `MAE` with its two vftable
   referrers 0x00902392 / 0x00902DB9). Group them by header into runs; then the rows they unblock as BEST AFTER batches (PerformAction
   0x00902021, and BEH8's 23 stand-in-slot rows).
3. **0x009032BC JackOfBladesStage3::Alloc** (NF532-4 hold: prove the gained copy byte-identical or find a form without it).
4. **0x0052AD00 CThingMarker::Alloc** (ruling 5: hash its `??_7` COMDATs against the landed 0x0083D460 object) and **0x004CD4D0 CThing::Alloc**
   (ruling 6: name 0x00A36F70 first, all three PDB sets, FSE, EgoCore; else a best-guess name plus a `descriptive_names.tsv` line).
5. BackAwayUpdate 0x00986830, HeroTitleAtHero / ToSelf IsRunnable 0x009856C0 / 0x00985890, MarriageCommentUpdate 0x00985A60; then nested
   entity-script Allocs in-class and the level-script members.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, the extended vftable gate; hdrcheck2 `=same`.
land_check pre run by you; no git; write only under `$A`; kill only your own PIDs; wait while `$S/LANDING_IN_PROGRESS` exists. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv. End with a short report.
