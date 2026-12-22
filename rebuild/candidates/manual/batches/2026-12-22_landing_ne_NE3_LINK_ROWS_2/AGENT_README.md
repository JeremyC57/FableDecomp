# NE3_LINK_ROWS_2: the two progress-display pointers are defined by our own rows, and the callers of SetProgressDisplay use its name

7 rows, 9 tracker moves: 1 standin -> -, 5 split_fixable -> agree_pdb, 1 split_unknown -> agree_pdb, 2 split_unknown -> standin (0 descriptive lines, 0 placement lines).

**Problem.** NProgressDisplay::PProgressDisplay existed only in the data object: the initializer that defines it in retail was a 1-byte stand-in. GOldAutoSaveProgressDisplay was the same case, under three names. The three callers of SetProgressDisplay used three spellings, none of them the function's own.

**Names.** From the coordinator's follow-up to NE3_LINK_ROWS_1, checked against the PDB name sets and the retail bytes.
- **NProgressDisplay::PProgressDisplay** (0x013CAA38) and **GOldAutoSaveProgressDisplay** (0x013B89E0): Ego_d.pdb has both spellings; Ego_r.pdb and FableWin.pdb have the `dynamic initializer` and the `dynamic atexit destructor` of both.
- **CWorld::StartAutoSaveProgress** (0x0049E7C0, was AutoSave_StartProgress): Ego_r.pdb and FableWin.pdb; its caller 0x0049F4C0 already used the name.
- **_$E2** for 0x0122A890 and 0x01228C60: the compiler's own name, a file static, and the same class of name as the landed _$E1 rows and 0x0122AEB0. SELF_MULTI_OK.tsv has a line for each (coordinator, 2026-12-22). Measured: the symbol has storage class 3 in the object of each row; its 57 bytes are the retail body; no source outside the two rows and the test of 0x0122A890 uses the old names Release_013caa38 / Release_013b89e0.
- g_bAutoSaveProgressShown (0x013B89C1) is the name 0x0049E8C0 already had; 0x0049E7C0 now uses it too. 0x00499D90 still has a third spelling.


**Edit.** The two pointers take the form of the landed pairs CMovieSubtitles::PFont (0x01224080) and CProgressDisplay::PFont (0x0121A3A0): the initializer's row holds the plain definition, the atexit row only includes it (Option S). The constructor's zero stores fold away because the variable is zero-initialised, which leaves retail's 12 bytes.
0x0049E7C0, 0x0049E8C0 and 0x00413120 use CWorld, CProgressDisplay, CAProgressDisplay, CInitBaseClass and CCountedPointer from the engine headers. No header changes. CGameInitialiser in 0x00413120 stays a local class with its descriptive name; no header has it.
**Moves the prediction missed.** The hand prediction had one move (0x0049E7C0); the simulated tracker has nine, all better. 0x00403D20, 0x009EA060 and 0x009E9FD0 agree with the PDB because their last wrong spelling goes; 0x013CAA38 and 0x013B89E0 keep the PDB name alone; 0x013CAA3C, the second half of the first pointer, is no address of its own any more. 0x0122A890 and 0x01228C60 had two names each and now have one, the compiler's own `_$E2`, with the status every such row has (0x0122AEB0): it closes with the initializer's own name.

TABLE_CHANGES.tsv also deletes two old lines of 0x009E9FD0, ?g_FableProgressDisplayObject_013CAA38@@3PAUCProgressDisplay@@A and ?g_FableProgressDisplayReference_013CAA3C@@3PAUFableReferenceCount@@A. NE3_LINK_ROWS_1 respelt that row by hand, and handown.py does not remove the old table lines of a hand-staged row.
0x0121A420 and 0x01228C60 go beyond the coordinator's list; they were not claimed.

**Class tables.** Read with the vtgate2.py / vtbetter.py of 8d2fcbe635 beforehand (vtb.py: the tree with this kit's class-table bindings): 0 objects define a class table; 0 are OK slot by slot. VT_ACCEPT.tsv has no line: the tables without type records are found by their landed bindings.

**Tests.** All seven tests are replaced; they now run the row's own source.

| test | checks at HEAD | new checks |
|---|---|---|
| 012241b0, 0121a420 | an unrelated struct counts its constructions | the pointer starts empty; the atexit destructor of the real definition runs at exit |
| 0122a890 | last reference destroyed, both words cleared, count block freed; a remaining reference; an empty pointer | the same checks; the last reference is now released by the generated atexit function itself |
| 01228c60 | a copy of the function: last reference destroyed, both words cleared | the same as 0122a890, on GOldAutoSaveProgressDisplay |
| 0049e7c0 | a snapshot of the old source: old display kept, new one installed, one start with the right arguments, no second start | the same with the row's own source; also the reference counts, and that the shown flag is set before StartProgress |
| 0049e8c0 | a copy of the function: three sleeps and redisplays, two stops, old display restored and released, flag cleared | the same with the row's own source; also a run without a kept display |
| 00413120 | a copy of the function: failed and successful Initialise, both fields, reference counts, display released | the same with the row's own source |


| address | verdict | name | evidence |
|---|---|---|---|
| 0x00413120 | caller | `?SetupProgressDisplay@CGameInitialiser@@QAE_NXZ` | calls NProgressDisplay::SetProgressDisplay; the display and the pointer are the shared classes (were local ones) |
| 0x0049E7C0 | proven | `?StartAutoSaveProgress@CWorld@@IAEXXZ` | Ego_r.pdb and FableWin.pdb ?StartAutoSaveProgress@CWorld@@IAEXXZ; SaveGameStateInternal 0x0049F4C0 calls it under this name; the counterpart of StopAutoSaveProgress 0x0049E8C0 |
| 0x0049E8C0 | caller | `?StopAutoSaveProgress@CWorld@@IAEXXZ` | calls NProgressDisplay::SetProgressDisplay and uses GOldAutoSaveProgressDisplay with the shared pointer class (was a local class) |
| 0x0121A420 | caller | `_$E1` | defines GOldAutoSaveProgressDisplay (0x013B89E0, 8 bytes) by the plain definition; was the 1-byte stand-in g_CStatic_01228c60_01228c60 |
| 0x012241B0 | caller | `_$E1` | defines NProgressDisplay::PProgressDisplay (0x013CAA38, 8 bytes) by the plain definition; was the 1-byte stand-in g_CStatic_0122a890_0122a890 |
| 0x01228C60 | proven | `_$E2` | includes the source of 0x0121A420; the atexit destructor of that definition; was Release_013b89e0 on g_pointer_013b89e0 |
| 0x0122A890 | proven | `_$E2` | includes the source of 0x012241B0; the atexit destructor of that definition; was Release_013caa38 |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 7 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: the two progress-display pointers are defined by our own rows, and the callers of SetProgressDisplay use its name, 9 tracker moves (kit NE3_LINK_ROWS_2)`
- Body: `PProgressDisplay and GOldAutoSaveProgressDisplay (Ego_d.pdb, with their initializers in Ego_r.pdb and FableWin.pdb) and CWorld::StartAutoSaveProgress (both PDBs).`
