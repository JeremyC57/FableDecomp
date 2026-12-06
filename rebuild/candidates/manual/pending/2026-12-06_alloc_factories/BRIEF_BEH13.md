# Agent BEH13 (2026-12-06): the behaviour lane after BEH12

You replace agent BEH12 (its rsG / rsA and b1 / b2 landed, `batches/2026-12-06_landing_beh12_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH12.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH13`). Workspace
   `$S/w23/agentBEH13` (write only there); worktree `$S/w23/wt_BEH13` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh12_b1/README.md`** (rulings 1-3), `2026-12-06_landing_beh11_rsP/README.md`
   (1-4), `2026-12-06_landing_beh10_rsA/README.md` (0-7).
3. **`$S/w23/agentBEH12/`** (NOTES.md, HELD.tsv, batches/held/src, runs/rsC, tools/), and BEH10 / BEH11's tools, read-only. Shared
   coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py).

## Rules you inherit
As BRIEF_BEH12 (R522-7 with rename / port per row in R522_7.tsv; ruling 9 with vtgate2 on every emitted `??_7`; NF532-4 with the identity
waiver: run the COMDAT hash yourself for every gained NEQ pick-any copy at a table address and name the landed object that carries the same
copy; RN564-2; R-WFB1-AMBIG; R524-1; one PDB set = proven; T3-named rows held unless your run is that port; no made-up name where a PDB name
exists). Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check pre run by you. **Every** grade, compile and land_check call waits
while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: the BEH set plus CClassFactory.h and CThing.h, minus the def
lane's granted headers. DEF10 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The CThing unit:** CThing::Alloc 0x004CD4D0 in-class through a CThing.h opt-in (FableWin marks it inline; one attempt, else the unit
   form with 0x004C7380 as owner), 0x004CA1D0 CThing::Create's local CThing model ported, and rsC 0x004C9030 (access) with its QAE binders
   0x005296B0 / 0x008385B0, as one unit. The only code-pointer reference to 0x004CD4D0 is InitThingTypes 0x00522A20.
2. **0x00917050 / 0x009170B0:** binder 0x00917130 still binds the made-up `GetPLogPile` / `GetPBonfire`; the respell changes a return type, so
   it is a ThrowLogsOnFire.h port (add-only), removing the two made-up spellings from the table.
3. The Clean / CleanHouse `??_G` thin rows 0x008FFF58 / 0x008FFF18 (`PRIORITY beh12`), 0x008FF29F MinionSitAtWork `??_G` (fix the short
   landed ctor vftable first), and the other `PRIORITY beh10` / `beh11` / `beh12` lines.
4. 0x00970610 / 0x0095B280 full local-model ports (then the Cover Allocs, HoverHornetQueen); 0x00934920 (RN564-2); CThingMarker;
   JackOfBladesStage3; BackAway / HeroTitle / Marriage; the T3 ports that gate GameMaster 0x009025C7 (0x0094C850) and SitOutside 0x00902D95
   (0x00939060) if you can do them as those T3 ports.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus a
preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own PIDs. Hand back per run and
per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
