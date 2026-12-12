# Landing c32x_s1b (2026-12-12): four Codex pass 32 rows of slice S1B (tests ported)

Agent C32X (slice S1B, run s1b); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper
gates (`lane_tools/coordinator/c32/land_c32.sh`), on top of `batches/2026-12-12_landing_c32x_k1` / `_k2` / `_k1n`. Codex's sources; tests
ported by the agent. Agent README: AGENT_README.md.

| address | row | grade (strict + plain) |
|---|---|---|
| 0x00935580 | CAIStateGroup_MinionFaceHero::IsRunnable (Ego_r + FableWin) | RELOCATION_MATCH |
| 0x006CDDF0 | CGroundNavigatorExternalInterface::IsMovementBlockedAt (Ego_r + FableWin) | RELOCATION_MATCH |
| 0x007F7EF0 | std::__find_if<CThing**, unary_negate<CIsTriggerActivated>> (STLport instance, agree_std) | RELOCATION_MATCH |
| 0x009478A0 | CAIStateGroup_StayNearFoodHall::IsRunnable (Ego_r + FableWin) | RELOCATION_MATCH |

## Test port
Each test defines FABLE_TEST_LINK_SUBJECT, declares the row through the shared headers and links the row object; out-of-line callees are
fixtures under their retail names; no linker alias pragma. 0x009478A0's test is new (Codex's needed a fixture.h the return lacks).

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on each row's own `// Flags:`; tests PASS; purity genuine; pk replay (postpk, the
  stage_pk rules) OK on all four; gained-copy holds 0; table sim 8 adds, 0 misses; no T3 line. The 18-byte manifest gap at 0x007F80A0 is
  `find_if<CThing**, unary_negate<CIsTriggerActivated>>` (same instructions as the row object's COMDAT); no start added (no row).
- **Coordinator landing (logs/):** vland --land 4 wins of 4; manifest relabel 4 lines; multi-target 20 -> 20; one table `add` already present
  (MISS dup add, GetGatherPosInBuilding). objcheck9: 1 line, 0x007F7EF0 `leaf:` = its STLport `__find_if` instance, in no PDB name set
  (R-STDLEAF; the row was agree_std at HEAD and stays).
- **Tracker:** exactly the 3 expected moves (0x00935580, 0x006CDDF0, 0x009478A0 `-` -> agree_pdb), 0 new splits.

## Debt
None.

## Held from S1B (not in this record)
0x004A1CB0 (s1c): grades and tests pass, but landing it splits 0x00AEB990 (`agree_unverified -> split_fixable`) and its pick-any weather-mask
ctor needs 0x0049D000 as a pick-any owner: unit REWORK:00aeb990. 0x00A12D20 (s1d): its `__uninitialized_copy<C2DLineF*>` copy reads EQ_AMBIG
because landed 0x00BDB750 wrongly carries that name; lands after 0x00BDB750's self respell.

## Bookkeeping
The rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
