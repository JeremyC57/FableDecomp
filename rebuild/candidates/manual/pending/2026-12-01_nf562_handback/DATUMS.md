# NF562 datums
- base1: taken after "HEAD moved" (FullDecomp 14127e071e, NF560 landed), landing marker checked absent first (tools/setup562.sh):
  agree_pdb 32,566, agree_std 5,338 (= the coordinator's figures), REPO_STABLE (work/trk/base1.stable). work/trk/base2 is an `ln -sfn`
  alias of base1 for the inherited scripts; work/base2.done is a `cp -p` of setup.done.
- Evidence-only phase (before the message): NF561's base1 rec.json (post-NF559, read only) was used for call sequences and names only.
- 2026-12-01T00:54Z NF561 landing marker: all heavy work paused. The wait is tools/waitgone562.py (an inotify blocking read on the
  scratchpad directory: no polling, no sleep). After it clears: clean.py work/inc_head work/root_head, tools/setup562b.sh (base3, addrs,
  mirrors; base2 -> base3), check the coordinator's HEAD-moved note for touched rows, lock 0x0048D400 / 0x008A7F60, tools/chain562b.sh,
  tools/job_lt562b.sh.
- 2026-12-01T01:04Z HEAD moved (NF561 landed, c00ee7fe90): no header changed since base1; none of NF561's 14 rows is in my census lists or pool; nf561 old spellings (13 + 8 demangled) hit 0 in rows / orig / census nm / new and probe objects; orig/ re-checked byte-equal to the tree. NF563 LOCKS.txt: no overlap. base3 retaken by setup562b (must read agree_pdb 32,578 / agree_std 5,340).
