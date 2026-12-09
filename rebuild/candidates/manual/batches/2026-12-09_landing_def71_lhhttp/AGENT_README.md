# run lhhttp (agent DEF71, 2026-12-09): B's queued LHHttp2 name fixes on A rows -- 0x00840070 Close, its binder 0x00563410, 0x0083F640 GetLocationPort (queue lines acctB_b13a1)

**Grading note (read first): `HEADERS/engine/LHHttpHeaderStatus.h` includes its siblings by bare name (`#include "LHHttp2.h"`), so `HEADERS/` alone as FABLE_HDR_OVERLAY cannot
compile row 0x0083F640 (LHHttp2.h not found; a cl error spins Wine). I graded `new` with the overlay `GRADE_OVERLAY/` (the changed header plus UNCHANGED copies of
engine/LHHttp2.h and engine/LHNetworkTypes.h; = my x/hov_lhhttp) and the `after` tree with the header installed in the sandbox root and an empty overlay. Once the header is
installed in rebuild/include the problem does not exist. tools/after.sh and tools/ppcheck.sh were patched for this (one line each, marked DEF71).**

HAND_TABLE_CHANGES is empty. One header change (add-only opt-in; the header also carries a B opt-in, and B's includer 0x008411D0 is in the ppid proof and was regraded read-only).
Base wt_T1B2 at e7eb469b38.
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line, no open claim): 00840070 00563410 0083f640. None is B's (B's rows here are 0x008411D0 and 0x0055F710: not touched).

| row | self old -> new | what |
|---|---|---|
| 0x00840070 | `?Close@LHHttp2@LHNetworkLib@@QAEJXZ` -> `?Close@LHHttp2@LHNetworkLib@@QAE?AW4LH_RETURN@2@XZ` | return type LH_RETURN from engine/LHNetworkTypes.h (was `long`); the class model stays row-local |
| 0x00563410 | `?AbortWithMessage@CTCHeroOnlineScoreboard@@QAEXABVCCharString@@@Z` (unchanged) | calls-only: its row-local LHHttp2 declares `LH_RETURN Close()` (was `void Close()`) |
| 0x0083F640 | `?GetLocationPort@@YIGPAUS@@@Z` -> `?GetLocationPort@LHHttpHeaderStatus@LHNetworkLib@@QAEGXZ` | header port onto engine/LHHttpHeaderStatus.h (retail struct, `_LOCATION`) with the new `_GETLOCATIONPORT_DECL_ONLY` |

Header (HEADERS/engine/LHHttpHeaderStatus.h, +5 lines, nothing moved): `FABLE_RETAIL_LHHTTPHEADERSTATUS_GETLOCATIONPORT_DECL_ONLY` declares `unsigned short GetLocationPort();`
for the owner row; B's `_GETLOCATIONPORT` (inline body, row 0x008411D0) is untouched. ppid (logs/ppid.txt): 5 landed includers same (among them B's 0x008411D0);
control 0083f640 DIFF, the other two rows same.
Table (TABLE_CHANGES.tsv): 1 delete, `?Close@LHHttp2@LHNetworkLib@@QAEXXZ` -> 00840070 (witness 00563410); the LH_RETURN line exists (witness 008411d0, B's row). Census
(evidence/CENSUS_only_binder.txt): only 0x00563410 declared LHHttp2::Close as void.
SELF_SYMBOLS: 2 lines. relabel.tsv: 0083f640 -> LHNetworkLib::LHHttpHeaderStatus::GetLocationPort (class label was un-namespaced).

## B row exposure (evidence/B_ROWS_REGRADE.txt)
The self line for 0x0083F640 gives `?GetLocationPort@LHHttpHeaderStatus@LHNetworkLib@@QAEGXZ` an address for the first time, and B's 0x008411D0 object carries a pick-any copy of it
(the inline body). Regraded read-only: RELOCATION_MATCH PASS; pk_all of its object against the after tables: the copy is **EQ** at 0x0083F640 (NOADDR at HEAD).

## Evidence / inference
- Close: Ego_r.pdb 0x0084EB80 + FableWin.pdb 0x029E7710. GetLocationPort: Ego_r.pdb 0x0084E800 + FableWin.pdb 0x029E6310. Nothing inferred.

## Gates (evidence/)
- Non-strict 3 x RELOCATION_MATCH PASS at head, new, after. Strict: 0083f640 HEADER_POLICY -> RELOCATION_MATCH PASS; 00840070 / 00563410 HEADER_POLICY as at head (row-local models).
- relsym 0 problems; pk (worktree and main + run) unchanged, 0 NEQ; postsim 0 holds; purity genuine x3; passchk 0 bad; ppcheck 3 same; vtgate2 / vtmi OK; witness 3 table lines +
  3 leaves reproduced, 0 other-spelling; land_check pre PASS, rest PASS (both grade HEAD only; no overlay involved).
- Tracker (main, fresh before): 0083f640 agree_unverified -> agree_pdb; 00840070 split_fixable -> agree_pdb.
- Tests unchanged.
