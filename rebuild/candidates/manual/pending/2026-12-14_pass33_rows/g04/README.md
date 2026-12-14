# Pass 33 rows, kit g04: three Codex pass 33 rows with a small coordinator-side edit (2026-12-14)

Staged and gated; nothing landed. Base: HEAD fe0a15508f (g01, g02 landed) **with g03 applied** (land g03 58f524a3d7 first). Gated by `land_check.sh` on a clean
worktree at fe0a15508f with g03 applied (log `logs/land_check.log`). No script from the Codex package was run.

## The edits (diffs against Codex's selected files in `logs/codex_diff/`)
- **0x0068DD00 CInputProcessUseEnvironment::ProcessInput**: Codex's source defined `CGameEvent::AddData` row-locally
  (`inline __declspec(noinline)`), a second definition of landed 0x009F1760's function: a new LNK2005 against it. The definition is
  removed (the call stays a call, so the row's bytes do not change: RELOCATION_MATCH, the relocation still binds `?AddData@CGameEvent@@QAEXJPBX@Z`).
  The test, which linked the row object's copy, gets a plain controller copy of the body.
- **0x007D3F80 CTCTavernGameCoinGolf::OnInitialActivate**: the same for `CGameDefinitionManager::Get` (0x0044C6B0) and
  `CDefinitionManager::GetPDefFromGlobalIndex` (0x009ADA10), both row-local `inline __declspec(noinline)` definitions; the test (which
  includes the row under FABLE_TEST_GOLF_DECLARATIONS) gets the two controllers.
- **0x01223CB0 `dynamic initializer for 'POINT_CALL_FRIEND_DISTANCE''** (no edit): its self `_$E4` is the compiler's per-TU initializer
  name; landed 0x01224C00 also has self `_$E4`, so the tracker moves 0x01224C00 agree_unverified -> standin and the row enters as standin.
  That is the convention for these selves (HEAD: 77 of 89 `_$E1` and 11 of 13 `_$E2` selves are standin), so the move is listed in
  `EXPECTED_MOVES.tsv` rather than held.
The same row-side change was tried on 0x009397E0 (GFROR13), 0x00745840 (GetPerceivedThing) and 0x00A74180 (two CPhysicsMesh members):
each DIFFERs without the local body (575v571, 1063v1068, 442v472), so those stay held for an owner port.

## Rows
| Row | Catalog name | Leaf | Codex source | Bucket / extent | Grade (strict) | Flags |
|---|---|---|---|---|---|---|
| 0x0068DD00 | `CInputProcessUseEnvironment::ProcessInput` | `?ProcessInput@CInputProcessUseEnvironment@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z` | `rows/0068dd00/0068dd00.cpp` | B_NAMES / PAD | RELOCATION_MATCH PASS | /GS |
| 0x007D3F80 | `CTCTavernGameCoinGolf::OnInitialActivate` | `?OnInitialActivate@CTCTavernGameCoinGolf@@UAEXXZ` | `rows/007d3f80/007d3f80.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | /Gr |
| 0x01223CB0 | `_global::`dynamic initializer for 'POINT_CALL_FRIEND_DISTANCE''` | `_$E4` | `rows/01223cb0/01223cb0.cpp` | A_BYTES_TEST / PAD | RELOCATION_MATCH PASS | - |

- 2 manifest names relabelled (`MANIFEST_RELABEL.tsv`: 0x01223CB0 from the placeholder `sub_01223cb0`; 0x0068DD00 to the catalog
  module / name form). No new function start, no extent gap.
- `HEAD_DUPLICATES.tsv`: the LNK2005s left after the edits (`CGameEvent::CGameEvent(long)`, `CGameEvent::AddUBYTE`,
  `CBaseIntelligentPointer::GetPItem`) are already in HEAD's own link through the landed rows named there. Those landed rows are in `DEFINERS.txt`.
- Flags: `/GS` in 0x0068DD00 and `/Gr` in 0x007D3F80 are Codex's row flags (catalog `CompilerFlags`); no pragma or compile-order device.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 3 / 3 RELOCATION_MATCH, test PASS; no swept flag or pragma |
| Byte purity | no `__asm` / `naked` / `_emit` in any staged source or test |
| pk_all `--leaf` | EQ 27, NOADDR 105, **NEQ 0** |
| vtgate2 | no object defines a vftable |
| Real VC7.1 link | 3 row objects + 24 landed definers v the definers alone: 5 v 6 LNK2005 / LNK1169 lines (the same symbols; the row objects take the "already defined in" slot), **0 new LNK2005 symbols** (`logs/LINK_new.txt` empty) |
| Tracker | 4 moves == `EXPECTED_MOVES.tsv` (0x0068DD00, 0x007D3F80 `-` -> agree_pdb; 0x01223CB0 `-` -> standin; 0x01224C00 agree_unverified -> standin, the shared `_$E4` self) |
| Table | 1 add (`?GetTutorialCategory@CTCActionUseBase@@...` -> 0x007EAC00, relocation identity pair of 0x0068DD00), 0 misses; multi-target 20 -> 20 |
| Booking | UNMATCHED_ROWS -3, UNMATCHED_NOW -3, RESERVED marked 3 |

Last line of a passing run: `P33_G04_GATES_PASS`.
