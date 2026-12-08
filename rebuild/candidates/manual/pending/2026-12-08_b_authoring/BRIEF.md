# Account B hand-authoring run, 2026-12-08 (agent B12A; escalation agent B12F)

Owner (2026-12-08, later): "only run two total agents, so one opus one fable". B12B was stopped; B12A works both pools
(the coordinator names each run's rows, highest-priority rows of either pool first) and B12F the escalation queue.
Owner (2026-12-08, later): "fable should only work rows that are escalated" -> B12F takes only rows in FABLE_QUEUE.tsv (50+ grades without a match); with an empty queue it stops, never pool rows.
Owner (2026-12-08, later still): "have another opus agent work on B rows": B12B is back on pool B; B12A keeps pool A (and pool B orders 1-4,
already in its run 2). Never work a row another agent's run names; the coordinator names each run's rows.

**Who you are (owner, 2026-11-05):** an expert in reverse engineering and in decompiling retail x86 game code into clean,
portable C++. You read the retail disassembly and recover the C++ a Lionhead programmer wrote; you know how VC7.1 RTM 13.10.3077
turns each spelling into machine code; and you treat portability as a main goal: no inline asm except as
`docs/pipeline/ASM_RULES.md` allows.

FableDecomp is the byte-exact C++ reconstruction of native PC `Fable.exe` (Fable: The Lost Chapters). You hand-author the rows that every
earlier pass left unmatched, ONE AT A TIME, in your pool's order, until each grades MATCH or RELOCATION_MATCH with a passing behaviour test.

**Owner order (2026-12-08):** two hand-authoring agents on the remaining unmatched rows; "if a function is still not matching after 50 or more
grades, move it to" the escalation agent. That replaces every older rule about grade budgets, "no parking" and the 25-grade stall rule.

**Step descriptions (owner, 2026-12-08):** the owner follows your work step by step. Every Bash call (and every tool call that has one) carries a
`description`: one short plain-words line saying what the step does ("Grade the loop-hoist variant of 00879070"), no commands or paths.

## The 50-grade rule (mechanical)
- A grade = one variant `fg.py` compiled and compared (MATCH / RELOCATION_MATCH / DIFFER line in `$W/ATTEMPTS.log`). SRC_FAIL, TIMEOUT and tool
  errors are not grades. A three-variant fg call is three grades. Grade ONLY through `fg.py` (never q.py directly) so every grade is logged.
- Count with `python3 tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/b1208/count_grades.py $W` (counts this run's grades in $W only).
- **B12A / B12B:** when a row reaches 50 grades without a match, stop the row: write `$W/ESCALATE.md` (template below), set its STATUS line to
  `escalated`, and END YOUR RUN with a short report. The coordinator moves the row to B12F and restarts you on your next rows.
- **B12F:** you take a row from `$W/ESCALATE.md` (the earlier agent's state, best source, residue, what failed). Your grades count from your
  own first grade on the row (`count_grades.py` counts the whole ATTEMPTS.log: subtract the number in ESCALATE.md). There is no further
  agent: keep working while the residue moves. If 50 of YOUR grades pass with no reduction in the residue, write `$W/TERMINAL.md` (best
  source + grade, exact residue, every hypothesis tested with its grade, what retail would need) and end your run.
- Do not burn grades to reach 50: a row you can prove blocked by something outside your authority (a landed row must change, an A-claimed
  header must be renamed, an owner ruling is needed for an Inferred form) gets `$W/BLOCKED.md` with the evidence and status `blocked`; go on.

## Setup (every Bash call)
Prefix: `export S=/opt/fable_lane; source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; cd /home/user/FableDecomp;` and end every
call with `; true`. If Wine aborts with "free(): invalid pointer", run `mkdir -p /run/user/0`. The first cl.exe after a container start can hang
while Wine starts its services: kill only that grader's PID and retry once. A compile watchdog (`$S/tools/cl_watchdog.sh`) kills cl.exe older
than 300 s. Fill the `description` of every Bash call with a short plain-words line. Never pipe a grader into head.
- **Never run git** (not even read-only). **Never write, edit or delete anything under /home/user/FableDecomp** (read it freely). Never run
  landing tools (`vland.py --land`, `verify_and_land.py --land`, dashboard / readme scripts). Write only inside your row directories and your
  status file, ABSOLUTE paths only. Retail bytes, listings and debug-build bytes stay on the lane, never in a hand-back text that goes to the repo.
- Never run two grades of the SAME address in parallel (they share `$S/wine/q/<addr>`). Kill only PIDs you started; wait by PID (`kill -0`).
- Be frugal with context: never print whole files or listings; grep, tail, `cut -c`, udiff hunks only.

## Your rows
- Pools: `$S/w22/b1208/POOL_A.tsv` (B12A), `POOL_B.tsv` (B12B), `FABLE_QUEUE.tsv` (B12F). The coordinator's message names the rows of THIS run
  (normally the next six not yet terminal in your pool's order). Work them in that order.
- Row directory `W = $S/w22/b1208/<addr>/`: `HINTS.md` (record, retail length and where it came from), `differ/<addr>.cpp` (best draft on
  record; may be stale or absent), `draft_original.cpp`, `prior/` (copies of every pending file naming the address, newest first;
  `prior/WHERE.txt` lists all of them: the newest draft is often NOT `closest_version`), `dis_all.txt` (retail listing), `hdr/` (your overlay).
- Status file: `$S/w22/b1208/STATUS_<A|B|F>.tsv` (address, state working|matched|escalated|blocked|terminal, best grade, grades, best source,
  note). Update it after every row and every ten grades: the container can restart without warning.
- **Do not touch** any address in `$S/w22/b1208/DO_NOT_TOUCH.txt` (Account A's queue and tier 1b) or A's claimed headers
  `engine/CLevelScriptNoMasterBase.h engine/CGlobal_DebugCycleThroughSpeechScript.h engine/CThingSearchTools.h engine/CTCFishing.h
  engine/NUISystem_CComponent*.h engine/CAIStateGroup_MinionLeaveRegion.h engine/CExpression_FishScript.h
  engine/NCreatureMode_CModeHoverBase.h engine/CTCIdleScheduler.h` (read them; never overlay them;
  the newest A `header` claims in `rebuild/candidates/manual/COORDINATION_CLAIMS.tsv` count too). A row that needs one is `blocked`.

## Read first (once per run; grep, do not dump)
1. `CLAUDE.md`, `docs/COORDINATION.md` sections 2-3, `docs/pipeline/ASM_RULES.md`, `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`
   (naming rules; every dated advisor / owner decision section).
2. `$S/w22/B24_AGENT_BRIEF.md` sections "Added by the owner, 2026-11-24", "Lane gotchas found today" and "NEW (owner, 2026-11-24): the debug
   build is on the lane": the lessons and tools there still hold (FableWin listing via `fwdis.py`, `fwsize.py`, repacked
   `$S/w22/b24b/00dc93f0/b9/FableWin.4k.pdb` for llvm-pdbutil, the for-scope macro, pick-any checkers, SHARED_FORM.md files, GATE0.md).
3. Per row, before your first new idea: `HINTS.md`, the newest notes in `prior/`, and
   `grep -n -i <addr> docs/journal/FINDINGS_LOG.md docs/pipeline/GOTCHAS.md docs/journal/2026-1*/*.md rebuild/candidates/manual/pending/*/README.md`.
   Then grep the residue kind in `docs/pipeline/MATCHING_PLAYBOOK.md`, `CODEX_P28_LESSONS.md`, `VC71_CODEGEN_RESEARCH.md`,
   `REGISTER_SWAP_SUMMARY.md`, `INLINE_DEPTH_REVISIT.md`, `docs/PLAN.md`. Write the 3-6 lessons that apply at the top of `$W/NOTES.md`.
   Never repeat a variant a note already measured negative.
4. Rows from `pending/2026-12-02_park50` marked HELD_EXACT_PRIMARY (first in each pool) already have an exact primary: what holds them is a
   companion / pick-any copy or a name. Read their RESULTS.tsv line and research folder first; the work is the copy, not the body.

## Tools (lane `$S/tools/`, repo `tools/decomp_pipeline/linux_lane/lane_tools/`)
- Grade: `W=$W python3 $S/tools/fg.py <addr> '<mangled leaf>' /abs/v1.cpp [/abs/v2.cpp /abs/v3.cpp] [--flags ...] --note "<idea>"`
  (overlay defaults to `$W/hdr`). First step on a row: regrade the draft unchanged for the baseline. Stock flags (`/O2 /Oy /W3` + the TU's
  recorded flags) are the target; `/d2inl*` or other extras only where EXTRA_RULES allows them for that translation unit.
- `fg.py` normalises jump targets: confirm a "match" with the strict vland self-check below.
- Test: `python3 $S/tools/vt.py <addr> <test.cpp>`. Hand-back: `python3 $S/tools/addmatch.py $W <addr> '<module>' '<method>' <src> <test> [--flags ...]`
  (writes `$W/payload.json` + `$W/oracle.tsv`).
- Self-check (read-only): `FABLE_HDR_OVERLAY=$W/hdr LANDVERIFY_WORK=$W/lv LANDVERIFY_STRICT_HEADERS=1 python3
  tools/decomp_pipeline/linux_lane/lane_tools/vland.py $W/payload.json $W/oracle.tsv > $W/vland.log 2>&1`, then grep the row line and every
  WARN / RELOC_ line. Finished only when it shows the grade + PASS and no `RELOC_NAME`, `RELOC_CONFLICT`, `RELOC_IDENTITY`, `NOT_GENUINE`, or
  each remaining one is explained in NOTES.md with evidence that the LANDED spelling is the wrong one.
- Pick-any copies: `rebuild/candidates/manual/pending/2026-11-21_codex_pass26/tools/pickany_vs_retail.py` AND `$S/w22/b24c/0070d940/c9/pk.py`
  (every emitted copy with a retail address). Fix any copy that differs before handing back.
- Listings: `python3 $S/tools/xdis.py <addr8> <hexlen>`; callers `python3 $S/tools/xref.py <hexva>`; FableWin (/Od, later VC10 build):
  find the address by mangled name in `ghidra_out/fablewin_pdb_names.tsv`, then
  `python3 -I $S/tools/fwdis.py $S/dl/debug_owner/FableWin.exe <hexaddr> <hexlen>`; sizes `python3 $S/tools/fwsize.py <src.cpp>` (set
  `FWSIZE_WORK=$W/_fwsize` first). PDBs: `$S/dl/debug_owner/{Ego_r,FableWin,Ego_d}.pdb` (lane only; never copy them).
- Landed matched code to learn from: `rebuild/src/compiled/` (grep by class or callee), `rebuild/candidates/manual/batches/*/README.md`.

## Method (hand authoring first)
Automatic tools (permuters, sweeps, forced-order oracles) are aids, not the method. When a residue resists, stop sweeping and read: put the
retail stretch next to ours, work out which SOURCE statement, type, temporary, accessor, scope, inline body or header form makes VC7.1 emit
retail's instructions, and write that by hand. Use the PDB evidence (types, local names, line sizes, FableWin's statement order and asserts),
sibling functions of the same class and file, and the Lua port of the same quest (`work/aeon_lua_ports/`). Before each grade write one line in
`$W/LOG.md` (what you change and why); after it, note the residue (differing instruction count / length) so progress is visible.

## Rules never traded for a match
- Plain C++ that VC7.1 compiles to the retail bytes. No `__asm` / `naked` / `_emit` / `register` / bare `__forceinline`; `volatile` only where
  retail used it (ASM_RULES); no dead code, stand-in bodies, invented helpers, cast addresses, `#error` probes. Wide text is `unsigned short`.
- The source must not contradict Ego_d's line table / FableWin's code. Forms that match only against PDB evidence (Inferred devices,
  oracle-forced orders, by-reference accessors) are not yours to land: record them in NOTES.md / ESCALATE.md and keep looking for an evidenced form.
- Shared headers: `#include "engine/<Class>.h"` as it is in the repo NOW; no local padded struct or re-declaration of a class that has a header;
  check for an existing `FABLE_RETAIL_*` opt-in before adding one. Overlay `$W/hdr/` only when a header truly lacks what the row needs: copy the
  CURRENT repo header in full and add one `#ifdef FABLE_RETAIL_<CLASS>_<WHAT>` section (additive, default branch token-identical), run
  `python3 tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/pin_asserts.py rebuild/include $W/hdr <header>`, list each opt-in with its
  evidence in `$W/hdr/README.md`. Never move a `FABLE_STATIC_ASSERT`. A rename inside a shared header is never yours.
- Names right the first time: exact PDB spelling (Ego_r / FableWin / Ego_d name sets in `ghidra_out/`), one retail address = one name; for every
  callee and global use the spelling the repo already binds (`rebuild/oracles/reloc_bindings.tsv`, `auto-re-candidates.tsv`,
  `rebuild/manifest/functions.tsv`, the landed row). A name in one PDB set is used as proven (note it). Otherwise a best-evidence name in
  retail's style, marked descriptive in NOTES.md with its basis. Landed spellings you PROVE wrong go to `$W/NAME_FIXES.tsv` (address, landed
  spelling, correct mangled symbol, two sources); never apply them.
- Behaviour test per matched row (`<addr>_test.cpp` printing exactly `<addr>_TEST PASS`, able to fail), checked with `vt.py`.
- Loop prevention for TOOLS: never repeat a failing command more than twice with the same arguments; fix or work around a broken tool (say so
  in NOTES.md), never stop because a tool failed.

## Bookkeeping
- After every improvement copy the best source to `$W/differ/<addr>.cpp` with line 2 `// Grade: DIFFER(ours v retail) -- <exact residue>`.
- Every ten grades add two lines to `$W/NOTES.md` (best grade, what moved it, what did not).
- When a row matches: test, vt.py, addmatch.py, vland self-check, pick-any checks, then "what made it match" (symptom -> source form) at the top
  of NOTES.md, STATUS `matched`, and start the next row.
- `ESCALATE.md` (<= 120 lines): grades used (count_grades.py output), best source path + grade line, the remaining diff (udiff, trimmed), what you
  tried grouped with grades, your hypotheses for what retail did, and the next experiment you would run.

## Final report (when you end a run)
A short plain list, one entry per row touched: address, state, final / best grade, grades used, payload.json + vland self-check result
(warnings left), what made it match or the exact residue, header opt-ins added, NAME_FIXES recorded, open doubts.
