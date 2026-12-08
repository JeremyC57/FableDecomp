# NFB15 do-while oracle probe (2026-12-08): 0x00D75060 and 0x00EB8900

This is evidence only; no row was edited. Method (T1B13 / T1B14):
- The c2.dll 13.10.3077 inline-decision hook (binl/binlf2.py). A forced callee prefix takes c2's budget path (esi=0 at 0x1078CFCA), optionally
  only at chosen TU-wide ordinals (cfg idx).
- binl/trf.sh compiles with FABLE_ROOT = the NFB15 sandbox (wt_BEH69 plus main's newer files), no overlay, and base flags (/O2 /Oy /W3).
- binl/ev.sh: rc (relocation-masked bytes v Fable.exe), cs (call-sequence diff lines), slot pairs.
- Harness check: both landed head forms compile EQ (d7head 4044, ebhead 2964, cs 0).
- Plain forms (src/*_plain.cpp): every `do { if (IsActiveThreadTerminating()) return; } while (0);` becomes `if (IsActiveThreadTerminating()) return;`.
  Everything else is unchanged; 0x00D75060 keeps its inline_depth(0) regions.

| row | plain | forced set | result | class |
|---|---|---|---|---|
| 0x00EB8900 | 2948, cs 3 | ~MovieBase at ordinal 3 only | **EQ 2964**, cs 0, same .text as head | compile_order (one-site set only; whole-callee set fails) |
| 0x00EB8900 | | ~MovieBase at all 15 sites | 3060 (budget accepts all) | |
| 0x00EB8900 | | all 8 heuristic-accepted callees (+ ~MovieBase) | 3060 (3124) | |
| 0x00D75060 | 3481, cs 31 | ~STB 4-6 + ~CScriptThing 22-26 | 3753, cs 19 (budget share exhausted: 4/8) | source |
| 0x00D75060 | | ~STB + ~CScriptThing, all sites | 4041, cs 69 | |

## Caveat for the coordinator (0x00EB8900)
- The EQ set is one site. A callee compiled after Main would put every site on the budget path.
- Here the budget accepts every site with a wide margin, so a whole-callee split gives 3060, not retail.
- This is weaker than T1B13's 0x00D0FE80 (an all-sites set gives EQ). It is like 0x00EEA240 (R-T1B14-2), but the running-total argument there
  does not apply: the share never comes near the size.
- So the do-while and the one-site force are two equivalent emulations of one site decision. Neither is a proven retail mechanism.
- The one-ordinal EQ follows by construction: it reproduces the do-while form's single accept. It shows the residue is one inline decision, not
  that compile order caused it. Ruling asked: RULINGS_NEEDED R-NFB15-1.
- drafts/00eb8900_debt_line.txt is the relabel draft, for use only if the coordinator rules compile_order for a one-site set.
- Otherwise the row keeps its per-site "unproven" note.
