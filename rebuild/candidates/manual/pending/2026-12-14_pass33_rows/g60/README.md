# Pass 33 kit g60: 0x013AC748 g_bVerticalCand respelt as the ImeUi.cpp file static _g_bVerticalCand (rename kit, ahead of row kit g61) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp 15f8fa7878. Gated by `land_check.sh` on a clean worktree (log `logs/land_check.log`).
In-place rename kit: four landed rows change (OWNERS.tsv). No script from the Codex package was run.

## Why
Held Codex row 0x00CB2590 (ComposeCandidateLine) reads 0x013AC748 as the file static `_g_bVerticalCand`. The tree binds `?g_bVerticalCand@@3_NA`
(an external C++ global, witness 0x00CB37A0), giving RECONCILE's "0x013AC748 agree_unverified -> split_unknown". Retail's variable is file-local:
- DXUT ImeUi.cpp declares `static bool g_bVerticalCand = true;`.
- FableWin and Ego_r record it as S_LDATA32 (local data), and no public carries it.
- VC7.1 spells a file-static `_name` (measured: `static bool x` gives COFF `_x`, storage class 3).
- The landed ImeUi file statics already use that form: `_g_hklCurrent`, `_g_bCandList`, `_g_dwCount`, `_g_uCandPageSize`.
So the landed spelling is the one respelled. Neither form is in a PDB name set, so the tracker status stays agree_unverified, as for the other
ImeUi statics.

## What this kit does
- The four landed users 0x00CB37A0 CheckInputLocale, 0x00CB21A0 _strtoul, 0x00CB38E0 ImeUi_RenderUI and 0x00CB48A0 ImeUi_ProcessMessage
  declare `static bool g_bVerticalCand = true;` in place of the `extern` (in 0x00CB38E0 / 0x00CB48A0 it is also taken off both `extern bool` lists).
  Bytes unchanged. Their self-contained tests are unchanged.
- Table: replace `?g_bVerticalCand@@3_NA -> _g_bVerticalCand` at 0x013AC748 (witness 0x00CB37A0).

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 4 / 4 (0x00CB21A0 MATCH, the rest RELOCATION_MATCH), test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 16, NOADDR 2, NEQ 0 gained |
| vtgate2 | no vftable |
| Owner link (7b) | 4 new owner objects v HEAD's: 5 v 5 lines (HEAD's own ImeUi clashes), 0 gained |
| Residual binders (3b) | 0 |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` |

Last line of a passing run: `P33_G60_GATES_PASS`.
