# 2026-12-09 — Account B: B13 hand-authoring run (closest rows)

**Task (owner):** two Opus hand-authoring agents work the closest unmatched rows, leaving out the 33 interior rows that sit
inside landed functions. When an agent finishes, do not relaunch it. Finish with one final push.

## Setup
- Run folder: `rebuild/candidates/manual/pending/2026-12-09_b_authoring/`
  - BRIEF.md, POOL9_A.tsv / POOL9_B.tsv (ordered by closeness), BASELINE.tsv;
  - `escalated/` holds per-row notes for escalated, blocked and open rows.
- Lane copies: `/opt/fable_lane/w22/b1208/` (BRIEF9.md, STATUS9_A/B.tsv, one folder per row).
- Each agent wrote the row by hand, graded it with the lane grader, read the hunk diff, and repeated. A row still unmatched
  after 50 grades was marked for escalation.
- Mid-run correction (owner-approved), sent to B13B: toy compiles outside the grader are off-book. They count toward the
  50-grade budget, and every attempt goes through the grader.

## Landed (17 rows, 5 batches)
| batch | rows |
|---|---|
| `2026-12-09_landing_acctB_b13a1` | 0x00C52C40 CCpuInfo::GetCyrixModelName, 0x00A1BA10, 0x0089C910 (`/d2inlS11`), 0x008411D0 LHHttp2::HelperGetDocument, 0x00C6E8F0 CSalRenderDisable::Process |
| `2026-12-09_landing_acctB_b13a1b` | 0x00D886B0 (`/d2inlT23`, CQ_HeroSoulsNostroScript.h opt-in) |
| `2026-12-09_landing_acctB_b13b1` | 0x00A2F740 (`/Gr`), 0x00A3C3B0, 0x00920200 (`/d2inlT68`), 0x007C5110 (`/Gr`) |
| `2026-12-09_landing_acctB_b13a2` | 0x00875FB0, 0x00837220, 0x009C3FB0, 0x00C6DBA0 CSalRenderPan::Process |
| `2026-12-09_landing_acctB_b13b2` | 0x0084BA50 CThingSearchTools::GetAllTCsInRoughArea, 0x0074A4E0 CTCCreatureGenerator::DoNavCheck, 0x009C8C00 NGameText::CDataBank::NotifyEntryAdded |

Before B13 (same session), freed by A's naming runs: 0x0082AFA0 and 0x00C298D0 `_Insert_n` (`rtm-vs2003` /MD).

Every batch went through the full procedure: strict-header vland, pk_all on the lander's object, an includer recheck of
every touched header (or a seeded 40-row sample for the huge ones), and pick-any. Each batch README lists its debt and its
`// Inferred:` statements.

## Not landed (final states)
- **Escalated** (50-grade budget used up; for a Fable agent only if the owner starts one):
  - 0x00671600 DIFFER(1449v1450) `/Gr`: a load-order tie on the bit-7 flag;
  - 0x0070E2A0 DIFFER(618v618): a frame-packer slot split.
  - Notes in `escalated/ESCALATE_*.md`.
- **Blocked:**
  - 0x00698170 DIFFER(693v693): scheduling of the integer ops around the first IsPosInViewingFrustrum call. See `escalated/BLOCKED_00698170.md`.
  - 0x00507070 RELOCATION_MATCH at the leaf, but the leaf-bound pick-any is NEQ: retail expands the `CArray<long>` copy
    at some sites and calls it at others (compile order). Held for object mode.
- **Open** (parked with the claim released, keeping their run-2 state):
  - 0x00837570 DIFFER(697v697), 7 hunks: frame-packer liveness of the conditional flag;
  - 0x00C461E0 DIFFER(162v163) `/Op`, 11 hunks: CAmbientCube::InterpolateLevel; retail mixes stock enregistered x87 corners with `/Op`-style memory homes, a hybrid no tried spelling gives (see `escalated/NOTES_00c461e0.md`).

## Count
- On the dashboard, 49,369 of 49,568 original catalog functions are landed as genuine C++ (99.599%), which leaves **199**. Before B13, 211 original catalog rows were not landed; the 17 landings bring that to 194.
  - 194 of the 199 are not landed: 163 real function starts plus 31 interior rows.
  - The other 5 are landed as `baked_address`, so they don't count as genuine.
- `UNMATCHED_ROWS.tsv` has 228 rows:
  - 194 `original` (163 real, 31 interior);
  - 34 `gapscan/boundary` (32 real, 2 interior).
- The 33 interior rows sit inside landed functions and wait on the owner's bounds ruling.
- Leftover sources for the six unlanded B13 rows are in the run folder, one folder per row.

## Gotchas recorded
- A test for a `/MD` row must be self-contained (no static-runtime link). `$S/tools/recheck.py` must be synced from
  lane_tools, or it drops `Compiler` and returns SRC_FAIL.

## Later the same day: interior rows ruled (owner)
- **Question.** The owner asked whether the rows inside landed functions could be landed. They can't be landed as separate code: the
  parents already reproduce their bytes. The owner then approved counting them through the parent, as grade `interior_of_parent`.
- **What changed.**
  - `rebuild/manifest/interior_rows.tsv` lists 35 rows: the 33 interior rows plus the two retired stand-in catch tails, 0x009F5DE9
    and 0x00A446F4.
  - `tools/landed_metrics.py` counts each row while its parent is genuine, and the dashboard has a row for the new grade.
  - `unmatched_now_build.py` skips these rows.
  - Rule: EXTRA_RULES "2026-12-09 owner ruling".
- **Count after the ruling.** 49,401 of 49,568 original catalog functions are landed as genuine C++, which leaves **167**:
  - 163 not landed, matching the 163 `original` rows in UNMATCHED_ROWS;
  - 4 `baked_address` rows. 0x009F5DE9 was the fifth; it now counts through its genuine parent.

## Headline switched to all known functions (owner)
The owner pointed out that the original catalog is outdated and asked to report against all known functions.
- The README snapshot and COVERAGE.md headline now use 58,441 / 58,640 (99.66%), which leaves **199**:
  - 195 not landed (163 catalog rows, 32 gap-scan / boundary rows);
  - 4 `baked_address` rows.
- The original-catalog figure (167 left) stays as a secondary line.
