# Pass 33 rows kit g41: 0x00879900 NCameraModes::CProjectileWeapon::Update landed, with its two owner ports and the 0x0087A660 gap (2026-12-14)

Staged and gated; nothing landed. Base: HEAD b13444109d (g40 landed). Gated by `land_check.sh` (g16's script plus g20's step 9b, which moves
the GAPS.tsv host lines out of `../GAPS_HELD.tsv`) on a clean worktree at that HEAD (log `logs/land_check.log`). No script from the
Codex package was run; its files were read as evidence only.

## Why
Pass 33 RECONCILE held 0x00879900 on two LNK2005 owners found in the real link: `GetHeightParamForPostionWithPhi` 0x00879070 and
`GetLookDirectionFromParams` 0x00878DB0 (both strong out-of-line rows at HEAD, selection 1). The Codex row expands both bodies (row-local
`inline` text) and emits their out-of-line copies pick-any. Its tracker blocker (0x013BAF98) was cleared by g16.

## What this kit does (route R-LNK2005-HEADER, g14 form)
- New add-only header `engine/NCameraModes_CProjectileWeaponParams.h`: the Codex row's text from `#include "engine/GFExp.h"` through
  GetHeightParamForPostionWithPhi, plus the GetLookDirectionFromParams block, moved there verbatim (the file-scope helpers HEIGHT_MIN /
  HEIGHT_MAX / GetRadiusFromHeight / CTanMethod / CCotMethod / GetHeightParamFromHeightOffset / GetObservedPositionOnThing, GFTan,
  GetPhiForPosition). It is a continuation header for the row's configuration (its comment says so). No existing header changes, so no
  landed includer is affected.
- 0x00879900 (new row, `/Gr`): the Codex source with that text replaced by the include (and the debug-assert macro block kept in the row);
  a coordinator line records the edit. Test: Codex's (3072 camera frames, links the row object).
- Owners 0x00879070 / 0x00878DB0 (replace source; tests unchanged, self-contained): the row's prelude (its FABLE_RETAIL_* configuration
  and engine includes), the new header, and an anonymous-namespace helper (`Fidelity: scaffolding, not retail`) naming the leaf in an
  explicit instantiation (both members are private; g20 form). Measured (`c32x/work/comdat.py`): the new owner objects emit
  GetHeightParamForPostionWithPhi selection 2, 1251 B, `aefca32a60ff`, and GetLookDirectionFromParams selection 2, 408 B,
  `92dd77d921f5`: the same bytes as HEAD's strong copies and as the row's copies. The HEAD 0x00879070 object had 1 NEQ pick-any copy;
  the new one has none.
- Tables: 5 reloc_bindings adds (witness 0x00879900; each target's self is that spelling or its landed leaf), the self_symbols line,
  catalog / manifest / oracle via NEW_ROWS.tsv, labels file `ghidra_out/labels_pass33_rows_g41_<day>.tsv`.
- Gap: 0x0087A660 (352 B) goes into manifest-gaps.tsv (`GAPS.tsv`) and its line leaves `../GAPS_HELD.tsv` (step 9b).
- Booking also drops 0x00879070's stale UNMATCHED_NOW line (a landed owner listed as parked).

Known warning (not a gate): the relocation to 0x0087A7C0 names its landed self `CThingSearchTools::GetAllThingsInRoughArea<...>`, where
the catalog label still reads `GetPBestThingInRoughArea<...>` (RELOC_NAME warning; a catalog-label matter for the naming lane).

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 3 / 3 (row + 2 owners) MATCH / RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 30, NOADDR 223, NEQ 0 gained |
| vtgate2 | no vftable in any object |
| Real VC7.1 link, row | 1 row object + 26 landed definers v the definers alone: 0 v 0 lines, 0 new LNK2005 |
| Real VC7.1 link, owners | 2 new owner objects + 1 definer v HEAD's owner objects + the same: 0 v 0, 0 gained |
| Tracker | 1 move == `EXPECTED_MOVES.tsv` (0x00879900 - -> agree_pdb) |
| Table | 5 adds, 0 misses |
| Booking | UNMATCHED_ROWS -1, UNMATCHED_NOW -2, RESERVED marked 1, GAPS_HELD 0x00879900 moved |

Last line of a passing run: `P33_G41_GATES_PASS`.
