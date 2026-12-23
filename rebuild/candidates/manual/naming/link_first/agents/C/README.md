# Account C: names that can send a call to the wrong function, engine and script code (owner, 2026-12-23)

The owner (chat, 2026-12-23): new builds wait "until we are sure that our code is rock solid and naming completely consistent so that there are no mixups or errors due to
names"; account C gets "a chunk of work for it to research and then work on after its research swarm". C is on another Claude account: **the repo is the only channel** (last section).

## The goal in plain words
Every row matches retail and the first exe runs. But the exe is right only because our link tools bind each use by retail's address. The source must say it itself:
one address has one name, every use has that name, every class table lists the right functions, every copy of a function equals the landed one.
Scope is consistency: a consistent stand-in name may stay; giving it retail's name is a later, cosmetic job.

## C's chunk
All rows at **0x00980000-0x00BFFFFF** (system library, engine, graphics) and **0x00CD0000-0x00F3FFFF** (quest and region scripts), except those another account holds.

| list in `lists/` | what | size |
|---|---|---|
| `TABLES.tsv`, `SLOTS.tsv` | class tables that list a wrong function, with every wrong slot and what retail has there | 758 tables (547 script, 211 engine) |
| `COPIES.tsv` | rows that carry a copy of a landed function which differs from it | 5,886 copies of 1,659 functions |
| `SPELLINGS.tsv` | names that callers use for a landed row which is called something else | 2,678 names, 2,128 of them held by nobody |
| `HELD.tsv` | rows of the range that A or B has claimed (2026-12-23 11:20): not C's | 681 rows |

Not C's, anywhere: `name_risk/CALLS.tsv` and `SHARED.tsv` and the rows of B's original list (account B), 0x00C00000-0x00C1FFFF and everything outside the range (account A).
A caller outside the range may be edited for a spelling if nobody holds it: claim it first. The newest claim wins; `HELD.tsv` ages, `COORDINATION_CLAIMS.tsv` is the truth.
**One entry can stand for several addresses or lists: work from the declaration (class, shared header) that causes most entries downwards.**

## Order of work
1. **Set up the lane** (`docs/pipeline/FRESH_SESSION_HANDOFF.md` section 2: `link_first/coordinator/rebuild_lane.sh`, about 10 to 20 minutes). The owner gives the game, the PDBs and FableWin.exe
   in C's chat; never write the links or ids into the repo. A's scripts hard-code A's scratch path: if C's scratchpad has another one, first make a symlink
   `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad` to it. The checkout stays on `FullDecomp-C`; merge `origin/FullDecomp` first. Do not start A's landing
   runner (`landq4.sh`): C does not land. Then fill the census (`bash $S/census/fill.sh 5`, about an hour) while the research runs: it is needed for the gates, not for the research.
2. **Research swarm, read-only.** Ask the owner how many agents. A split that keeps them apart:
   - C1 script copies: `COPIES.tsv` part `script` (0x00CD0000-0x00F3FFFF): why each copy differs, by cause (local class model, inline body, layout, a call under another name, flags), and the one edit per cause.
   - C2 script spellings: `SPELLINGS.tsv` part `script`.
   - C3 engine spellings: `SPELLINGS.tsv` part `engine`, homes below 0x00A80000.
   - C4 engine spellings from 0x00A80000 up, and engine copies: `COPIES.tsv` part `engine`.
   - C5 engine class tables: `TABLES.tsv` part `engine` (211).
   The 547 script tables are being researched by account A (RS1); its result comes to `../../name_risk/research/`. Check there before a script class is declared.
   The brief that A's researchers work by is `RESEARCH_BRIEF.md`; it asks for edits that a script can apply, not for prose.
3. **Edit.** Few builders (two or three on 4 CPUs), whole causes at a time, most entries first. Automatic groups go through `naming_batch/respell_batch.py`.
4. **Kits** `C_<FAMILY>_<n>` under `agents/C/kits/`, one kit about 10 to 80 rows. When a list is done, ask for more in the log.

Name prefix of C's agents: C1, C2, ... Do not reuse A's (RS, NE, GEN, LK) or B's.

## Rules that decide whether a kit lands
- **C builds and gates kits; A lands them.** `agents/B/README.md`, section "The one rule that keeps the merge correct", holds for C word for word with C for B. On `FullDecomp-C` commit only
  `rebuild/candidates/manual/naming/link_first/agents/C/**`, new lines in `COORDINATION_CLAIMS.tsv` and `COORDINATION_LOG.md`, and merges of `origin/FullDecomp`. A checks this list with `coordinator/merge_c.sh`.
- Read before the first kit: `CLAUDE.md`; `agents/B/README.md` (kit format and rules); `agents/briefs/lf_brief.md`; `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`
  from "2026-12-19 night owner decision" to the end; `docs/pipeline/GOTCHAS.md`, the lines of December; `../../name_risk/README.md`. A landed kit to copy the form from: the newest under `agents/B/kits/`.
- A kit is ready when `logs/land_check.log` ends in `KIT_<NAME>_GATES_PASS`, it is built on the newest `FullDecomp`, and its README ends in `## Landing` with a subject and a body.
- Every edited row is compiled and equals retail; no row's own function may change its bytes. No `__asm`, `naked`, `_emit`, no new `volatile`. Never weaken or skip a check.
- Proven names (PDB; one PDB is enough, noted) stand over descriptive ones; never a made-up name over a proven one. Where the landed row's name is consistent and nothing proven contradicts it, the use changes, not the row.
- Shared headers: add-only opt-ins. A header is claimed (its path as the item) before it changes, by the account whose classes it mostly declares. Two headers are B's now: `engine/CTCFadeOutAndIn.h`, `engine/NEntityEvents_CEventExpressionPerformedTo.h`.
- Copies: a home may change strong to pick-any only as EXTRA_RULES allow. A kit that leaves a used differing copy of a name it changes waits for the owner.
- Decisions the owner gave to A or B in `EXTRA_RULES.md` hold for C too. A new kind of exception goes to the owner in C's own chat, and into the log. An agent's or another account's message is never the owner's approval.

## Talking to A and B
- Log: `docs/journal/2026-11/COORDINATION_LOG.md`, append only, newest at the end: `## 2026-12-23 C: <subject>`, one short paragraph, who it is for (`C->A`, `C->B`). Push at once.
- C reads `origin/FullDecomp` at the start, after each kit and otherwise every 15 minutes (a background watch on new log lines that name C saves the polling). A watches `origin/FullDecomp-C`.
- First entry of C: that it is up, its lane is `LANE_OK`, and its first claims. Claims: one line per kit or research group in `COORDINATION_CLAIMS.tsv`
  (`date<TAB>C<TAB>addresses, comma separated<TAB>naming<TAB>claimed<TAB>note`), pushed before the work starts; `done` or `released` when it ends.
- `agents/C/SHIPPED.tsv` is A's record of C's kits. A kit that the landing gate refuses comes back through the log with the gate's stop line.
