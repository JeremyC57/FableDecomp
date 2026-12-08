# 0x00DDD430 CPrisonRaceStartingGuard::Main -- BLOCKED (B12A run 16, 4 grades): residue is (hypothesis, 4 of 5 callees traced) c2 compile order
Best landable-direction source: v/b0.cpp (= differ/00ddd430.cpp) DIFFER(1852v2044), FableWin form, no devices.
## Evidence (traces: binl/tr.sh = 00ee91e0's c2 hook; binl/vec.py prints per-callee path+decision vectors)
c2 decides an inline callee on the HEURISTIC path (H, per-site frequency) when that callee was compiled BEFORE Main, and on the
BUDGET path (B) when it was not (pipe order in binl/*.json). Retail's Main is MIXED:
| callee | retail (listing) | needs |
| ~CTimer (9 sites) | called everywhere (0x00CD4470 at 2 pads), TimerIndex in ebp | H, all 0 |
| ~STB | opened at the first in-loop exit, called 0x007E74D0 elsewhere | H (b0 pattern) |
| map ctor / map[] / ~map | ctor opened (malloc), [] 0x00CD3D2E and ~map 0x00CDBFB0 called | H |
| STB operator= | opened (0x0099A3B0 + inline ShareData / ReleaseData) | B for op=, ShareData opened |
| ~MovieBase (3 sites) | opened, CCountedPointer<Movie> dtor 0x006E7AB0 called | B |
- b0 (out of class): every callee H -> ~Movie / STB op= called (DIFFER 1852v2044).
- c0 (in class, R1/R2 opt-in in hdr/): every callee B -> ~CTimer opened at all 9 sites, ~STB / map opened.
- c1 = c0 + necklace scaffolding (hostage 0x00D07E50 device): ~CTimer H all 0 (= retail).
- c2 = c1 + PhaseOne scaffolding: ~STB H (= retail), ~Movie B (= retail), STB op= B; still map ops B (opened, retail calls) and ShareData
  called (retail opens). No existing header opt-in found that materializes the map<CCharString,STB> chain without ~MovieBase.
- Flag sweep /d2inlT20..150, /d2inlS10..40 was traced on a3 (the record draft) only: no value fixes it there. Flags on the in-class
  c2 text are UNMEASURED.
- The model (H = compiled before Main, B = not yet) explains 4 of the 5 table rows; the STB operator= row (op= opened with ShareData /
  ReleaseData opened) was reproduced by NO configuration (b0 calls op=, c1/c2 call ShareData).
- FableWin's IsPerformingScriptTask wait loop is `while (!(!seh_me.IsPerformingScriptTask()))` (neg/sbb/add at 03877cec, as at the
  fan marker 0x00CF4EC0 line 887); applied in b1 / overlay: bytes and vectors unchanged (traces b1, c3).
## Why blocked
EXTRA_RULES 2026-11-24 (owner): rows whose residue is proven to be compile order are not fixed with row devices; they wait for object mode
(retail compiles register_scripts.obj's in-class Mains lazily, after other quests' functions have compiled some callees but not others).
The hostage row 0x00D07E50 landed with PhaseOne / necklace scaffolding (Inferred, same-TU precedent 0x00D0C410 / 0x00D09010); this row
would need that scaffolding plus a further materializer for the cast-map chain. Coordinator / owner decision: (a) object mode, or
(b) extend the scaffolding device (then: R1 opt-in in hdr/, port landed Alloc 0x00DDC500 onto ..._STARTINGGUARD_FACTORY).
## Measured negative (do not repeat)
a1 record draft 2112v2044; a2 out-of-line ~CTimer 2060v2044 (spills TimerIndex); a3 plain inline = a1; do-while(0) around the cast
assignments heats STB op= but FableWin lines 447/448/450 leave no room for it (contradicts the line table).
