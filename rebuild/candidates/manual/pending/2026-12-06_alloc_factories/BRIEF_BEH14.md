# Agent BEH14 (2026-12-06): the behaviour lane after BEH13

You replace agent BEH13 (its rsU / b1, rsG and rsW landed, `batches/2026-12-06_landing_beh13_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH13.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH14`). Workspace
   `$S/w23/agentBEH14` (write only there); worktree `$S/w23/wt_BEH14` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh13_b1/README.md`** (rulings 1-3 and the tool correction) and the BEH10-BEH12
   records it builds on.
3. **`$S/w23/agentBEH13/`** (NOTES.md, R522_7.tsv, tools/: revinc.py for transitive includers, pp1.sh, land_check_noclaim.py) and the earlier
   BEH tools, read-only. Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, **symeq.py**).

## Rules you inherit
As BRIEF_BEH13. **NF532-4 identity proofs use `symeq.py`** (llvm-objdump -d -r of the symbol in both objects; never a section-number hash).
For a widely included base header (CThing.h, CAIStateGroupBase.h), prove a change with revinc.py's transitive includers, or show the whole
diff sits inside new `#ifdef`s that nothing in the repo defines. Header set: the BEH set plus CClassFactory.h, CThing.h and **CClass.h**
(granted for the CThing vftable work), minus the def lane's granted headers. DEF10 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The CThing vftable model** (BEH13 ruling 1): retail's full CThing slot list in the PDB spellings (Save override 0x004C9120 at slot 2;
   respell the made-up / QAE slot owners at slots 3, 15, 18, 36, 41, 43, 44 first, as their own runs), the CClass ctor declaration, then rsC
   0x004C9030 with its binders 0x005296B0 / 0x008385B0 as the T3 ports nf374 / nf437 (close those lines on the shared header).
   0x013B8A20 `?NoThings@CThing@@2JA` (`PRIORITY beh13`, verify first).
2. **0x00970610 / 0x0095B280** full local-model ports (CAIBrain / CWorld / CThing onto the engine headers; GetCreature opt-in), then the Cover
   Allocs and HoverHornetQueen.
3. The MinionSitAtWork local declarers 0x0090F770 / 0x0090FBF0 onto the new header; 0x00934920 (RN564-2); CThingMarker 0x0052AD00 /
   0x0083D460; JackOfBladesStage3 0x009032BC; BackAway / HeroTitle / Marriage; nested entity-script Allocs in-class.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof above. Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check pre run by you. **Every** grade, compile and land_check
call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. No git; write only under `$A`; kill only your own PIDs. Hand back
per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a
short report.
