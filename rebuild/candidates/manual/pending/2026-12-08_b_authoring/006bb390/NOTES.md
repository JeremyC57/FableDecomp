# 006bb390 CGameTimeManager::IsTimeBetween(long,long) -- run 18 (B12B): parked at DIFFER(259v265) after 12 grades (moving on per the ~12-grade rule)
Best: differ/006bb390.cpp (= v/c3.cpp; also v/c1, c2, d2, d3 give the same 259v265, 4 hunks). Shared header engine/CGameTimeManager.h
(FABLE_RETAIL_CGAMETIMEMANAGER_FULL, no overlay). GetTimeFrom24HourClock defined first in the TU (retail 0x006BB350, out of line, NO row and
no binding): its c3 spelling `time = (clock % 100) / 60.0f; time /= 24.0f; time += (clock / 100) / 24.0f;` compiles to retail 0x006BB350 EQ
(51 bytes, cmpfn.py). FableWin 0x02460770 spells it hours-first with double literals (fdiv qword 24.0 / 60.0); a VC10 debug build.
Measured (this run):
- FableWin pure forms (a1 double literals, a2/b3 float, a3 casts): the 1/60*1/24 pair folds into one constant (238/235 bytes). One-statement
  minutes-first (b1) folds too. Named minutes (c2), in-place /= (c3), draft day-fraction locals (c1): no fold, 259v265.
- if/return-true/false form needed (`mov al,1` / `xor al,al`); the FableWin return-expression form gives `mov eax,1`.
- Residue (all 259 variants): retail's 4th expansion (wrap-around arm, Time < Conv(end)) is hours-first, so its suffix before the shared
  faddp tail differs from the start<end arm's (which keeps one more fmul before `jmp`). Tried: reversed compare Conv(end) > Time (d1, 286:
  breaks the cross-jump), else arm as two ifs (d2), all conversions on the left (d3): unchanged.
- Next ideas: a scope/temporary around the 4th conversion (e.g. a named local end_time in the else arm only), or the else arm written
  through the private float overload IsTimeBetween(Time, start_f, 1.0f) || IsTimeBetween(Time, 0.0f, end_f) (out of line at 0x006BB5B0:
  check retail does not call it here -- it does not, so only an inline form would do).
