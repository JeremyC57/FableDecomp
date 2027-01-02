# C_USED_11: five functions of the Vorbis encoder and the file constructor in one unit each

8 rows change their source, all proven by the builder on b84a951d98. Their own functions were equal to Fable.exe before and still are. What was wrong are other functions in their objects. No header changes and no compiler flag changes.

## The faults

| Unit | At the head | Now |
|---|---|---|
| psy.c of libvorbis: 0x00C92CA0 `seed_curve`, 0x00C92E20 `seed_loop`, 0x00C92F10 `seed_chase`, 0x00C93080 `max_seeds`, 0x00C93E30 `_vp_tonemask` | five units. Three of them define `_vp_tonemask`, and the same three hold `seed_loop` or `max_seeds` with another calling convention than Fable.exe | one unit, 0x00C92CA0; all five functions are equal in it. The other four are thin rows |
| mdct.c of libvorbis: 0x00C9C870 `mdct_forward` | a second full copy of the unit 0x00C9C620, so both transforms were defined twice | thin row of 0x00C9C620, which holds both, equal |
| `CThreadedFile`: constructor 0x0098DFD0, deleting destructor 0x00991450 | the object of 0x00991450 has a constructor of its own that leaves both flags unset. The object of 0x0098DFD0 has a deleting destructor that does not close the file but calls `~CThreadedFile`, which has no address in Fable.exe | one unit, 0x00991450; both functions are equal in it. 0x0098DFD0 is a thin row |

- **The ring of the link order:** 0x00991450 had to stand behind 0x0098DFD0 because of the constructor, and before it because of the destructor. Both copies are equal now, so the ring has no reason left: one line in link_order_rings.tsv and two in link_order_first.tsv. This kit does not change those files.
- **0x00C9C620 is not in this kit.** It needed no edit.

## Names and evidence

- **`seed_chase` is FABLE_STDCALL.** The vendor's text has no convention; Fable.exe shows it. 0x00C92F10 ends with `ret 0Ch` at 0x00C93077, and `max_seeds` pushes three arguments, calls it at 0x00C93094 and has no `add esp` after it. With this one change `max_seeds` gets Fable.exe's convention as well.
- **For other compilers** the macros FABLE_STDCALL and FABLE_FASTCALL of rebuild_abi.h are empty. The other conventions of the file use the same macros now. Two compiler words are left from before: `__declspec(noinline)` at `seed_curve` and `__cdecl` at the declaration of `_alloca`.
- **`CThreadedFile`:** FableWin.pdb and Ego_r.pdb both have the two functions in lib_threaded_file.obj, written in lib_threaded_file.cpp: the constructor in lines 55 to 59, `~CThreadedFile` in lines 63 to 65. Fable.exe expands it in the deleting destructor 0x00991450, and our tables have no address for a `~CThreadedFile` of its own.
- **Why the unit is 0x00991450 and not 0x0098DFD0:** that file already has the class with its `Close`. In the other file the local `CThreadedFileManager` would be new, and the builder refuses that because a shared header has the name.

- **Why not the shared headers:** `CThreadedFile` in fable_threaded_file.h has four filler bytes in place of its base class and no virtual destructor, so the compiler writes neither the class table nor the deleting destructor from it. engine/CThreadedFileManager.h includes that class. A switch for the real base would be a header change, for a later kit.

## Tests

- **0x0098DFD0, 0x00991450:** the tests now also run the row's object, which holds both functions. Called functions are models, the file handle is a real Windows event. Checked are the three members that are set and the three that are not, the order of the calls, that the manager is asked while the handle is still open, that the handle is closed afterwards, and the delete flag. The landed model stays in each test.
- **On the head's objects** the test of 0x00991450 fails, and that of 0x0098DFD0 does not link, because `~CThreadedFile` has no definition (logs/tests_head.txt).
- **Wrong variants:** 9 changes in the unit, one at a time; the test notices all 9 (logs/variants.txt).
- **Rows of libvorbis:** tests unchanged. Those of 0x00C93E30 and 0x00C9C870 run the row's object, so they ran the two units.

## Checks

```
build: 8 rows proven, 0 renames, 7 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 8 row objects, 0 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_11: 8 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=4; gained 0
CALLTARGETS C_USED_11: 30 references, 0 BAD, 0 BAD VALUE, 4 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 8 / 8 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_11 8 rows, 0 not PASS
PKGATE C_USED_11 PASS
KIT_C_USED_11_PRECHECK_PASS
```

- home_change.py --report: no row changes from strong to pick-any or back.
- logs/copies.txt has every function of the objects that changed or is not equal to its home. No copy that has an address in Fable.exe differs any more.
- Stage hash 41324d586c1674318008310c4379e1c387d83a1a (10 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: one unit for the tone mask functions and one for the threaded file`
- Body: `Five functions of the Vorbis encoder stood in five files that each brought copies of their neighbours, some with another calling convention than Fable.exe. They are one unit now, and all five are equal. The same for the two sound transforms and for the constructor and destructor of CThreadedFile, whose files each had a wrong version of the other function. Tests for the two CThreadedFile functions run the real object and fail on the old ones.`
