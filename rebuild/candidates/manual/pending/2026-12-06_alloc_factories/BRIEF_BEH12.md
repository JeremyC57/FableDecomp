# Agent BEH12 (2026-12-06): the behaviour lane after BEH11

You replace agent BEH11 (its rsP / rsQ / rsT landed, `batches/2026-12-06_landing_beh11_*`; your worktree HEAD is that commit). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH11.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH12`). Workspace
   `$S/w23/agentBEH12` (write only there); worktree `$S/w23/wt_BEH12` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh11_rsP/README.md`** (rulings 1-4) and `2026-12-06_landing_beh10_rsA/README.md`
   (rulings 0-7).
3. **`$S/w23/agentBEH11/`** (NOTES.md incl. the census of rows that still declare the new-header classes locally, runs/, tools/) and
   `$S/w23/agentBEH10/` (HELD.tsv, tools/vtgate2.py, holds.py, trksim.sh), read-only: copy what you use.

## Rules you inherit
As BRIEF_BEH11: R522-7 (rename = name / access / qualifiers only; anything more is a port onto the shared header; state rename or port per
row), ruling 9 (vtgate2 on every emitted `??_7`; the new virtual models of GameMaster / PodiumEmoteNeutral / MinionSitAtHome / Clean /
EatAtTable have not yet been through it, so the first Alloc on each must pass), NF532-4 with the identity waiver, RN564-2, R-WFB1-AMBIG,
R524-1, one PDB set = proven, T3-named rows held unless your run is that port. New headers for classes without one are accepted when built
from the PDB (Ego_r layout, PDB spellings, size assert, evidence lines). Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check
pre run by you. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small (the
disk filled once today): delete your own grade dirs once recorded. Header set: the BEH set plus CClassFactory.h and CThing.h, minus the six
granted to the def lane. DEF9 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The Allocs the new headers unblock:** GameMaster 0x009025C7 (its 0x0094C850 is T3-held: check), EatAtHome 0x00902E99, LightWorkCandle,
   SitOnSeat, SitOutside, the Clean / CleanHouse Allocs (after `PRIORITY beh11` 0x00917A10 / 0x00917AF0), with BEH8's intermediate-base
   recipe and R1 for each ctor.
2. **`PRIORITY beh10` / `beh11` respells:** 0x008FEB97 GoToBed `??_G` and the four `??_G` stand-ins (rsG form), 0x00917050 / 0x009170B0
   (`GetPLogPile` / `GetPBonfire` are made up; the PDB names are bound now), 0x004C9030 ctor access, 0x00917A10, 0x00917AF0.
3. **The CThing unit:** CThing::Alloc 0x004CD4D0 in-class through a CThing.h opt-in (one attempt, else the unit form), with 0x004CA1D0's local
   CThing model ported in the same unit.
4. 0x00970610 / 0x0095B280 full local-model ports (then the Cover Allocs and HoverHornetQueen); 0x00934920 (RN564-2); the remaining
   `PRIORITY beh8` lines; CThingMarker; JackOfBladesStage3; BackAway / HeroTitle / Marriage.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus a
preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own PIDs. Hand back per run and
per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
