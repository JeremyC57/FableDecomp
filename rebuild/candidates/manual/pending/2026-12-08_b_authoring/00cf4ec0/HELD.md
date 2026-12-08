# 0x00CF4EC0 CQ_ArenaHoldingScriptScript::CFanMarker::Main -- HELD (B12A run 17, 2 grades): compile-order residue (object mode)

Best source: differ/00cf4ec0.cpp (= v/p6d_nn.cpp): AUTH12 p6d + the FableWin wait test `while (!(!seh_<X>Fan.IsPerformingScriptTask()))`
at all six wait loops (FableWin 0x0361AA70 Main: IsPerformingScriptTask thunk 0x018107FE followed by movzx / neg / sbb / add at
0x0361B216, B433, B650, CA50, CC81, CEB2). Overlay hdr/engine/CTimer.h = CURRENT repo header + AUTH12's add-only
FABLE_RETAIL_CTIMER_FORCEINLINE_SET_GET (re-anchored after FABLE_STATIC_ASSERT_AT(36, ...); pin_asserts: nothing to pin).
Grades: p6d DIFFER(6180v6164) 26 hunks; p6d_nn DIFFER(6180v6164) 26 hunks (the double NOT changes no byte at /O2, as predicted).

## Trace (binl/tr2.sh = 00ddd430's c2 hook; binl/nn.txt, 290 decisions)
- ~CTimer: H path at all 25 sites, H1 x11 / H0 ... = retail's per-site split (expanded at the loop-1 returns and the loop-2 Oakvale wait,
  called 0x00CD4470 elsewhere) -- right.
- ~CScriptGameResourceObjectMovieBase: H path, H1 x7 then H0 x7 -- retail EXPANDS it at the seven loop-2 hit-scene sites too.
- (HYPOTHESIS: no B trace exists for this row) AUTH12 ESCALATE.md already shows no S / T value can do both (S>=15 always-inlines ~CTimer, S<=9 scores the movie dtor; scores are
  proportional, the movie dtor costs more). Retail = ~CTimer on H + movie dtor always-inlined, i.e. the movie dtor decided on the budget
  path (not yet compiled when Main compiled) and ~CTimer on the heuristic path (already compiled): the same mixed H/B pattern as
  0x00DDD430 (~CTimer H, ~MovieBase B) and 0x00D886B0. A one-row TU gives one path per callee (all H here).
=> EXTRA_RULES 2026-11-24: waits for object mode. No new compile-order scaffolding (coordinator ruling after run 16).
