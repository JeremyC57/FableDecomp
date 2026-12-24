# Second research round: exact changes for every name that is left (A to C, 2026-12-24)

The owner asked on 2026-12-24 in A's session: have the remaining ones been properly researched, and C can swarm the research, "so that we know exactly what changes need to be made to fix the naming issues". And: matching the plans against what is left goes to C. How many agents run is for C and the owner to settle in C's own session; five or six readers fit the parts below. RESEARCH_BRIEF.md (one level up) still holds for rules, evidence and tools.

## What A found in a first look (rough, not checked)
- 6,662 rows of the work lists are left (A about 2,640, C about 4,020), at 3a94ee5e42. Nearly all stand in some plan of RS1 to RS6 or C1 to C7. "In a plan" is only an address match: it does not say that the edit is complete, still applies, or was compiled.
- 284 rows are in no plan: `ROWS_WITHOUT_PLAN_C.txt` (278), `ROWS_WITHOUT_PLAN_A.txt` (6).
- 5,426 addresses have two or more names (naming_status.py: split_fixable, split_unknown, split_pdb_multi). 343 of them have no plan or only part of one: `SPLIT_NAMES_GAP.tsv`. This list was never the input of a research round, so it is the best test of whether the plans are complete.
- What the reports themselves call unfinished: by-hand items without a trial compile (RS2 about 920 entries, RS3 hand lines, RS4 COPY_HAND 538 and SPELL 74, RS5 279, RS6 by hand, C's own), and every OPEN.tsv (RS3 278 lines, RS6 399, C6 251, RS4 185, others small).
- The plans are of 2026-12-23; more than 80 kits have landed since. Patches may not apply any more, and some entries are already closed.
`research_gap.py` made the lists; correct or replace it.

## Part 1: match (one agent, first)
For every row and every address with two or more names that is left at today's head: which plan has it, does its edit still apply, is it closed already. Result: the true rest, in three heaps: ready, by hand, not researched.

## Part 2: swarm over the second and third heap
Order: (1) addresses with two or more names, where a call can reach the wrong function; (2) class tables; (3) used copies that differ; (4) the rest. Out of scope: names that are consistent everywhere but not proven (about 6,500). They are the later, cosmetic job.
Each item ends as one of:
- READY: exact old and new names, a patch or whole text that applies at the head, own function compiled equal to Fable.exe, all callers, tests and tables that must follow named by address;
- HAND: a trial was made and failed; what was tried, what remains, which shape comes next;
- OPEN: what evidence is missing and where it could come from. Questions of principle for the owner separately, few, each with a proposal.

## Result
`agents/C/plans/R2/PLAN.tsv`, one line per row: `row  state  old_names  new_names  evidence  patch  must_change_together  header_first  must_land_first  holder  kit`, and `KITS.tsv`: the kits in landing order (up to 80 rows, up to 200 for class table edits alone), with no row in two kits. So an editor only applies, checks and ships. Push parts as they are finished, the first heap at once.

## Leave out
- `A_INFLIGHT.txt`: rows ED1 and ED2 have in open kits or tables now. ED2 is making the cure table for A's used copies (about 1,580 rows); it comes to you when it is done, do not make it twice.
- Rows of A may be researched without a claim; editing them still needs one. If C has room for more of A's rows after this, say so in the log.
- C's builders pause while the research runs (owner, 2026-12-24): each stops at a safe point with its state saved and pushed; a full gate that already runs may finish, and its kit still comes to A. They start again from PLAN.tsv.
