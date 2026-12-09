# agent DEF71 hand-back (2026-12-09, naming lane, account A)

Base: worktree wt_T1B2 at e7eb469b38. Work dir: this directory. No git was run; nothing was written outside this directory. Only literal absolute paths under this
directory were deleted. tools/clean.py was not copied.
Each run dir under runs/ has README.md, RESULTS.tsv (old / new full symbols), reasons.json, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, relabel.tsv, T3_PULL.tsv,
CATALOG_CHANGES.tsv, EXPECTED_MOVES.tsv, rows/, orig/, head/, evidence/ (HEADERS/ + logs/ppid.txt where a header changes). runs/EXPECTED_MOVES_ALL.tsv lists every expected move.

## Runs, in landing order (7 runs, 13 rows)
| run | rows | what | state |
|---|---|---|---|
| nymph | 0080f270 | CTCNymph::PickNewTargetPos parameter port; stand-in GetValidPositions line deleted; T3 nf308 pulled | landed (coordinator) |
| ctex | 0042913a 005669c0 0041bd80 | CCountedPointer<CTexture> ShareData / Reset / DeleteData selves onto engine/CCountedPointer.h; T3 tracker 0x0041BD80 pulled | landed (coordinator) |
| sbdir | 0055ea80 0055fc90 | GetSaveDir -> NResourceDirectoryNames::GetScoreboardImageCacheDir; opt-in in fable_resource_directories.h; witness move (HAND line) | landed (coordinator) |
| lhhttp | 00840070 00563410 0083f640 | LHHttp2::Close LH_RETURN, LHHttpHeaderStatus::GetLocationPort member; opt-in in engine/LHHttpHeaderStatus.h; GRADE_OVERLAY note | handed back, queued |
| lhopen | 0083fb20 | SetConnectionDetails -> LHHttp2::Open(string, port); RN71-1 = (b): lands, B's 0x0055F710 left to B | handed back, queued |
| stlsel | 0084b6e0 009ca950 | placeholder-element vector::_M_insert_overflow selves onto stlport/fable_containers.h | handed back, land-ready |
| lstpb | 007c5080 | list push_back self U?$allocator -> V?$allocator | handed back; land_check holds on T3 acctB_b13b1 (not resolved by the run) |

## Held / not started: HELD.tsv, DEBT.tsv. Rulings: RULINGS_NEEDED.tsv (all three answered by the coordinator; answers in the file).

## Things a later agent should know
- A run header that includes siblings by bare name (`#include "LHHttp2.h"` in engine/LHHttpHeaderStatus.h) cannot be graded with the bare HEADERS/ overlay. Put the changed header
  plus unchanged sibling copies in `x/hov_<run>` and grade with `HOV=$A/x/hov_<run> bash tools/grade_run2.sh <run>`; tools/after.sh and tools/ppcheck.sh pick that directory up.
- A new self line can give an address to a symbol that had none (0x0083F640). Then regrade, read-only, any other landed row (also B's) that emits a pick-any copy of it and run
  pk_all on its object against the after tables (runs/lhhttp/evidence/B_ROWS_REGRADE.txt shows the form). The run gates compile only the run's rows.
- CCountedPointer<T>::Reset explicit instantiations need FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA when the owner ReleaseData<T> is the Data-first body, or the object's pick-any
  ReleaseData copy is NEQ (NF532-4).
- tools/grade_run2.sh takes MS=ns to grade non-strict only (read-only regrades of other rows).
- reloc_bindings.tsv in the worktree has the SetConnectionDetails -> 0083fb20 line (witness 0055f710) twice.
- T3 lines can hold a row for a reason the run cannot resolve (nf373, def60_bq409, acctB_b13b1): rowchk's T3col23 column shows it before any work is done.
