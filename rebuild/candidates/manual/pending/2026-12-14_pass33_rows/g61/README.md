# Pass 33 rows, kit g61: 0x00CB2590 ComposeCandidateLine as an Option S thin row of 0x00CB48A0 (row kit; lands after g60) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp 15f8fa7878 with kit g60 applied (g60 gives 0x013AC748 the file-static spelling this
row binds). Gated by `land_check.sh` on a clean worktree (log `logs/land_check.log`), with the row's catalog flags /Gr /GS. No script from
the Codex package was run.

## Why it was held, and the route taken
RECONCILE: "tracker: 0x013AC748 agree_unverified -> split_unknown" (cleared by g60). The Codex text was not usable as it stood.
- It compiles `engine/ImeUiCandidateUnit.inl`, which re-emits ImeUi_ProcessMessage, ImeUi_RenderUI and CheckInputLocale as strong definitions
  (landed 0x00CB48A0 / 0x00CB38E0 / 0x00CB37A0), so a real link gives LNK2005.
- The leaf is a file static, so it only exists in a unit that also holds its callers.
- Landed 0x00CB48A0's translation unit already defines `static void ComposeCandidateLine` and calls it out of line: its object binds
  `?ComposeCandidateLine@@YIXPAGHPBG@Z` to 0x00CB2590.

So the row source is that unit, included with no code of its own (Option S thin row, the nf251 0x00B2AB10 pattern, `OPTION_S.tsv`).

## Row
| Row | Leaf | Grade (strict) | Flags |
|---|---|---|---|
| 0x00CB2590 | `?ComposeCandidateLine@@YIXPAGHPBG@Z` (FableWin 0x0357E550 / Ego_r 0x00C929C0 local function `ComposeCandidateLine`) | RELOCATION_MATCH PASS | /Gr /GS |

Manifest relabel: was the propagated `ImeUI_FormatCompStringDisplay`.

Test: the leaf is file-local, so the test is 0x00CB48A0's own unit model (a pasted copy of the unit with its fixtures, the form that row
landed with). It adds direct ComposeCandidateLine checks (vertical / horizontal, index % 10, empty candidate), then runs the inherited
message and render fixtures. It does not link the row object (R-HOSTMODEL form, as 0x00CB48A0's test).

Extent gap: the 87-byte function is followed by padding and a 115-byte function at 0x00CB25F0 that no manifest row covers (Codex
extent_records `00cb25f0+115`). It is recorded in `GAPS.tsv`. `manifest-gaps.tsv` already has the line, so land_check adds 0 of 1.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 1 / 1 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 7, NOADDR 1, NEQ 0 |
| vtgate2 | no vftable |
| Real VC7.1 link | thin object in place of parent 0x00CB48A0 + definer 0x00CB38E0: 4 v 4 lines (HEAD's own ImeUi clashes), 0 new |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` |
| Booking | UNMATCHED_ROWS -1, UNMATCHED_NOW -1, RESERVED marked 1; gap 0x00CB25F0 already in manifest-gaps.tsv |

Last line of a passing run: `P33_G61_GATES_PASS`.
