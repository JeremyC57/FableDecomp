# CSoundEvent vftable slots 1, 2, 3 and 11 as rows: staged and gated, nothing landed (2026-12-14)

Base: HEAD 67c75b661f. Built and graded in a private worktree (`$S/wt_slots`, `FABLE_ROOT` and `LANDVERIFY_WORK` pointed at it); the gates
were then re-run from this folder alone on a second clean worktree (`land_check.sh`, log `logs/land_check.log`). No script from the Codex
package was run; its drafts in `codex_answers/event/` were read as evidence only.

## What lands

| Address | Bytes | Slot of 0x012B3674 | Leaf | Body |
|---|---:|---:|---|---|
| 0x00C20FD0 | 5 | 1 | `?ResetLevel@CSoundEvent@@UAEXPAUCSoundEventManager@@@Z` | `jmp` RestartPlayback 0x00C20DF0 |
| 0x00C20FE0 | 5 | 11 | `?QueryAudible@CSoundEvent@@UAE_NPAUCSoundEventManager@@@Z` | `jmp` IsAudible 0x00C20C10 |
| 0x00C20FF0 | 13 | 2 | `?SetUserGain@CSoundEvent@@UAEXPAUCSoundEventManager@@M@Z` | pushes the float, calls SetUserGain(float) 0x00C20C80 |
| 0x00C21000 | 13 | 3 | `?SetPlaybackParameter@CSoundEvent@@UAEXPAUCSoundEventManager@@M@Z` | pushes the float, calls SetUserPitch(float) 0x00C20C50 |

All four are new **Option S thin rows of the unit owner 0x00C213C0** (`CSoundEvent_UpdateTrackedParameters_00c213c0.cpp`), which gains the
four bodies in retail address order between `CountInto` 0x00C20F60 and `ResetPlaybackState` 0x00C21010. The unit goes from 26 to 30 rows.

## Which object they come from (why the unit, not standalone rows)

Codex compiled the drafts as isolated objects (`ISOLATION.tsv`: isolated = grouped). That shows they *can* stand alone, not where retail
had them. The retail image says they are in the unit's translation unit:
- **Contiguity.** 0x00C20FD0..0x00C2100C lies between two members of the unit: `CountInto` ends at 0x00C20FC4 (its jump table) and
  `ResetPlaybackState` starts at 0x00C21010. Only alignment `CC` bytes separate the six functions.
- **Emission order.** With the bodies inserted in address order the owner object's COMDAT sections come out as `CountInto` (0x64),
  `ResetLevel` (5), `QueryAudible` (5), `SetUserGain` (0xD), `SetPlaybackParameter` (0xD), `ResetPlaybackState` (0x2B): the retail order.
  `s_unit_check --objdir` passes the owner with 29 members, DEF order checked (`logs/s_unit.log`).
- **The class vftable.** The owner object emits `??_7CSoundEvent@@6B@`; all twelve slot symbols are now defined by a row at the retail slot
  address (8 were, the 4 missing ones are these rows): `logs/VFTABLE_012b3674.txt`, 12 of 12 for the owner object and for the constructor
  row 0x00C21BA0. Slots 4 to 8 were unit members already.
- **Calls go backward only**, as everywhere in the unit (0x00C20DF0, 0x00C20C10, 0x00C20C80, 0x00C20C50 are all below 0x00C20FD0), and the
  jump in `ResetLevel` stays a 5-byte `jmp` with `RestartPlayback` defined in the same TU (it sits in the owner's `auto_inline(off)` range).
- 0x00C20FD0 / 0x00C20FE0 and 0x00C20FF0 / 0x00C21000 are byte twins apart from the relocation target. Each row is graded under strict
  leaf, and its `pk_all` `# leaf` line names its own symbol (`land_check.sh` stops otherwise), so no row is graded on its twin.

## One header line (add-only)

`libpk/CSoundEventGroup.h`: `bool IsAudible(CSoundEventManager*);` inside the `FABLE_RETAIL_STATE_OWNER_PASS33` block of `CSoundEvent`.
`QueryAudible` needs the declaration and the unit's macro set did not have it (Codex's drafts used a header patch that never landed).
Only the owner and the unit tests define that macro. `equiv_check.py` over the 2,300 landed rows whose source or test names `libpk/`, a
compiled c-range file or a header that includes this one: exactly the 26 unit rows differ (source and test each), 0 others
(`logs/HEADER_EQUIV.tsv`); the 26 are regraded.

