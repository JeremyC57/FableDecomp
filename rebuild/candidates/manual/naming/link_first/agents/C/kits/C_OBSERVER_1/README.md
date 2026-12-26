# C_OBSERVER_1: the observer class of the user interface writes its whole class table

Account C link-first kit, 2 rows, both edited: 0x0052D9E0 (the constructor of `NUISystem::CObserver`) and 0x0052E2F0 (its deleting destructor). No name, shared header, compiler flag or test changes.

**Open work first.** Two landed rows outside the kit hold a copy of the deleting destructor that differs from 0x0052E2F0 and is used by the class table of their object: 0x00532D90 (`~CComponent`) and 0x005954AD (`~CFrontEndManager`). Both copies stand at HEAD, the kit does not change them, and every cure tried costs the row's own match. They stay open work (EXTRA_RULES "2026-12-23 21:41", "Copies that nobody can fix yet"); they are not accepted. Account A agreed to a kit with them on 2026-12-26. Section "Copies outside the kit" has the proof.

## What was wrong

The file of 0x0052D9E0 modelled the class itself, with one virtual function. Its object therefore wrote the table 0x01246020 with one slot, where Fable.exe has eight. VC7.1 marks a class table as pick-any, so a link may take the short one.

## What changes

- 0x0052D9E0 takes the class from engine/NUISystem_CComponent.h with that header's existing switch FABLE_RETAIL_COBSERVER_DESTRUCTOR. The local copies of the class and of the STLport tree are gone.
- That one file emits the constructor, the deleting destructor and the whole table. 0x0052E2F0 becomes a thin row of it; its own local class and the helper function `Construct_0052e2f0` are gone.

## The table

0x01246020, `??_7CObserver@NUISystem@@6B@` (RTTI `.?AVCObserver@NUISystem@@`), 8 slots; the word after them, 0x01339D30, is no function. At HEAD the object of 0x0052D9E0 has 1 slot, that of 0x0052E2F0 all 8. After the kit both rows have all 8, from one file. Order, names and parameters are those of the class record in Ego_r.pdb.

| slot | address | function |
|---|---|---|
| 0 | 0x0052E2F0 | the deleting destructor (the table names `??_E`, whose default is `??_G`) |
| 1 | 0x00BFEA08 | `__purecall`: ProcessEvent is pure |
| 2 | 0x0052D900 | IsObservingEvent |
| 3 | 0x0052DA20 | ObserveEvent |
| 4 | 0x0052D940 | IgnoreEvent |
| 5 | 0x0052D9A0 | IgnoreAllEvents |
| 6 | 0x0052D7B0 | ObserveAllEvents |
| 7 | 0x0041C580 | SetPreventObserving |

Fable.exe stores the table at 0x0052D9E4 (the constructor), 0x0052E2F6 (the deleting destructor), 0x00533138 (`~CComponent`), 0x00535894 (the destructor) and 0x00595571 (`~CFrontEndManager`). Rows outside the kit that hold the table: 0x00532D90 and 0x005954AD, with all 8 slots.

## Selection

- 0x0052D9E0 stays strong. Both PDBs mark the constructor as written, both took it from ui_observer.obj, and Fable.exe calls it at 0x005334B0, 0x00533730 and 0x005953E7 and expands it nowhere.
- 0x0052E2F0 stays pick-any, as every deleting destructor.
- The object of 0x0052E2F0 held a pick-any copy of the constructor at HEAD and holds the strong one now, because it includes the file of the strong home. The linker takes one of the two objects for both rows; step 7b shows 0 gained double definitions.

## Thin row

0x0052E2F0 includes the file of 0x0052D9E0 and has no code of its own.

## Copies outside the kit

| row | copy | how it differs from 0x0052E2F0 (39 bytes) |
|---|---|---|
| 0x00532D90 | 97 bytes | the set's destructor is expanded, down to the erase 0x0052DCA0 and the free of the head node; the home calls it, 0x0052E1E0 |
| 0x005954AD | 37 bytes | calls `~_Rb_tree` 0x0052E050 instead of `~set` 0x0052E1E0 (the two have the same body), and takes the argument of `delete` off with `pop ecx` |

**They do the same.** Both were run against 0x0052E2F0 on objects whose set has 0 to 9 elements or no head node, with the flags 0 to 3 (logs/control/emu_observer.py, output beside it): 60 runs each, every block of both ran, the same calls, memory and result. Of the deliberate mistakes 12 of 13 and 4 of 4 were found; DIFFCOPY_OK.txt explains the one that was not.

