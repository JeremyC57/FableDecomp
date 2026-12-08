# 0x00DDD430 NScript::CQ_PrisonRaceScript::CPrisonRaceStartingGuard::Main (B12A run 16)
## Lessons that apply
1. Per-site inline split = c2 heuristic `(c/f+6c)/7 < 74` (f<=1) / `(c/f+2c)/3 < 74` (f>1); wrappers only make sites hotter (INLINE_DEPTH_REVISIT 2026-11-03).
2. Trace inline decisions before grading (binl/tr.sh, copied from 00ee91e0; OBJ_OUT=<obj> also leaves the object for tools/cmp.py).
3. In-class Main (EXTRA_RULES 2026-11-27 R1/R2) changed the per-site decisions by itself in 0x00D07E50 (run 15); needs ctor + Alloc in the same opt-in.
4. Re-author to FableWin before shape work (fw/ann.txt): TRetVoid _Fail_Val.Return() at every exit, GetMasterData(), CTimer operator>.
5. CTimer.h: an inline ~CTimer keeps TimerIndex in ebp as retail; out-of-line spills it (a2).
## Grades
- a1 (record draft, HEAD opt-in name ..._MAIN): DIFFER(2112v2044) 26 hunks. ~CTimer trace (9 sites): 111001000; retail = all called (000000000).
- a2 (~CTimer out of line): DIFFER(2060v2044) 30 hunks: TimerIndex reloaded from [esp+0x14] + loop-head align pad; cast-block zero reg ebp v ebx.
- a3 (plain inline instead of __forceinline): = a1.
- Sweep (trace only, not graded): /d2inlT20/40/60/80/100/150 and /d2inlS10/20/40: no value gives ~CTimer all-reject without flipping
  the rest (T20 000001000 but 63 decisions; S* all 1). Flag route measured negative.
## Run 16 (later): mechanism found -> BLOCKED (see BLOCKED.md)
- b0 FableWin re-author (TRetVoid, for-scope loop, operator>, Game ref, map named mymap in c*): DIFFER(1852v2044) 23 hunks (graded).
- H/B path = whether the callee was compiled before Main (trace pipe order). Out of class = all H, in class = all B; retail mixed.
- c1 (+necklace) and c2 (+PhaseOne) traces: ~CTimer, ~STB, ~Movie as retail; map chain / ShareData still wrong. Not graded.
- Next (if the coordinator allows scaffolding): find a same-TU materializer of the map<CCharString,STB> chain and ShareData that
  does not compile ~MovieBase or STB::operator=; else object mode.
- b1 = b0 + FableWin's double-NOT IsPerformingScriptTask wait test (03877cec neg/sbb/add); traces b1 / c3 (c2 + same in overlay): bytes and vectors unchanged. differ/ = b1. Flags on in-class text unmeasured; STB op=/ShareData row unexplained by the model.