## Tests

The 26 unit tests are one file with a marker line. They defined inline controllers for exactly these four functions; with the owner now
defining them, the controllers are removed, `IsAudible` (a window row outside the unit) gets a controller, and each forwarder is called and
checked: `ResetLevel` reproduces `RestartPlayback`'s effects, `QueryAudible` returns the controller's value both ways and passes the
manager on, the two setters reach `SetUserGain(float)` / `SetUserPitch(float)` in order with the value. The four new tests are the same
file with their own marker. `tools/mk_g1.py` holds the test edits and the new thin files (each replacement asserted); the four owner bodies and the header line were written by hand.

## Names

`NAME_REVIEW.md`. Short form:
- No name set, string, FSE entry or SDK file names these functions. The rows land under the names the shared header, the binding table
  and `descriptive_names.tsv` already carry, so nothing outside the unit is respelt.
- **New evidence:** the `LHA::CEngine` type records of Ego_r.pdb and FableWin.pdb name the manager methods that call each event slot
  (`EventStop`, `EventSetGain`, `EventSetPitch`, `EventRelease`, `EventGetPosition`, `EventGetState`, ...; `evidence/`).
  It confirms `SetUserGain` and `SetUserPitch`, and contradicts `GetGain` (0x00C21380 is the position getter), `IsAudible` (a still-playing
  test) and `RestartPlayback` / `ResetLevel` (the stop path).
- **0x00C20DF0 has one name: `RestartPlayback`.** The `ResetLevel` line in `self_symbols.tsv` is the stale pre-landing line (last line
  wins); `SELF_SYMBOLS_REMOVE.tsv` removes it.
- The renames the evidence supports are in `NAME_FIXES.tsv` (16 lines, **not applied**): they change virtuals of the shared header that
  13 tests and a fixture outside the window define, and eight of them are manager rows outside the window.

## Gates (all from `land_check.sh` on a clean worktree at 67c75b661f; logs in `logs/`)

| Gate | Result |
|---|---|
| Grade + test, the 30 unit rows (FILES.tsv rows + includers), **strict headers + strict leaf** | 30 / 30 RELOCATION_MATCH, test PASS (`vland.log`) |
| Grade + test, the other 29 rows of landing c33_csoundevent with their 12 funclet includers, plus 0x00C11230 and 0x00C20C80, strict leaf | 43 / 43 MATCH or RELOCATION_MATCH, test PASS (`vland_window.log`). 0x00C11230's own funclet 0x012114F4 is left out: a known recheck non-match at HEAD (KNOWN_NONMATCH.tsv, DIFFER(242v18) before and after) |
| pk_all `--leaf` on the 30 unit objects | 870 EQ, 30 NOADDR, **0 NEQ** (`pk/`; the NOADDR copy is the `LHA::CVector` constructor, as at HEAD) |
| s_unit_check `--objdir` | owner 0x00C213C0 with 29 members OK, DEF checked; 323 units, the 3 FAIL / 2 UNCHK lines are HEAD's own |
| vftable 0x012B3674 | 12 / 12 slots at the retail address, owner object and constructor row (`VFTABLE_012b3674.txt`; vtgate2 cannot run, libpk has no RTTI) |
| Real VC7.1 link (`c32x/work/lnk.py`) | unit owner object + 31 window / caller objects: **rc 0**, 0 LNK2005 / LNK1169 (`LINK.txt`) |
| Tracker (`naming_status --dump-rec`, before v after) | **0 status moves**, as `EXPECTED_MOVES.tsv` (header only). The four addresses were agree_descriptive through their table bindings and stay so; they go from `landed n` to `landed y` with one spelling each (`tracker.txt`) |
| Header equivalence | 26 unit rows differ, 0 others of 2,300 (`HEADER_EQUIV.tsv`) |
| Booking | 0 of the four addresses are in `UNMATCHED_ROWS.tsv`, `UNMATCHED_NOW.tsv` or the pass 32 `RESERVED.tsv`: nothing to drop (the held3 `book` step is a no-op here). They were not in the manifest at all, so the row counts rise by 4 |
| Residual binders | no table line is deleted or rewitnessed (`TABLE_CHANGES.tsv` is empty): the four slot bindings (witness 0x00C213C0) stay true, the unit's new references (`IsAudible`, `RestartPlayback`, the two float setters) are bound already |

