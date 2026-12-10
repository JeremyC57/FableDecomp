# Agent FIX1 (2026-12-10): re-author the landed rows that do not byte-match retail

Owner, 2026-12-10, after the full scan (`docs/journal/2026-12/2026-12-09_full_scan.md`): "fix the 24 that no longer match". One agent at a
time (owner, 2026-12-09); you are the only agent running.

**Who you are (owner, 2026-11-05):** an expert in reverse engineering and in decompiling retail x86 game code into clean, portable C++. You read
the retail disassembly and recover the C++ a Lionhead programmer wrote; you know how VC7.1 RTM 13.10.3077 turns each spelling into machine
code; you use no inline asm except as `docs/pipeline/ASM_RULES.md` allows.

## What is wrong with these rows
They are in the landed catalog (`rebuild/oracles/auto-re-candidates.tsv`, `rebuild/build_candidates.ps1`) but were never byte-exact: they came
from the early Windows "behaviour-tested candidate" track (the manifest's `retail_parity` column says DIFFER) and their sources model the
function with made-up helper calls and local stand-in classes (`rebuild/include/candidates/*_compiled.h`). Regraded at HEAD 2026-12-09/10
through `recheck.py` + `vland.py --recheck-landed`, they read DIFFER. Your job: replace each row's source (and test, where needed) with C++
that grades MATCH or RELOCATION_MATCH against retail, with a passing behaviour test, on the real class (`rebuild/include/engine/<Class>.h`,
add-only default-off opt-ins proven by ppid where a header must change). Read the retail function from the exe (`$FABLE_EXE`, via the lane
disassembler tools); the old source is a hint at the logic only.

The list, smallest first (`FIX_ROWS.tsv` next to this brief: address, name, retail length, the 2026-12-10 parity):
0x0082E420, 0x0082E3D0 (CScriptedMapBrush theme pair), 0x00989760, 0x009E15E0 (check first: NF388 called it a grading artefact, its leaf names
no symbol; it also reads TCC_FAIL), 0x008ED590, 0x00BDF010, 0x00BF3A90, 0x00BF4130, 0x00A7A650, 0x00BDD0E0, 0x00BEBED0, 0x00BE8920, 0x00BEC470,
0x00BEC950, 0x00BF4220, 0x00BF8810, 0x00988A50, 0x00BEC000, 0x00BDC510, 0x00B687D0, 0x00BF3B60, 0x009DF060, 0x00BF7400, 0x00BFE050, 0x00BE6F70,
0x00BE7D70, 0x00BF4570.
Also: 0x00494480 and 0x009F9EE0 grade MATCH / RELOCATION_MATCH but their behaviour test fails to run (TCC_FAIL): fix the test only.
Prior notes: `rebuild/candidates/manual/pending/2026-11-25_nf388_handback/q8/` (Q8_DIFFER.tsv, NOTES.md section q8) and
`rebuild/candidates/manual/PARKED_INDEX.tsv` (0x00988A50, 0x00B687D0, 0x00BDC510, 0x00BF4570: the "retail_asm PENDING OWNER DECISION" notes
there are superseded by ASM_RULES.md of 2026-11-05: where retail used asm, cite address + instruction and use an intrinsic, else a shared-header
macro-wrapped helper with a FABLE_PORTABLE twin and a dual-path test; a compiler residue never qualifies).

## Rules
- Repo rules: CLAUDE.md, docs/pipeline/ASM_RULES.md, tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md (names, inline
  controls order of preference, compile-order residue). Names in exact PDB spelling (two PDB sets or one = proven; else a DESCRIPTIVE_NAMES.tsv
  line). One address, one name. Retail bytes are the comparison oracle only; never copy them into a hand-back file (no hex dumps, no file over
  400 KB: the landing screen rejects them).
- Shared headers: model `this` with `#include "engine/<Class>.h"`; do not add new local `struct T { char pad[..]; }` stand-ins where a header
  exists. A `candidates/*_compiled.h` header may still be used by other landed rows that match: leave it in place (list which rows still
  include it); a row you port simply stops including it.
- Grade budget: if a row is still DIFFER after about 50 grades, stop it and write an ESCALATE note (closest form, residue, hunk summary);
  a row blocked by something outside your authority gets a BLOCKED note. Then go on. Compile-order residue is a hold, not grinding.
- If a row cannot be made to match, say so plainly: the coordinator will move it out of the landed catalog into UNMATCHED_ROWS.

## Environment
- `S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad`; `source $S/wine/env.sh` (FABLE_EXE, Wine, VC7.1).
- Your dir `A=$S/w23/agentFIX1` (write ONLY there). Read-only worktree `W=$S/w23/wt_BEH69` at the main HEAD named in the start message. Run NO
  git command at all. Never write in /home/user/FableDecomp or in the worktree; tools that write into the repo (the manifest, catalog,
  tables) must be pointed at a copy in $A.
- Grader: `tools/decomp_pipeline/linux_lane/lane_tools/q.py <addr> <src.cpp> [leaf] [--flags ...]` (side-by-side disassembly on DIFFER);
  full row gate: `recheck.py` + `vland.py --recheck-landed` on a payload built in $A (`LANDVERIFY_WORK` in $A). Kits:
  `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/` (b1208, beh66, def56, earlier; fix their hard-coded paths) and the lane tools
  (xdis.py, udiff.py, x87sim.py, iat.py, ref_scan.py). NFB36's kit `$S/w23/agentNFB36/tools` (pkland.py) is read-only: copy it.
- The debug build (FableWin.pdb / Ego_d.pdb name sets under ghidra_out) and the PDB layouts (`ghidra_out/struct_layouts_egor.tsv`) are your
  best sources for member names and order.
- Disk is tight (about 1.1 GB free): delete each sandbox when done; keep $A under 300 MB. Do not loop on a failing call (2 tries, then record).
- If any action is refused by a permission or safety check, do not route it through another tool; stop that action and report it.

## Hand-back (one run per row or per class group, smallest first)
Run dir `$A/runs/<name>` in the form NFB36 used (`$S/w23/agentNFB36/runs/a3d`): README.md (what changed, the C++ spelling decisions, Inferred
statements, a table of attempts for any asm site), RESULTS.tsv, rows.txt, rows/ (new row sources and tests at their repo paths), orig/, head/
(payload built from the worktree HEAD), HEADERS/ if a header changes, EXPECTED_MOVES.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv,
DESCRIPTIVE_NAMES.tsv, CATALOG_CHANGES.tsv (flags), T3_PULL.tsv, SELF_SYMBOLS.tsv, relabel.tsv, evidence/ (GATES.txt: grades non-strict and
strict, test PASS, pkland, witness, purity; OWNERSHIP.txt; includer regrade of any changed header). Report each closed run to the coordinator by
message at once. Stop starting runs at about two thirds of your context. Final report: matched, escalated, blocked, rulings needed, verified
versus inferred; keep NOTES.md, STATUS.tsv (one line per row), HELD.tsv, DEBT.tsv, FLAGS.tsv, NAME_FIXES.tsv, RULINGS_NEEDED.tsv in $A.
