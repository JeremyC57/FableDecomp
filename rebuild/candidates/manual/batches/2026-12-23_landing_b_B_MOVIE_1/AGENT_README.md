# B_MOVIE_1: the constructor of NUISystem::CMovie is defined once, and its class tables are right

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_MOVIE_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 59f1af8b3e. Gated at 59f1af8b3e.

**Problem.** Three landed rows define `??0CMovie@NUISystem@@QAE@AAVCIEngine@@J@Z` strongly: the constructor 0x005482D0 and the two adjustor thunks 0x00548530 and 0x00548540, which need the constructor to make the compiler emit them. A link stops on that. The constructor's own object also held class tables of invented bases, and a wrong copy of `~CEnginePrimitiveHandle`.

**Form.** Option S: 0x005482D0 now uses the shared engine/CMovie.h and emits both thunks with retail's bytes; 0x00548530 and 0x00548540 become thin rows of it. Evidence for one object: the constructor, the copy constructor, the destructor, the two thunks and the deleting destructor stand in one run, 0x005482D0 to 0x00548550.

| Row | Change |
|---|---|
| 0x005482D0 | shared header in place of five local classes; same bytes |
| 0x00548530, 0x00548540 | thin rows of 0x005482D0 |
| 0x00548520 | `CMovieRecoveredTail::IsPlaying() const` becomes `virtual bool NUISystem::CMovie::IsPlaying()`, slot 143 (both PDBs) |

**Class tables.** 0x005482D0 emits four tables, all right: 0x0124881C (144 slots), 0x012487F4 (8), 0x012487EC (1) and CEnginePrimitiveHandle's 0x0122F598. The three tables of the invented bases are gone (VT_GONE.tsv).

**Header.** engine/CMovie.h: add-only opt-in `FABLE_RETAIL_CMOVIE_OVERRIDES`, off by default. It declares the class's five other overrides (Update, Draw, GetSize, ChangeState, GetDynamicSize); their rows have these names already. No new slot, no layout change. Names: Ego_r.pdb and FableWin.pdb; GetDynamicSize only in FableWin.pdb.
The asserts below the insertion keep their line numbers (`FABLE_STATIC_ASSERT_AT`).

**Copies.** `logs/ALLCOPIES.txt`. "selection 1 2 DIFF" lines: a pick-any copy of a strong home, same bytes and callees. Step 6b compares 2 landed copies outside the kit: 2 are IDENTICAL to their homes.

**Homes.** 0x00548530 and 0x00548540 stay pick-any (compiler-generated thunks). No home changes from strong to pick-any.

**Names.** 0x00548520: both PDBs. No descriptive lines.

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder. CMovieRecoveredTail stays in fable_video_system.h for 0x00548510's second file.

**EXPECTED_MOVES (1).**
- agree_unverified to agree_pdb: 0x00548520.
Nothing gets worse.

**Booked.** `??_GCMovie@NUISystem@@UAEPAXI@Z`, slot 0 of the class table 0x0124881C, is now emitted by the unit (NOHOME_BOOK.tsv, graded against retail at 0x00548550). The row 0x00548550 keeps its private name here: as a thin row beside its parent in one kit it would bring new copies of the handle's constructor and destructor, whose homes 0x0041BE50, 0x005BB9E4 and 0x0041C4A0 are still strong. It takes the PDB name in B_ITEMTABLES_1, when this kit has landed.

**Tests.** 0x00548520: on the shared class; it now also checks that only the byte at +0x15c counts and that the object does not change. The others are unchanged. None includes its row.

## Landing

- Queue subject: land: B_MOVIE_1, NUISystem::CMovie's constructor 0x005482D0 is defined once and holds the right class tables, 4 rows
- Body: 4 rows, two thin thunks, IsPlaying takes its PDB name, one add-only header opt-in. No order with other kits.
