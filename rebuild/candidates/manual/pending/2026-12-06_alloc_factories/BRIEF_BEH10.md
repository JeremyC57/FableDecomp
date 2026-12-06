# Agent BEH10 (2026-12-06): the behaviour lane after BEH9

You replace agent BEH9 (context ran out; its b1, rs1 and b3 landed: `batches/2026-12-06_landing_beh9_{b1,rs1,b3}`; your worktree HEAD is that
commit). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH9.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH10`). Workspace
   `$S/w23/agentBEH10` (write only there); worktree `$S/w23/wt_BEH10` (FABLE_ROOT, read-only; its manifest carries the unlanded rows).
2. **`$S/w23/agentBEH9/`** (NOTES.md, HELD.tsv, CLASSIFY.tsv, tools/: vtgate2.py with `VTG_EXTRA`, pdbq.sh, vft.py; runs/rs1 as the run
   format), read-only: copy what you use. Also `$S/w23/agentBEH8/NOTES.md` (the intermediate-base recipe).
3. **The rulings:** `batches/2026-12-06_landing_beh9_b3/README.md` (1-3) and `2026-12-06_landing_beh9_rs1/README.md`.

## Rules you inherit
R1; ruling 9 (every emitted `??_7`, base vftables included, relocates only to PDB-set / bound / landed names or `??_G` / `??_E`; vtgate2.py);
NF532-4 with the identity waiver (pick-any function copies only, not vftable content); RN-W2B-1; R-WFB1-AMBIG; R524-1 (slot-0 `??_G` NOADDR
may land; any other slot over a stand-in holds the row). One PDB set = a proven name. **A row named in T3_PORT_QUEUE.tsv is held** unless
the run is that T3 port. Hand respell runs in land_scripted format with `EXPECTED_MOVES.tsv` written from a `naming_status --dump-rec` of your
worktree, and run `land_check pre` yourself. Table verbs `add` / `delete` / `replace` / `rewitness`; HAND lines for outside witnesses.
**Header set:** the BEH set as before, except the six headers granted to DEF7 (BRIEF_DEF7.md), which DEF7 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The other 41 `PRIORITY beh8` respells** (NAME_FIXES_QUEUE.tsv lines without a done / held marker), grouped by header into runs: the
   `_Methods` / `_Retail` alias classes (header opt-in), the free-function stand-ins, the InitStateGroup parameter types, the 17 `??_G` /
   `??1` lines, 0x0093D720 OnReadyToAttack (`UAE` -> `MAE`, with 0x00902392 / 0x00902DB9 as binders), 0x008FE95B onto FableWin's
   `??0?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE@XZ`, 0x0096C870 (then EatAtTavern 0x00902C83). The 3 `?M@S@@` lines with no
   PDB name: resolve the owning class from the vftable that first holds the address, else a best-guess name with a descriptive line.
   Then the rows they unblock as BEST AFTER batches (BEH8 HELD.tsv's stand-in-slot rows, PerformAction 0x00902021).
2. **0x00A36F70** (`PRIORITY beh9`): respell to `?CanAllocateClassInfo@CClassFactory@@QBE_N_N@Z` with a table `replace`; then **0x004CD4D0
   CThing::Alloc** by b3 ruling 2 (FableWin inline flag on `??2CThing@@KIPAXI_N@Z`: inline -> CThing.h opt-in; else the unit form with
   0x004C7380 as owner).
3. **CThingMarker** (b3 ruling 1): its virtual model to retail's full slot list, then 0x0083D460 Create + 0x0052AD00 Alloc together.
4. 0x009032BC JackOfBladesStage3 (NF532-4), BackAwayUpdate 0x00986830, HeroTitleAtHero / ToSelf 0x009856C0 / 0x00985890,
   MarriageCommentUpdate 0x00985A60; then nested entity-script Allocs in-class and the level-script members.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same`. No git; write
only under `$A`; kill only your own PIDs; wait while `$S/LANDING_IN_PROGRESS` exists. Hand back per run and per batch with NOTES.md,
RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv. End with a short report.
