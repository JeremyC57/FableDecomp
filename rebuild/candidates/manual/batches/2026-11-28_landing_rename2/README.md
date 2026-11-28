# Landing rename 2 (Account A, 2026-11-28): 17 T1 callers renamed onto the proven PDB spelling (data globals, one member, one ctor)

`access_fix.py --rename-pairs` (new, 2026-11-28). Input: the coordinator's scripted share of the T1 / T2 partition
(`docs/journal/2026-11/2026-11-28_naming_resume_plan.md`): 189 lines where caller and PDB spelling differ only in the member identifier or
in a single-segment scope token.
- **Route:** the token is renamed by whole word in the caller.
- **Proof:** HEAD and new at one path; objsec ALL_EQ under the one rename W -> P; the caller's own graded symbol is unchanged; grade PASS.
- **Identity:** each target is proven (split_fixable with P as its PDB spelling), and the table binds W to that target.
- **Header guard (advisor):** a scope whose PDB class has `engine/<Class>.h` or another include's definition is skipped, because the rename
  would create a local model of a shared-header class (r450b).

## Results
- 132 checked:
  - 17 accepted and landed;
  - 13 rejected (queued as `rename2`);
  - 102 skipped: 101 lines need a header port, and the rest have nested scopes or are not single-token. They go to the agents' next round.
- Examples: `g_VirtualHeight`, `g_screenHeight`, ... -> `VIRTUAL_SCREEN_HEIGHT`; `g_CosTable` -> `GFastCosTable`; `g_ACosTable` ->
  `GFastArcCosTable`; `PInputManager` -> `GPInputManager`; `CTCAvoidRegionExit::UpdateMaxExitWeight` -> `UpdateBestDist` (0x007E9360,
  one of rename1's held units); `CMember_00c34aa0::CMember_00c34aa0` -> `CProfile::CProfile`.

## Table
ref_scan.py compiled every landed row naming each old identifier (46 rows), excluding the edited callers:
- **NONE (8 spellings):** the old line is deleted.
- **REFS (9 spellings):** the old line stays and is rewitnessed onto a row that still references it (`REFS.tsv`).
- One `add`: `??0CProfile@@QAE@XZ` -> 0x00C34AA0.
- apply_table: delete 8, rewitness 9, add 1, 0 misses, no new multi-target symbol.

## Recheck
`logs/recheck.log`: 17 PASS, plus the 1 includer row regraded.
