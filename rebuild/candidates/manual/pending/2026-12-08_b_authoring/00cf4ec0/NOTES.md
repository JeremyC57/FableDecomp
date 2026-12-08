# 0x00CF4EC0 CFanMarker::Main (B12A run 16) -- 0 grades; TERMINAL(A) 2026-11-22 question answered; residue reclassified as compile order
## The FableWin question (pending/2026-11-22_auth16/00cf4ec0/TERMINAL.md, "instrument 3"), answered
FableWin line 887 (VA 0x0361C982..0x0361CBB3, 561 B; fw/l887.txt, fw/l887_ann.txt): the call sequence is identical to
od/vc10_line289_298.cod (GetScriptThing, GetHealth, ~CScriptThing, GetHero, Speak, IsPerformingScriptTask, IsActiveThreadTerminating,
TRetVoid::Return, the dtor chains) -- NO call to any of the listed empty functions. The +5 B is the wait-loop test:
  0361ca50 call IsPerformingScriptTask / movzx ecx,al / neg ecx / sbb ecx,ecx / add ecx,1 / jne exit   (FableWin, 9 B after movzx)
  ours: test ecx,ecx / je exit                                                                        (4 B)
i.e. the loop condition is a materialized logical NOT under a second NOT: `while (!(!seh.IsPerformingScriptTask()))`, the shape of a
wait-until macro `while (!(COND))` with COND = `!seh.IsPerformingScriptTask()`. (Same +5 B expected at the sibling CBowerstoneFan lines.)
## Hypothesis (untraced on this row): the residue is compile order (from 0x00DDD430 this run, 00ddd430/BLOCKED.md)
TERMINAL.md's "retail expands the movie dtor and calls ~CTimer at 5 of the 6 returns, so no S / T / frequency change can produce that"
is the c2 inline-PATH effect: a callee already compiled before Main is decided on the heuristic path (H), one not yet compiled on the
budget path (B). Retail = ~CTimer on H (rejected) + ~CScriptGameResourceObjectMovieBase on B (accepted), as at 0x00DDD430. A one-row TU
cannot give that mix by text alone (out of class: all H; in class: all B; the hostage 0x00D07E50 scaffolding moves single callees).
=> object mode (EXTRA_RULES 2026-11-24) or a coordinator ruling on materialization scaffolding. Not graded this run.
## Next experiment
AUTH12 p6d (pending/2026-11-22_auth12/00cf4ec0/00cf4ec0.cpp + AUTH12/AUTH13 hdr) with the FableWin wait test
`while (!(!seh.IsPerformingScriptTask()))` at the fan-hit blocks: regrade (expect no byte change at /O2: at 0x00DDD430 it changed
nothing), then trace it with 00ddd430/binl/tr2.sh (HDR=<overlay> FN=Main@CFanMarker) and check whether the movie dtor sits on B and
~CTimer on H in retail-but-not-ours, as the hypothesis predicts. The TERMINAL ruling reopens on the line-887 read (done above).
