# Codex pass 33 naming: closing summary

905 landed rows staged and gated in 29 groups; 455 units not applied (`NOT_APPLIED.tsv`).

| Group | Rows | Forms | Tests | Status moves | To agree_pdb | To agree_std | To agree_descriptive | Residual binders |
|---|---:|---|---|---:|---:|---:|---:|---:|
| g01 | 5 | 5 minimal | 5 landed | 1 | 0 | 0 | 0 | 2 |
| g02 | 31 | 31 hybrid | 31 landed | 50 | 40 | 1 | 0 | 13 |
| g03 | 36 | 36 hybrid | 33 landed, 3 codex | 36 | 34 | 0 | 0 | 0 |
| g04 | 36 | 36 hybrid | 32 landed, 4 codex | 37 | 36 | 1 | 0 | 0 |
| g05 | 32 | 32 hybrid | 31 landed, 1 codex | 42 | 32 | 6 | 0 | 0 |
| g06 | 35 | 35 hybrid | 35 landed | 30 | 28 | 0 | 1 | 5 |
| g07 | 35 | 35 hybrid | 34 landed, 1 codex | 27 | 18 | 7 | 0 | 10 |
| g08 | 98 | 98 hybrid | 93 landed, 5 codex | 64 | 42 | 18 | 0 | 31 |
| g09 | 36 | 36 hybrid | 33 landed, 3 codex | 26 | 15 | 6 | 2 | 8 |
| g10 | 48 | 48 hybrid | 47 landed, 1 codex | 50 | 16 | 31 | 3 | 0 |
| g11 | 28 | 28 hybrid | 27 landed, 1 codex | 14 | 1 | 8 | 4 | 0 |
| g12 | 49 | 49 hybrid | 45 landed, 4 codex | 17 | 0 | 3 | 13 | 9 |
| g13 | 4 | 4 hybrid | 4 landed | 1 | 0 | 1 | 0 | 0 |
| g14 | 31 | 31 hybrid | 30 landed, 1 codex | 25 | 0 | 19 | 6 | 0 |
| g15 | 36 | 22 hybrid, 14 leaf-only | 35 landed, 1 codex | 14 | 0 | 4 | 9 | 1 |
| g16 | 36 | 21 leaf-only, 15 hybrid | 35 landed, 1 codex | 11 | 0 | 2 | 7 | 0 |
| g17 | 35 | 33 hybrid, 2 leaf-only | 35 landed | 17 | 0 | 0 | 16 | 0 |
| g20 | 26 | 23 hybrid, 3 leaf-only | 26 landed | 19 | 0 | 0 | 19 | 0 |
| g21 | 14 | 12 leaf-only, 2 hybrid | 14 landed | 0 | 0 | 0 | 0 | 0 |
| g22 | 26 | 26 hybrid | 26 landed | 35 | 33 | 0 | 0 | 1 |
| g23 | 35 | 35 hybrid | 32 landed, 3 codex | 35 | 35 | 0 | 0 | 0 |
| g24 | 35 | 35 hybrid | 35 landed | 36 | 35 | 1 | 0 | 0 |
| g25 | 21 | 21 hybrid | 21 landed | 22 | 19 | 3 | 0 | 1 |
| g26 | 18 | 18 hybrid | 18 landed | 6 | 2 | 0 | 4 | 3 |
| g27 | 2 | 2 hybrid | 2 landed | 0 | 0 | 0 | 0 | 0 |
| g28 | 32 | 21 hybrid, 11 leaf-only | 32 landed | 22 | 0 | 19 | 1 | 1 |
| g29 | 34 | 23 leaf-only, 11 hybrid | 34 landed | 9 | 0 | 9 | 0 | 0 |
| g30 | 23 | 15 leaf-only, 8 hybrid | 23 landed | 7 | 1 | 6 | 0 | 0 |
| g32 | 28 | 28 leaf-only | 28 landed | 0 | 0 | 0 | 0 | 0 |
| **total** | **905** | 771 hybrid, 129 leaf-only, 5 minimal | 876 landed, 29 codex | **653** | **387** | **145** | **85** | 85 |

## Corrections to the gross numbers
- The per-group moves above are each group's own EXPECTED_MOVES (gross 653). **fix1** then put back 27 table lines that g02-g14 had deleted
  while landed rows still bind them (my census defect: it ran without the lane environment in the background queues), which moved 19
  addresses back from an agree status to a split and gave 5 split addresses a spelling back. Net of fix1: 634 status moves.
- **fix2** removed 15 descriptive_names lines that registered placeholder-class names (0 moves). **fix3** rewitnessed the stale
  `g_framesPerSecond` line of 0x00643F13 (0 moves; the fourth held5 NAME_FIXES line).
- Tracker totals, session start -> after the last landing (other agents' landings included): agree_pdb 34,517 -> 34,893; agree_std 5,691 -> 5,850;
  agree_descriptive 2,315 -> 2,453; standin 8,050 -> 7,918; split_unknown 5,522 -> 5,254; split_fixable 3,297 -> 3,164; agree_unverified 3,298 -> 3,238.

## What the gates do not prove (`CENSUS_COVERAGE.tsv`)
- Residual-binder census, 597 table lines over all groups: for 344 the old identifier occurs in at most 80 landed sources and every one was
  compiled; for 227 the identifier is common (more than 80 sources), so only the sources that also name the target address were compiled
  (190 of those lines were deleted, 37 rewitnessed); for 26 there is no usable identifier and the sources naming the address were compiled.
  A binder that takes its declaration from a header and never cites the address in its text is not seen on the second path. A full check
  (relocation pairs of every landed row, cached) would close this; it is about 58,000 compiles and was not started.
- "Compiler / STL generated" follows the tracker's own agree_std rule. 14 (address, symbol) pairs from cited units pass on that rule though
  the name is a Fable template instance or the vftable of a descriptive class (`??_7CSample@@6B@`, `??_7CMemorySample@@6B@`,
  `??_7CAmbientVolumeVisitor@@6B@`, `??_7CCodaPlayback@@6B@`, `??_7CSoundEventGroup@@6B@`, three `CVectorMap<...>::LowerBound` and one
  `CPersistContext::TransferVectorOfSubComponents<...>` instances, `_POINT_CALL_FRIEND_DISTANCE`, `_kPi` / `_kTwoPi` / `_kMinusPi`). None comes
  from an uncited unit (their 34 such spellings are all `std::` or compiler symbols). They have no descriptive_names line.

## Not applied, by reason

| Reason | Units |
|---|---:|
| PK | 89 |
| STANDIN_TO_STANDIN | 75 |
| TRACKER | 72 |
| NAME | 41 |
| NOT_SAME | 41 |
| VFTABLE | 29 |
| UNCITED_NEEDS_DESCRIPTIVE | 16 |
| NAME_REVIEW | 15 |
| CSOUNDEVENT_LANDED | 15 |
| LINK | 12 |
| NOT_LANDED | 12 |
| DUPLICATE_TARGET | 8 |
| CSOUNDEVENT_WINDOW | 6 |
| LANDED_G01 | 5 |
| TEST | 5 |
| OUTSIDE_SELECTION | 5 |
| ANON_HASH | 3 |
| MULTI_TARGET | 3 |
| PACKAGE_RELATIVE_INCLUDE | 2 |
| SUPERSEDED | 1 |
