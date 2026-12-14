# Naming follow-on g02: seven CSoundEvent members renamed on the LHA::CEngine evidence (2026-12-14)

Staged and gated; nothing landed. Base: HEAD 20b2d80f3b. Independent of g01 (no file in common). The spellings are choices for the
coordinator to review: `NAME_REVIEW.md`.

## Renames (`NAMES.tsv`)
| Address | Was | Now |
|---|---|---|
| 0x00C20FD0 (slot 1) | `ResetLevel` | `EventStop` |
| 0x00C21000 (slot 3) | `SetPlaybackParameter` | `SetUserPitch` (overload) |
| 0x00C21010 (slot 4) | `ResetPlaybackState` | `EventRelease` |
| 0x00C21380 (slot 9) | `GetGain` | `GetPosition` |
| 0x00C20FE0 (slot 11) | `QueryAudible` | `QueryPlaying` |
| 0x00C20DF0 | `RestartPlayback` | `StopPlayback` |
| 0x00C20C10 | `IsAudible` | `IsPlaying` |

## What is touched
- `tools/mk_g02.py` makes every edit: whole-token replacement of the six unique old names in every file under `rebuild/src`,
  `rebuild/tests` and `rebuild/include` (all 55 such files name `CSoundEvent`), and five patterns for the virtual `GetGain(mgr, long*)`
  (the other `GetGain` members are left). `EDITS.tsv` counts the replacements per file. `CPooledResource` is excluded: its header is
  not edited and its `CPooledResource::` definitions in tests keep their names. Seven `// Name` notes were added by hand.
- **55 files** (`FILES.tsv`): 1 header (`libpk/CSoundEventGroup.h`: `CSoundEvent` and `CSoundEventGroup`), 13 sources (the unit owner
  and 5 thin rows, 0x00C20C10, 0x00C21380, the constructor row 0x00C21BA0, 0x00C20CE0, and the three landed binders 0x00C11230,
  0x00C11CB0, 0x00C11F50), 40 tests and `PositionalAudioManagerFixture.inc`.
- **74 rows to regrade** (`ROWS.txt`): the 44 rows of the edited files and 30 more whose preprocessed text changes through the header
  (`logs/HEADER_EQUIV.tsv`, measured with the edited header against HEAD's sources: 69 rows differ; none of the 30 has an old token).
  With `--with-includers` that is 79 gradings. **`land_naming33.sh` derives its rows from FILES.tsv only; use ROWS.txt** (`land_check.sh` does).
- File names are kept (`CSoundEvent_GetGain_00c21380.cpp`, ...).

## Tables
- `TABLE_CHANGES.tsv`: 5 deletes and 5 adds (the five old spellings that have a binding line, same target and witness under the new
  spelling). 0x00C21010 and 0x00C21380 have no binding line.
- `SELF_SYMBOLS.tsv` 7, `RELABEL.tsv` 7, `LABELS.tsv` 7, `DESCRIPTIVE.tsv` 7 `replace` lines (each records the PDB name it stands for).

## Gates (`land_check.sh` on a clean worktree; logs in `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict leaf; strict headers except the 3 rows of `HDR_AS_HEAD.txt` (0x00C11CB0, 0x00C20C10, 0x00C20CE0: HEAD's own text is refused by strict headers too) | 77 / 77 MATCH or RELOCATION_MATCH with test PASS; the 2 funclet rows of `KNOWN_NONMATCH.txt` (0x012114F4, 0x0121154E) read DIFFER as at HEAD (recheck cannot grade them, audits/2026-11-24_includer_baseline) and their edited tests PASS |
| HEAD baseline | the same 79 gradings at HEAD: 77 match, the same 2 DIFFER |
| Objects against HEAD's (`OBJCMP.tsv`) | 993 functions compared by `c32x/work/objcmp.py`: 993 SAME, 0 DIFF, every renamed relocation target is one of the seven renames (and their `CSoundEventGroup` slot twins); 41 objects change symbol names, 0 unexpected names |
| Census on the compiled objects, lane env on (`CENSUS.txt`) | 0 residual binders: no regraded object defines or references an old spelling, no binding line keeps one, no source outside `CPooledResource` spells an old token |
| pk_all `--leaf` | 0 NEQ (`pk/`) |
| s_unit_check `--objdir` | owner 0x00C213C0 with 29 members OK, DEF checked |
| vftable 0x012B3674 | 12 / 12 slots at the retail address under the new names, owner object and constructor row |
| Real VC7.1 link | one unit object + the other regraded rows: rc 0, 0 LNK2005 / LNK1169 |
| Tracker | exactly the moves of `EXPECTED_MOVES.tsv`; no address gains a spelling |

## Overlap to watch
The three binders and the 13 outside tests belong to rows the Codex pass 33 naming groups may also stage (0x00C11230, 0x00C11520,
0x00C12E50, 0x00C29DC0, the 0x00C265xx rows, four funclets). This group edits tokens only; if a naming group lands a new text for one of
those files first, re-run `tools/mk_g02.py` on the tree (it is idempotent) instead of copying the staged file.

## Files
`FILES.tsv` + `stage/`, `ROWS.txt`, `NAMES.tsv`, `EDITS.tsv`, `OBJCMP.tsv`, `TABLE_CHANGES.tsv`, `SELF_SYMBOLS.tsv`, `RELABEL.tsv`,
`LABELS.tsv`, `DESCRIPTIVE.tsv`, `EXPECTED_MOVES.tsv`, `HDR_AS_HEAD.txt`, `KNOWN_NONMATCH.txt`, `NAME_REVIEW.md`, `GOTCHAS_LINE.md`,
`tools/` (`mk_g02.py`, `vft.py`, `pe.py`), `land_check.sh`, `logs/`.
