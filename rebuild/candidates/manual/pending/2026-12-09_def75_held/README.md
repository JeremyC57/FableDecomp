# DEF75 hand-back (2026-12-09, account A, naming queue)

Five runs, 33 rows, all landed: `batches/2026-12-09_landing_def75_{envdef,rn741,fina,cdef,occm}`. Fourteen addresses reached agree_pdb; eight
naming-queue lines closed; RN74-1 answered (0x013B7D70 is GWorldFrame). Agent files: AGENT_NOTES.md, AGENT_HELD / DEBT / FLAGS / NAME_FIXES /
RULINGS_NEEDED, QUEUE_PARTIAL_LEAF_ARTIFACT.tsv; the two held cdef sources (0x005D97F0, 0x005D98B0) are in `cdef_keep/`.

Rulings (coordinator):
- RN75-1 accepted at landing: all ten fina rows landed (five grow an already wrong-size stand-in vtable COMDAT from 2 to 3 slots; T3 nf459).
- RN75-2: fix the tracker, not the Leaf lines. The successor prepares the one-line change to `naming_status.py` (use the resolved self symbol,
  not the raw leaf text) with a before / after diff of QUEUE_STATUS over all lines; the coordinator applies it as its own `tools:` commit.
- RN75-3: no. A row that is the target of an open T3 line stays held until that line is resolved (the land_check pre rule stands);
  0x005D97F0 / 0x005D98B0 wait on T3 nf303.

Findings to carry: a table line keeps one witness, so the tracker shows one wrong binder per wrong spelling; use a compile census (every
landed source naming the member, compiled at HEAD) for access / virtual fixes, not an identifier grep. Queue line 2375 is superseded by occm
(annotated); T3 nf374's binder 0x0085BAF0 already binds MAEXXZ (line annotated).
Successor brief: `pending/2026-12-06_alloc_factories/BRIEF_DEF76.md`.
