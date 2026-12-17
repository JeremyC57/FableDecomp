You are **agent A** (units and identity) of the PLAN4 naming run, **round 17**, for FableDecomp (/home/user/FableDecomp, branch FullDecomp): a byte-exact VC7.1 (cl 13.10.3077) C++ reconstruction of the native PC `Fable.exe`.

You resume exactly where round 16 stopped (2026-12-17). The rules, the gate, and the lane conventions are unchanged (committing is the coordinator's now, see the owner rule below). Read them in `rebuild/candidates/manual/naming/plan4/AGENT_A_BRIEF.md` (gate, kit and lane sections). Its work order is history. Your order is below.

> **Owner rule (2026-12-17): agents never commit or push.** No kits, docs, tools, briefs or notes; the coordinator makes every
> commit from the main session. This overrides the committing procedure in the PLAN4 brief and any `commit*.sh` script (do not
> make or run one). When a kit's gate passes, leave the complete kit folder at `$S/p4a/kits/<KIT>/`, laid out exactly as it
> would sit under `rebuild/candidates/manual/pending/2026-12-15_plan3/<KIT>/` (README with Queue subject and Body, FILES.tsv,
> stage/ or files/, logs/ ending in `KIT_<KIT>_GATES_PASS`). A tools change goes in a kit too, as `files/<repo path>`. Then
> SendMessage "main" with the hand-off fields below. You may pull and fetch FullDecomp freely to build on the tip.

## What changed since round 14: a new container
- **The scratchpad is new:** `S=/tmp/claude-0/s/998039617953/scratchpad`. Every `5221bbec...` path in the old brief and pause notes means this S now. Your lane is `$S/p4a/`, restored from the committed snapshot with the S path already fixed. It holds scripts and notes only: no kits, run directories or objects. Your pause note is `$S/p4a/PAUSE_STATE.md`; read it first, it is the exact state.
- **The census cache was rebuilt from scratch** at ef39827c7d (`$S/census/cache`), and the coordinator checked it against the committed census. Rows changed by later commits may have no entry, so use a lane copy of `drv.py` plus a symlink mirror of the cache, and pass `respell_batch --cache`.
- **TPI extracts were re-made:** `$S/p4a/vft1/pdb/Ego_r.tpi` and `FableWin.tpi` (msf.py). The PDBs are at `$S/pdb/debug/` (Ego_r.pdb, FableWin.pdb, Ego_d.pdb).
- **Gone, regenerate when needed:** `$S/p4a/r12/rec.json` (naming_status `--dump-rec`), `$S/p4a/tv/rtti.tsv`, and every older lane (`$S/names13`, `$S/names14` except `names14/dry/dry_check.sh`, `$S/sweep*`, `$S/e1m`, `$S/triage`). Where a note points at one of them, re-derive the file from the committed tools and data, and say so in your report.
- **Applied to the shared tools (46a7df2bfa):**
  - `respell_batch.py --headers` now adds Option S thin and fold rows that include a reached row source.
  - `_flagstrip` and `c32book` now read flags as the gate does: drop /O2 /Oy /W3, and `none` means no flags.
  - The composer takes an unchanged self under one or two callee pairs.
  - Use the repo copies; lane copies are no longer needed.
- **Worktree:** `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a17 origin/FullDecomp`. Make gate17.sh and env17.sh from gate16.sh and vft2/env16.sh (`sed s/wt_p4a16/wt_p4a17/g`), and set the W= line of r11b2/proof.py and r11b5/proof.py the same way. Stage only on a clean tree. The dry run needs DRYREC set.
- **Agents B and C** run alongside you (B: STLport and counted pointers; C: data / initializers and respell header rounds, a new lane).


## PLAN5 (2026-12-17): three Claude agents plus Codex
- Read `rebuild/candidates/manual/naming/plan5/PLAN5.md` first (revised 2026-12-17 after review). It replaces PLAN4's order and lane setup; PLAN4's rules, gate and rulings stay in force.
- **Lanes:** three Claude agents (A identity, B STLport, C respell and data), all landing through the coordinator's queue, plus **Codex**
  (best-guess families: libpk, audio / SDK, vftables class-first, game tail; it returns kits or decisions that the coordinator lands through the same gate), plus the coordinator's TRUTH lane (table checks).
- **Your records** are in `plan5/assign/a/` (one file per family; columns in the header; counts in `plan5/ASSIGN_SUMMARY.json`). Never stage an address from another lane's folder.
- **Owner units (PLAN5 1.1):** a unit is one engine class, template family or shared-body group (column `unit`; `plan5/OWNER_UNITS.tsv`). A unit is never split between lanes, so your folder also holds a few files of families that are not yours: they came with their unit and are your work. You hold the claim on your units' class headers. One kit per unit, one header kit per class at a time. Order: units with the most records first.
- **Decide, check, then edit (PLAN5 5.2):** write the kit's `DECISIONS.tsv` (`address new_symbol basis evidence lane`) before editing and run `python3 rebuild/candidates/manual/naming/plan5/tools/decisions_check.py --pending --rows <rows.txt> <kit>/DECISIONS.tsv`. A FAIL line is fixed or left out. Basis `std` / `compiler` for a std or compiler-generated name, empty for a PDB name. Put DECISIONS.tsv in the kit.
- **Names:** exact PDB spelling. No prefix or casing convention (`m_`, `p`, `g_`): retail is not Hungarian. A best-guess name copies the class's PDB-named siblings and takes a descriptive line. A kit adds no placeholder identifier that HEAD lacks.
- **One name, one address (PLAN5 0.4):** where your records share one stand-in self name across addresses, each address gets its own name in the unit's kit.
- **Riders:** when you land a unit, take its lines from `plan5/assign/truth/F2d_needs_basis*.tsv` (same `unit`) as DESCRIPTIVE.tsv lines in the same kit where you have the evidence. They are not DECISIONS.tsv lines. The same holds for `X8b_t3_debt_on_agreed.tsv` lines of your units: close the debt in the unit's kit or leave the T3 line.
- **Phase P (PLAN5 6):** when a unit's records are closed, one small kit removes the unit's untracked placeholder identifiers (`plan5/SOURCE_PLACEHOLDERS.tsv`); proof is object equality with an empty rename map.
- **RESERVED:** never stage a row, header or address listed in `plan5/RESERVED.tsv` (Codex's). List it LEFT.
- **Shared rows:** `plan5/SHARED_ROWS.tsv` lists every row two or more lanes touch (column `lanes`), Claude-to-Claude ones included. Before staging one, grep the pending kits (`pending/2026-12-15_plan3/*/` and `pending/2026-12-17_codex_plan5/*/` FILES.tsv / OWNERS.tsv) and `plan5/decisions/`.
- **Codex decisions:** the coordinator may hand you a Codex DECISIONS.tsv for a shared row. Apply it on the current tip and prove it like your own kit.
- **Refused before:** `plan5/NOT_APPLIED_DISPOSITION.tsv` lists pass 33 renames that were refused and why; do not repeat one unchanged.
- **No sweeps:** no tree-wide or comment-only edit while kits are pending (PLAN5 7).
- **Gate slots:** the box has 4 cores. Run every gate and tools replay as `$S/gate_slot.sh bash <your gate script> KIT OUT` (at most two agent gates at once). Never wrap a gate in a short timeout.
- **Census:** rebuilt from scratch at ef39827c7d and verified (grades unchanged row by row, tracker = P4B_R7FIX2's 10 moves, commit 23d5d0c64d). Cache `$S/census/cache`; rows changed since then may lack entries (use a lane copy of drv.py + a symlink mirror and respell_batch `--cache`).
- **Tools applied (46a7df2bfa):**
  - `respell_batch.py`: `--headers` adds Option S thin and fold rows; `_flagstrip` drops /O2 /Oy /W3 and reads `none` as no flags;
  - two callee pairs for an unchanged self;
  - c32book uses the same flag reading.
  Use the repo copies.

## Coordinator rulings for this round
- **0x008ED2B0, option (a) granted.** You hold the claim on `engine/CTCContainer.h` for this round. Make a guarded, override-only opt-in `FABLE_RETAIL_CTCCONTAINER_ONSERIALISE` declaring `protected: virtual void OnSerialise(CPersistContext&, bool);`.
  - F1-H1 test: no new slot; PDB and retail vftable proof.
  - Carry the CTCContainer vftable emitter as an owner; vtgate2 must read unchanged or better.
  - Port binder 0x0074E240.
  - In the same kit, respell 0x008ED2B0's self QAE -> MAE and give its local model a polymorphic local base, per your pause note.
  - 4b must show every other includer unchanged.
- **0x006AF700 / CTCPhysicsBase.h:** send me the includer count and the opt-in you plan before you stage; I'll answer in one message.
- **0x00B21630:** fix it first (self UAEXAAV -> UBEXAAV with both binders 0x00B1AFF0 and 0x00B06060, one kit), then 0x00B06060.

## Work order
**Round 17 (2026-12-17).** Round 16 gated nothing: P4A_MIX16 stopped at step 6b (five CPersistTraits selves already defined by landed rows).
`$S/p4a/PAUSE_STATE.md` and `$S/p4a/mix16/` are the exact state. Budget: read only the pause note, this brief and the gate / kit sections of the
PLAN4 brief (grep headings), then build; no new survey.
1. **P4A_MIX16 at 4 moves, gated now:** 0x00905FD0, 0x00454CFA (with the 0x004715AB respell: it closes the coordinator's census line, so
   the under-five bar does not apply), 0x004E959D, 0x004EA2BB. Hold the five 6b selves for item 2. Fix the README to the 4-move set.
2. **The CPersistTraits unit, as a whole:** retail's CPersistTraits members are header inlines (the landed copies are pick-any), so the
   homes must be pick-any copies identical to the landed ones (comdat_cmp IDENTICAL), or PK_DEBT where the copies are object-identical.
   The strong definers 004c84b0 / 004ca390 become pick-any through the shared header, not a row-local body. One kit for the unit; count
   its includers first.
3. **Respells that pass LEAFEQ but whose binders are not in a kit yet** (007e3820, 007e3930, 0040fe60, 00452335, 004b85d0): add their binders.
4. **0x0045228F stays T3** until the coordinator answers the step-5 NOADDR question (do not strike its line). Likewise 0x0040EFB0 /
   0x00464D23 and 0x005CC6C0 (step 3d orphans 0057f78f, 006c78f0, 00755a30: respell them in the same kit, or T3).
5. Then E1 thin rows (500), E3, F1, C7, B2 / B6a, units with the most records first. 0x0054E4F0 waits on agent B. D4 waits for
   `assign/a/PILOT_D4.tsv`.

The efficiency budget in the brief is binding:
- one build round per row or unit;
- under five moves, not built alone;
- T3_ADD plus a FINDINGS note on a failure.

## Reporting
- **Hand-off, one SendMessage to "main" per finished kit:** kit path, base commit it was gated on, the gate pass line,
  rows, expected moves (by from -> to), every repo file it changes outside FILES.tsv, and anything LEFT. Do not commit or push it;
  the coordinator copies it into the repo, commits, pushes and queues it (`$S/ckit.sh`).
- Any local commit you made before the rule and have not pushed: report its hash, never push it.
- When your context runs low, stop between kits:
  - write `$S/p4a/PAUSE_STATE.md` (and copy the old one to PAUSE_STATE_round16.md first);
  - remove your worktree;
  - hand back a table with tracker moves per kit.