**What Fable.exe shows.** coordinator/inretail.py finds neither form of the deleting destructor (logs/control/CObserver_G.inretail.txt); the exe keeps one version of a name. Measured beside it:

- 0x00532D90 expands `~CObserver` in place: the table at 0x00533138, the erase call at 0x00533156, the free of the head node at 0x00533186, no call of 0x0052E1E0 or 0x0052E050.
- Its object also emits the destructor `~CObserver` itself, with the set's destructor expanded, 73 bytes. That form stands in Fable.exe, at 0x00535890, with the same call targets. The address has no row and no reference.
- 0x005954AD stores the table at 0x00595571 and jumps to 0x0052E050 at 0x0059557D, as its copy calls it.
- Ego_r.pdb took the deleting destructor from ui_component.obj, the object of `~CComponent`; FableWin.pdb took it from ui_frontend_manager.obj, the object of `~CFrontEndManager`. So in those builds both objects held a copy.

This makes it likely that retail's objects held copies of these two forms. It does not prove it.

- Cures tried for 0x00532D90 0x0052E2F0: inline_depth 0 to 3 at the end of the file, auto_inline(off), `#pragma optimize("s")` around the header and at the end, a helper that deletes an observer under inline_depth(1), a helper that uses the set, the switch FABLE_RETAIL_SPEECH_SET_DTOR26, the constructor 0x005334A0 before and after the destructor in the same file. Each either leaves the copy as it is or changes the row's own function too, which then no longer equals Fable.exe. A declared specialisation of `set<EEvent>::~set` stops the compiler (C1001).
- Cures tried for 0x005954AD 0x0052E2F0: inline_depth(0) and (1) at the end of the file, auto_inline(off), the file compiled for speed, the switch FABLE_RETAIL_SPEECH_SET_DTOR26, a helper that uses the set, and the specialisation of `~set` declared before the class, with and without FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY. Each either leaves the copy as it is or costs the row its own match.

**Link order.** The home has to come first, and it does. rebuild/oracles/link_order_first.tsv has the pairs 0052e2f0/00532d90 and 0052e2f0/005954ad. After the kit the object that holds the home is that of 0x0052D9E0 (link_order.txt line 9063; the copies are on 9196 and 11072), so column 1 of both pairs reads 0052d9e0. "same" holds, see the runs above. "False" (name used) holds: the kit adds no reference to the name outside the class table. The third pair, 0052e2f0/0052d9e0, falls away: both rows are one object, and the 30-byte copy it was about is gone.

## Proof

- **Bytes.** Both functions were compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length (59 and 39 bytes). Both are equal, and every call and data reference goes to the address it has in Fable.exe. The sections keep their alignment of 16.
- **Tables.** 2 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** The two of the section above, in 0x00532D90 and 0x005954AD: listed as pre-existing, because neither object reads a file of the kit. No strong definition clashes.
- **Selection change (step 7d).** No home changes its selection.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** Both tests are unchanged and pass. They run models of the two functions and do not link the rows' objects, as at HEAD.
- **Rows that include the headers or a changed source (--headers).** No header changes, and no other landed row includes one of the two files.
- **Local models.** local_models.py: 2 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv is empty. TABLE_CHANGES.tsv adds the binding of `??_GCObserver@NUISystem@@UAEPAXI@Z` to 0x0052E2F0, and SELF_SYMBOLS.tsv the own names of both rows; neither had a line there at HEAD.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names have another signature in a PDB.

**LEFT.tsv.** No line: all 2 rows proved.

**Open work.**
- The two copies above.
- 0x00535890, 73 bytes, `~CObserver`, has no row. The object of 0x00532D90 emits it with Fable.exe's bytes and call targets, so it can become a thin row of that file.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 0b21bf7cad; stage sha 416ebca973d63882091135169dac0045bdad71a0.

## Landing

- Queue subject: land: the observer class of the user interface writes its whole class table, 2 rows
- Body: 2 rows. The constructor and the deleting destructor of NUISystem::CObserver come from one file with the shared class, so the object of the constructor writes all eight slots of the table 0x01246020 instead of one. Two copies of the deleting destructor in the rows 0x00532D90 and 0x005954AD stay open work. In link_order_first.tsv the pairs 0052e2f0/00532d90 and 0052e2f0/005954ad get 0052d9e0 as their first column, and 0052e2f0/0052d9e0 goes.
