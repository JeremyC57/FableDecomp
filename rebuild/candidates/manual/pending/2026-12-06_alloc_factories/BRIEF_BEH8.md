# Agent BEH8 (2026-12-06): the behaviour lane after BEH7

You replace agent BEH7 (context ran out; its pca run and 52 R1 inline Allocs landed, commit fa5a56ef30 = your worktree HEAD). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH7.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH8`). Workspace
   `$S/w23/agentBEH8` (write only there); worktree `$S/w23/wt_BEH8` (FABLE_ROOT, read-only; its manifest carries the unlanded rows).
2. **`$S/w23/agentBEH7/NOTES.md`** (the R1 implicit-ctor recipe, the vftable gate, the intermediate-base trap) and its tools (`vtgate.py`,
   `mknohdr_inl.py`, ...), read-only: copy what you use. Also `$S/w23/agentBEH7/HELD.tsv` (the 57 inline rows not landed, by reason).
3. `rebuild/candidates/manual/batches/2026-12-06_landing_beh7_pca/README.md` (rulings 1-5 on BEH7's questions) and the other `landing_beh*` records.

## Rules you inherit
- **R1** (owner): default ctors the way retail does them; the implicit form, /Os, `return new C;`, base ctor kept out of line via the base
  header's real-member branch; the vftable gate on every inline row. `#ifndef ..._R1_IMPLICIT_CTOR` wrappers are the accepted add-only form.
- A vftable slot pointing at a landed stand-in holds the row until the stand-in is respelt; slot-0 `??_G` NOADDR entries are accepted.
- NF532-4 / RN-W2B-1 / R-WFB1-AMBIG as in BRIEF_BEH7. Table verbs `add` / `delete` / `replace` / `rewitness`; HAND lines for outside witnesses.
- Header sets as before; DEF5 runs at the same time (def headers, CWorld / CPlayer / CTCInventory* / NUISystem_*).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The 40 NOT_ATTEMPTED and 4 NOT_DONE inline rows** of BEH7's HELD.tsv (mostly intermediate bases), smallest first.
2. **The 13 rows held on vftable-slot stand-ins:** respell runs for those stand-ins (`PRIORITY beh7` lines in NAME_FIXES_QUEUE.tsv; BEH7
   NAME_FIXES.tsv), then the rows as BEST AFTER batches. The 20 slot-0 `??_G` respells may ride in the same runs where they share a unit.
3. **The 7 CThing-family Allocs and 0x0052AD00 CThingMarker::Alloc:** both PDBs mark these ctors user-declared, so declare them with the PDB
   access (R1).
4. BackAwayUpdate 0x00986830 (pca landed), HeroTitleAtHero / ToSelf IsRunnable, MarriageCommentUpdate; 0x008BB6F0's self (`PRIORITY beh7`).
5. Nested entity-script Allocs in-class, then the ~50 level-script members.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, the vftable gate for inline rows; hdrcheck2
`=same`. land_check pre run by you; no git; write only under `$A`; kill only your own PIDs; wait while `$S/LANDING_IN_PROGRESS` exists. Hand
back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv. End with a short report.
