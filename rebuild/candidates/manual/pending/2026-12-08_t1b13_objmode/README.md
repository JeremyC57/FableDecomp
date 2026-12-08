# T1B13: two script rows proven to be compile-order residue (2026-12-08, R-T1B13-1); they wait for object mode

Agent T1B13 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B13.md`). These rows are held under EXTRA_RULES 2026-11-24: their residue is
proven to be compile order, so no row device may fix it.

- **0x00D0FE80 CQ_BanditCampBossBattleScript::ProcessHostageCutscenes** (00d0fe80/README.md).
  - The plain form grades 2870 v 2921. The only call residue is the three movie-base dtor sites.
  - Oracle: account B's binl c2 hook (B12A run 16, `pending/2026-12-08_b_authoring/00ddd430/binl/`) plus a force (binlf.py). It treats
    `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` as not yet compiled, which sends it down c2's budget path. With that, the plain form compiles
    EQ 2921, byte-identical to retail, with 0 call-sequence diffs.
  - A `do { } while (0)` round each movie scope also matches (00d0fe80_dowhile_match.cpp). It is kept for reference only: it emulates the
    compile-order split and is not retail's construct. The withdrawn batch's records are in b1_withdrawn/.
- **0x00D109F0 CQ_BanditCampBossBattleScript::BanditKingMissionProcess** (00d109f0/README.md).
  - With the same force, the plain form reaches size EQ 3890 and call sequence EQ.
  - A separate frame residue remains (0xAC v 0xA4, 29 slot pairs). Object mode may or may not settle it.

## What it means
- This is a second traced script row (after B's 0x00DDD430) where retail compiled one callee late: the movie-base dtor takes the budget
  path, everything else the heuristic path.
- The landed rows 0x00D75060 / 0x00EB8900 match by a `do { } while (0)` per-site lever (on terminate checks, each with an "unproven"
  marker). They may be the same residue in disguise. That question goes to the owner, with B's scaffolding question; A does not un-land them.
- **Object mode Gate 0** (EXTRA_RULES 2026-11-24) needs the stock compiler to reproduce this without a hook. Both rows are candidates for its
  control set.
