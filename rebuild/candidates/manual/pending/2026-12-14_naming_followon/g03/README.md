# Naming follow-on g03: CPooledResource slots 1, 3, 4 take the names of the same slots of CSoundEvent (2026-12-14)

Staged and gated; nothing landed. Base: HEAD e3329c8e52 (g02 landed). Asked for by the coordinator so the three classes agree.

| Class slot (vftable 0x012B3FDC) | Was | Now |
|---|---|---|
| 1 | `ResetLevel` | `EventStop` |
| 3 | `SetPlaybackParameter` | `SetUserPitch` |
| 4 | `ResetPlaybackState` | `EventRelease` |

Basis: the slot prefix is the one CSoundEvent and CSoundEventGroup share, named in g02 from the `LHA::CEngine` records
(`../g02/NAME_REVIEW.md`). These are declarations only: no row is one of these three functions under these names, no
`descriptive_names.tsv` line and no binding line exists for them, so no table changes.

- `tools/mk_g03.py` makes every edit: 9 files (`libpk/CPooledResource.h` and 8 tests that define the three virtuals as controllers).
- `ROWS.txt`: 14 rows to regrade, the 8 rows of the edited tests and 6 more whose preprocessed text changes through the header
  (`logs/HEADER_EQUIV.tsv`, 2,412 candidate rows). `land_naming33.sh` derives rows from FILES.tsv only: use ROWS.txt.

## Gates (`land_check.sh` on a clean worktree; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 14 / 14 MATCH or RELOCATION_MATCH with test PASS |
| Census on the compiled objects, lane env on | 14 objects read, 0 residual binders: no object references an old `CPooledResource` slot symbol, no binding line has one, no source spells an old token (the `was <name>` notes of g02 aside) |
| pk_all | 2 EQ, 20 NOADDR, 0 NEQ |
| Real VC7.1 link, 10 objects | rc 0, 0 LNK2005 / LNK1169 |
| Tracker | 0 moves (`EXPECTED_MOVES.tsv` is header only), no address gains a spelling |

`land_check.sh` does not write labels (there are none). SELF_SYMBOLS / RELABEL / HDR_AS_HEAD / KNOWN_NONMATCH are empty files.
