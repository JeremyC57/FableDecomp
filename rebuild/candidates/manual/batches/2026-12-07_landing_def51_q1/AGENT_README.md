# runs/q1 (DEF51): Q50-1, the implicit ~CSubDefClassBase as the engine/CSubDefClassBase.h default, with a keep-declared opt-out

Rows: 0x00682810 0x00603000 0x00680050 0x007CCF50 (the opt-out rows). No self, table, relabel or descriptive change; 0 tracker moves.

## What changes
- `HEADERS/engine/CSubDefClassBase.h`: no dtor declared by default (Ego_r TPI 0xB319 / FableWin 0xCA72: `public virtual compiler-generated`).
  `FABLE_RETAIL_CSUBDEFCLASSBASE_DECLARED_DTOR` keeps the old `virtual ~CSubDefClassBase() { }`. The header comment says it is not the retail
  model and is listed debt (coordinator amendment 1). DEF49's `..._IMPLICIT_DTOR` is now the default and has no effect (it also wins over the
  opt-out if a TU ever defines both).
- The 4 rows define the opt-out (3 lines above `#define FABLE_RETAIL_DEF_CLASS_BASE`, line count of the code below unchanged). Each is listed
  debt: HELD.tsv / NAME_FIXES.tsv "re-port under the implicit dtor". With the implicit dtor, VC7.1 swaps two independent loads in their leaf.

## Includer census (coordinator amendment 2: object regrade of every includer)
`evidence/CENSUS_SUMMARY.txt`. The full lists are in the agent's `q1/`.
- **Set (method 1).** `closure.py` builds a textual include closure that over-approximates. Every `#include` is literal (no macro includes
  anywhere in the tree). An edge is any file the include string could resolve to, by own directory or by path suffix (any search directory).
  It walks rebuild/, tools/, lift/, refs/ and share_openfable/.
  - Result: 4,365 .cpp = 3,769 catalog sources (all 3,769 found in build_candidates.ps1; no catalog CompilerFlags carries /FI, /I or /D) +
    596 tests.
  - The other closure .cpp files are rebuild/candidates/manual (not built).
- **Check (method 2).** `clang -E` with line markers on every other landed source and test (111,723 files): 0 include the header.
  - 79 embed a flattened copy of it ("Begin shared header"; frozen text, not affected by this run). That is 53 landed sources and 26 tests,
    listed in EMBEDDED_COPIES.txt.
  - Those 53 sources carry the declared ~CSubDefClassBase outside the header: a model follow-up (HELD.tsv), not a byte change.
  - 2 ERR: integration tests whose headers are outside the closure.
- **Reconciliation.**
  - DEF50's 4,368 = its 4,221-line grep + 6 tests + 141 Option S. The 6 tests are flattened copies, not includers.
  - DEF49's 4,224 = 4,218 files that are all in this closure + the same 6 flattened tests. DEF50's grep added 3 rows that landed after DEF49.
  - This set = DEF50's 4,368 − the 6 flattened + 3 landed since DEF50 (0x00743F90, and the 0x006BC510 / 0x006BC1D0 tests).
  - Every Option S thin row is in it: the closure follows `.cpp` includes.
- **Regrade.** Each object is compiled twice with VC7.1: HEAD (W/rebuild/include) and NEW, using catalog flags for sources and /Od /W3 for
  tests, as grading does. NEW uses a **full copy** of the include tree with the new header. An overlay directory is not enough: MSVC searches
  the open includers' directories first, so `fable_game.h` and the other root headers would still pick up the repo copy (DEF50's census used
  an overlay).
  - Pass 1: 4,080 SAME, 124 alignment-only (`??1CSubDefClassBase` loses its 16-byte COMDAT alignment, F50-4), 161 DIFF.
  - Pass 2 recompiled the 161 with HEAD and NEW from one tree path, swapping only the header (header `__FILE__` strings). Result: 2 sources
    differ only in `$SG` string-label numbers (0x00DA8510, 0x00E0A510; pk_all HEAD = NEW), and 159 /Od test objects all PASS on both sides
    (catalog PassPattern).
  - **Newly NEQ: 0. Newly EQ: 0.**
- The opt-out rows were compiled at one source path (anonymous-namespace names hash the path): HEAD source + HEAD header = DEF51 source + NEW
  header, SAME on all 4 (`ONE_PATH_COMPARE.txt`; coordinator amendment 3).
  - `GRADE_headsrc_under_newheader_*.txt` shows land_check's possible flag: HEAD source under the new header grades DIFFER on all 4 (that is
    why the opt-out exists).
- **Pinned to wt_DEF51 HEAD.** For rows landed since then (BEH59 and others), run at landing, from the repo root with the lane env
  sourced and S set:
  `bash runs/q1/evidence/q1_delta.sh /home/user/FableDecomp <this run dir> <scratch dir>`.
  - It recomputes the closure, takes the files not in evidence/closure.txt, makes the three per-worker include-tree copies, and runs
    census51.py in SWAP mode (one path per pair).
  - Every line must read SAME or ALIGN.
  - Self-checks: on wt_DEF51 it finds 0 delta files; on the 4 opt-out rows with the final files it gives 4 SAME (ONE_PATH_COMPARE.txt).

## Gates (evidence/)
- **Grades:** 4/4 RELOCATION_MATCH PASS, strict headers + strict leaf, with the full NEW tree as the overlay. HEAD source + HEAD headers:
  4/4 RELOCATION_MATCH.
- **relsym:** 0 problems. **ppcheck:** same 4/4.
- **pk_all v HEAD:** identical EQ / NEQ / NOADDR counts and symbol lists on all 4.
- **vtgate2 / stock vtmi:** new = HEAD on all 4. 0x00680050 is BAD on both sides: CAnimFilterBase / NoGroup ??_E slots, pre-existing.
- **hdrcheck2:** CHANGED. `FABLE_RETAIL_DEF_CLASS_BASE`=DIFF by ruling: it is the only macro that gets past the header's `#error`, so it is
  the real default. The other macros read same[0](cpp-err), which is vacuous. The pair checks below replace them (all equal):
  - HEAD default = NEW + DECLARED_DTOR
  - HEAD + IMPLICIT_DTOR = NEW default = NEW + IMPLICIT_DTOR
  - HEAD + CTOR_INLINE = NEW + CTOR_INLINE + DECLARED
  - HEAD + CTOR_INLINE + IMPLICIT = NEW + CTOR_INLINE
- **R52-1:** one VC7.1 link of the 4 declared-form objects with 5 implicit-form includer objects (4 Alloc rows that emit `??1CSubDefClassBase`,
  and 0x00454647), both orders: 0 LNK2005. No stand-in is kept.
- **R41-1:** the census above.
- **Tracker:** 0 moves (trkrun).
- **Witness:** 26/26 table lines of the 4 rows reproduced. One derived `??_ECAnimFilterNoGroup@@UAEPAXI@Z` line (0x00680050 slot) is not
  landed (derived-lines rule).
- **Stock land_check pre:** screen OK; it stops at the missing DEF51 claim line. lcrest (results, stale, HEAD grade + pk_head): PASS.

## Landing
Apply HEADERS/engine/CSubDefClassBase.h and the 4 rows together. Run the census delta first if any includer landed after wt_DEF51.