## Files

| File | What |
|---|---|
| `FILES.tsv` | 36 files: path, sha1, lines, location (`stage/` in this folder), kind (28 edited, 8 new) |
| `stage/` | the staged files at their repo paths |
| `NEW_ROWS.tsv`, `apply_new_rows.py` | the four catalog entries, `functions.tsv` lines, oracle lines (bytes cut from Fable.exe) and `boundary-starts.tsv` lines; the same files landing 9ef4a61a93 touched for 0x00C21010 |
| `TABLE_CHANGES.tsv` | empty (header only) |
| `SELF_SYMBOLS.tsv` | 4 lines to append |
| `SELF_SYMBOLS_REMOVE.tsv` | 1 stale line to delete (0x00C20DF0 `ResetLevel`) |
| `DESCRIPTIVE.tsv` | 4 `replace` lines (the "not a row yet" notes are stale; the new notes cite the PDB evidence) |
| `LABELS.tsv` | 4 labels |
| `EXPECTED_MOVES.tsv` | header only: 0 moves |
| `NAME_REVIEW.md`, `NAME_FIXES.tsv`, `evidence/` | the name search, the `LHA::CEngine` records of both PDBs, the manager slot map |
| `land_check.sh` | applies the hand-back to the tree it sits in and runs every gate; commits nothing |
| `tools/` | `mk_g1.py` (the edits), `vft.py` (vftable check), `pe.py` (image reader) |
| `logs/` | the gate logs of the clean-worktree run |

## To land

`land_naming33.sh` needs three changes for this folder (or run `land_check.sh` in the shared tree and commit its result):
1. `N=rebuild/candidates/manual/pending/2026-12-14_csoundevent_slots` and a batch name.
2. After the file copy: `python3 $N/apply_new_rows.py $N/NEW_ROWS.tsv` (the lander's CATALOG step only edits existing entries).
3. Before appending `SELF_SYMBOLS.tsv`: delete the line of `SELF_SYMBOLS_REMOVE.tsv` (optional; the tracker is the same with or without it).
The regrade passes strict headers as well as strict leaf. `CATALOG.tsv` and `RELABEL.tsv` are not needed (no flags, the names are in NEW_ROWS).
After landing: the dashboard and README counts (+4 rows), and the "Open" line about the four slot functions in
`batches/2026-12-14_landing_c33_csoundevent/README.md` is closed.

## Not done
- No rename (see Names). `CSoundEvent_ResetLevel_00c20df0.cpp` keeps its old file name.
- The tests call the forwarders directly; nothing dispatches through a vptr (the fixture images have none), as in the landed unit tests.

## Corrections after landing (2026-12-14)
- Landed by the coordinator as 2343bd5f45 (labels 4afa856438).
- `land_check.sh` piped `apply_new_rows.py` into `tee` without `pipefail`, so a failure of that step did not stop the script (the
  coordinator hit it on a catalog with LF line endings). The follow-on check scripts use `set -o pipefail`.
- `NAME_REVIEW.md` says the retail manager table 0x012B2748 has 37 entries. Measured: the word after the 37th entry (0x012B27DC) is
  zero and 0x012B27E0 is the next table the image references; every slot's `ret N` agrees with its `LHA::CEngine` record
  (`../2026-12-14_naming_followon/g01/SLOTS.tsv`).
