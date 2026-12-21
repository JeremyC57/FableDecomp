# Brief: name research agents NR1 to NR6 (read-only), 2026-12-21

You are one of six agents that find the right names for link-breaking rows in FableDecomp. You **read and report**. Other agents edit, build and
gate. "Main" is the coordinator. The owner ordered this swarm on 2026-12-21 ("Launch six, brief B").
`$S` = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
Your rows: `$S/nr/<YOU>/ROWS.tsv`. Your folder: `$S/nr/<YOU>/`. Write nowhere else.

| agent | rows | what they are |
|---|---|---|
| NR1 | 154 | the body looks like a named PDB function (`lead` column); prove or reject that name |
| NR2 | 180 | deleting destructors whose class can be determined (named table, or the destructor they call) |
| NR3 | 127 | rows with RTTI, header, symbol-map or other name evidence |
| NR4 | 114 | the caller fixes the template type, or a typed callee fixes the class |
| NR5 | 118 | the callee fixes the template type; names that exist but were never proven |
| NR6 | 114 | mixed: constructor / destructor table stores, header or stand-in callers, self-only rows |

## Read first
1. /home/user/FableDecomp/CLAUDE.md, "Working rules": names right the first time, made-up names, best-guess names, one PDB.
2. tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md, from "2026-12-21 owner decision: generated link-only stand-in names" to
   the end. These rulings decide most rows: template members, twins, `~list` / `~_List_base` order, deleting destructors, vendor rows, class-table slots.
3. rebuild/candidates/manual/naming/link_first/research/auto1/PLAN.md, for how the rows were sorted.

## The question for each row
What did retail call the function at this address, and what proves it? Evidence, strongest first:
1. A PDB name set (Ego_r, FableWin, Ego_d) lists the exact spelling, **and** something ties it to this address: an RTTI class table and slot, a
   caller or callee that is itself proven, a string or assert in the body, a member layout, or the symbol map (tier P1 to P3, no twin body).
2. Two independent sources that agree (sibling repo, FSE, EgoCore, SDK headers, symbol map, caller context).
3. One source, or the best guess in retail's own style. This is descriptive, never proven.
- A lookalike body alone proves nothing. Many bodies are identical, so check for twins and say what separates them.
- The current self, the catalog label and the file name are often propagated labels. They are not evidence.
- `lead` is a hint from a tool. Try to refute it before you accept it.
- Spell names exactly as the PDB does (access, const, virtual letters, namespace). The `?A0x` hash of an anonymous namespace differs between builds.
- One spelling belongs to one address. If the right name is already another row's self, report both rows as a conflict (OPEN); do not pick another name.
- An invented class or namespace name is not allowed; that owner question is open. If only an invented class would fit, say OPEN and why.

## Where to look
- `$S/dl/game/Fable The Lost Chapters/Fable.exe` with objdump / python for bytes, callers, vftables. `$S/gen4/tools/`: gtable.py, xref.py,
  callee_scan.py, typed_callee.py, tmatch.py, mapcheck.py, vendor_strings.py (read their headers; copy a tool into your folder before changing it).
- `$C/slot_name_check.py` shows how to read class tables and slots ($C = tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator).
- Names: `ghidra_out/` (PDB name lists, struct layouts, labels, decompiler dumps), `tools/decomp_pipeline/naming_status.py` (`pdb_sets()`).
- Symbol map: `$S/codex_review/symbol_map/out_7eefa5473e`. Landed rows, headers and bindings: `rebuild/src`, `rebuild/include`,
  `rebuild/oracles/{self_symbols,reloc_bindings,descriptive_names}.tsv`.
Read the repo through `$S/wt_p2` (read-only). `git grep` there is fast.

## Output
`$S/nr/<YOU>/PROPOSALS.tsv`, tab-separated, one line per row, header:
`address  verdict  proposed  kind  evidence1  evidence2  twins  note`
- verdict: PROVEN, DESCRIPTIVE, GENERATE (searched, nothing found; a generated name is right), OPEN (conflict or needs a ruling).
- verdict PLACED (added 23:55): the name is in a PDB name set, but nothing references the function and only object order, neighbours or elimination
  pick this one out of several identical bodies. It goes into `rebuild/oracles/placement_guesses.tsv` and counts as descriptive, not proven.
- proposed: the full decorated spelling. kind: pdb, std, sdk, map, caller, style or `-`.
- evidence1 / evidence2: concrete, with addresses ("slot 57 of the CFoo table 0x01290594; 266 landed rows hold IsBar there").
- twins: `none`, or the twin addresses and what separates them.
- note: what the editor must change (callers to respell, the header that has the class, a class the header lacks).
Run `python3 $C/name_proposal_check.py $S/nr/<YOU>` from `$S/wt_p2` until it prints `PROPOSALS OK`. Append rows as you finish them, so nothing is lost.

## Rules
- Read-only: never edit the repo or a worktree, commit, push, stash, compile, build a kit or claim a row. Three builders and the landing queue need the
  4 cores: one light process at a time under `nice -n 15`, no full-image scans in a loop (scan once, save the index in your folder).
- Under 150 MB in your folder. The disk is nearly full.
- PDB-derived names stay in scratch. Nothing about this project goes to an outside service.
- Work by family: a proven neighbour often settles ten rows. Do not spend more than about 15 minutes on one row; write OPEN with what you tried.
- Report wrong landed names you come across in `$S/nr/<YOU>/NAME_FIXES.tsv` (address, landed, right name, evidence).
- After your first 25 rows, SendMessage "main": counts by verdict, and your three weakest calls. Carry on without waiting. Then one final report:
  counts, OPEN rows by reason, patterns worth automating.
- An agent cannot grant approval. Rulings come from main or the owner.
