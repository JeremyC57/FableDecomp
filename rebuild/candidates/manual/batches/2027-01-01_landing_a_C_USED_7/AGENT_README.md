# C_USED_7: seventeen rows no longer bring copies that do less than Fable.exe

17 rows change their source, all proven by the builder on a3e2dd85c0 (it also compiles the landed rows that include one of their files: 0x004CD3E0 with that of 0x004C9030, 0x005508B0 with that of 0x005502E0). Their own functions were equal before and still are. What changes are other functions in their objects: pick-any copies under the name of a real one that did less than the real one. Six of the 17 had no such copy; they change because a function that several objects define can no longer be strong. No header changes.

Only the copies in 0x0076B950 run when the row runs. The others are called by nothing in their objects, but a plain link that meets such an object before the home takes the wrong copy for the whole program.

## The faults

| Row | At the head | Now |
|---|---|---|
| 0x0076B950 `vector<CDefPointer<const CThingBaseDef> >::_M_fill_insert` | its assignment of a pointer lacks Fable.exe's test for the same object, so an object could be deleted at its last reference. The row itself never does that: it always holds one more reference | the test is there; `fill` 0x007691A0 and `__copy_backward` 0x00769210 are byte for byte Fable.exe's |
| 0x00A36E70 `C3DMeshObject` constructor | the deleting destructor 0x004C3250 never gives the counted mesh back | it calls `~C3DMeshObject` 0x004C3200 |
| 0x004C31E0 (default constructor of `C3DMeshObject`) | the deleting destructor 0x004C3250 never gives the counted mesh back | thin row of 0x004BC800, equal |
| 0x004C3250 (deleting destructor of `C3DMeshObject`) | its constructor 0x004C31E0 leaves members unset that Fable.exe sets to zero; a second strong `~C3DMeshObject` | thin row of 0x004BC800, equal |
| 0x004C3200 `~C3DMeshObject` | right, but strong, which clashes with the pick-any ones | thin row of 0x004BC800, equal |
| 0x004BC4F0, 0x004BC750, 0x004BD160 (`GetMeshObject`, `GetRenderMeshObject`, `GetMeshObjectAssumingObjectAt`) | a second strong `~C3DMeshObject`, equal | `inline`, so pick-any, equal |
| 0x00550A70 `CEnginePrimitive2DAnimatingMesh` | `~C3DAnimationBlendState` 0x004C2DF0 and `~C3DAnimationInterpolator` 0x004C2E90 give no animation back, nor do the deleting destructors 0x004C3CD0 and 0x004C3D10 | thin row of 0x005502E0, all equal |
| 0x005502E0 `NUISystem::CMesh::Draw` | a second strong constructor of `CEnginePrimitive2DStaticMesh`, equal | `inline`, so pick-any, equal |
| 0x00550940 (that constructor) | right, but strong; its copy of the deleting destructor 0x004BE4E0 (`C3DOrientationInterpolator`) differed in form | thin row of 0x005502E0, both equal |
| 0x00905330 `CScriptGameResourceObjectScriptedThingBase` | the deleting destructor 0x007E7520 never gives the handle back | thin row of 0x00903810, equal |
| 0x009F9CD0 `CRenderTarget` | the deleting destructor 0x009FBD00 never gives its two surfaces back | thin row of 0x009FAF70, equal |
| 0x004C9030 `CThing` | `~_List_base<CTCBase*>` is empty | another existing switch of stlport/fable_containers.h; the copy is byte-equal to 0x004CC220 |
| 0x0053DD50, 0x0053DCD0 (`CMenuEntry`) | `~_List_base` 0x0042AB1C / 0x0042AB73 is empty | only declared, the copy is gone |
| 0x006F4A00 `CCombatantInfo` | `~CDefendingCombatantInfo` 0x006F48A0 gives nothing back | only declared, the copy is gone |

## Seven thin rows

- Each of the functions is defined in its class (FableWin.pdb: lib_3d_mesh_object.hpp 26 and 27, lib_render_target.hpp 20, engine_primitive.hpp 1256 and 1283) or made by the compiler (0x00905330, 0x004C3250). A landed function that uses the class emits them, so the row includes that file and has no code of its own.
- The three of `C3DMeshObject` stand with 0x004BC800 in tc_graphic_appearance.obj, 0x00905330 with 0x00903810 in script_resource_object_scripted_thing.obj and 0x00550940 with 0x005502E0 in ui_mesh.obj (Ego_r.pdb).
- For 0x00550A70 with 0x005502E0 and 0x009F9CD0 with 0x009FAF70 the place is by address order, no PDB names the file.
- Five functions go from strong to pick-any: 0x004C31E0, 0x004C3200, 0x00550940, 0x00905330 and 0x009F9CD0 (HOME_CHANGE.tsv). 0x00550A70 was pick-any already.
- 0x005502E0 is built with `/O2 /Oy /W3 /Os`, and its two new thin rows need the same flags: CATALOG_EDITS.tsv. With the default flags 0x00550A70 would bring a differing copy of `GetBackBufferWidth` 0x0041CC14.
- 0x005508B0, a landed thin row of the same file, is compiled too. Its own function stays, and the constructor 0x00550940 in its object is pick-any now.

## Two copies that differ in form

Nothing in their objects calls them, and they do the same as Fable.exe.

- **0x004C3250 in 0x00A36E70** calls `~C3DMeshObject` where Fable.exe has its code in place: DIFFCOPY_REF.tsv, DIFFCOPY_OK.txt. Account A allowed it with a line in slot_copy.tsv. It stays open work (LEFT.tsv): the object has no use of the destructor, and the 25 functions that Ego_r.pdb lists for its file, lib_3d_mesh_object.obj, have none either by their names.
- **0x004C31E0 in 0x0076E2F0** writes the table pointer last instead of first. The row is not in this kit and its object does not change; the copy counts now because the home becomes pick-any. Home line 4798 (its own) or 4703 (that of 0x004BC800), copy line 19577; 29 and 29 bytes; 90 runs, blocks 1/1 and 1/1, mistakes found 3 of 3; copy sha1 d76f93019b352f69177365524124b5d3a7ac7c2b. Account A writes the line for it.

Cures tried for 0x00A36E70 0x004C3250: the shared counted pointer with the implicit destructor, and the same with an empty inline destructor; both call a destructor as well and differ in more bytes. Declaring the destructor, as now, is the nearest.
Cures tried for 0x0076E2F0 0x004C31E0: none, the row is not in this kit.

```
emu_valid.py --exe Fable.exe --repo REPO 00a36e70.obj 004c3250 --name "??_GC3DMeshObject@@UAEPAXI@Z" --mut
emu_valid.py --exe Fable.exe --repo REPO 0076e2f0.obj 004c31e0 --name "??0C3DMeshObject@@QAE@XZ" --mut
```

Program, command lines and output: logs/control (emu_valid.py, run.sh, emu.txt).

## Other copies that differ in form, as at the head

- In 0x0076B950: `__uninitialized_copy` 0x005B1479 (used; every planted mistake noticed in the emulator earlier) and `__uninitialized_fill_n` (not used).
- In 0x0053DD50 and 0x0053DCD0: the list helpers `_List_base(alloc)`, `insert` and `push_back` (not used). I read those of 0x0053DD50 line by line against 0x0042AB01, 0x0042AADC and 0x0042B646.
- The builder wrote the shortened `Leaf` lines of 0x004BC750 and 0x0076B950 out in full and added the `Flags` line to 0x00550940 and 0x00550A70.
- logs/copies.txt has every function of the objects that changed or is not equal to its home.

## Link order

- 0x004C31E0 and 0x004C3250 had a differing copy of each other's function, so no order was right for both (link_order_rings.tsv). Now both come from the object of 0x004BC800.
- `~C3DMeshObject` 0x004C3200 had five strong definitions: its home, 0x004C3250 and the three `GetMeshObject` rows. The constructor 0x00550940 had two objects with one, its home and that of 0x005502E0. All are pick-any now.

## Tests

- **0x0076B950 and 0x00A36E70** have a new part that runs the row's own object. Both pass now and fail with the objects that the builder made from the head (logs/tests_on_both_objects.txt). What the tests checked before is still there; the model in the test of 0x0076B950 got the same-object test too.
  - 0x0076B950: `fill` and `__copy_backward` of the object run with no pointer, the same and another one, with 0 to 2 other references. Then the row's own function runs for lists of 0 to 6 pointers, every place, 0 to 5 new ones, a value inside and outside the list, and one place too few, which must hand all on to `_M_insert_overflow`.
  - 0x00A36E70: the constructor makes the object, the test checks each member and that nothing else was written, and then ends the object through slot 0 of the table that the constructor wrote, with the flags 0 to 3. `~C3DMeshObject` and the base destructor are played by the test.
- **Planted mistakes** (logs/variants.txt): 76 changes in the machine code of these functions, 72 noticed. The four others, all in 0x0076B950, have no effect that could be seen: two write 1 instead of 0 into a place that gets its value right after; one changes a null pointer argument that the callee never reads; one leaves out the delete at the end of the local copy, which is never the last reference, because the list holds the value by then.
- **The seven thin rows** keep their landed tests, listed in MODEL_TESTS.tsv: these run a model and not the object. The functions in the objects are byte for byte Fable.exe's.
- **No new test** for 0x0053DCD0, 0x0053DD50 and 0x006F4A00, where the copy is gone, nor for 0x004C9030, where it is byte-equal to its home, nor for 0x005502E0, 0x004BC4F0, 0x004BC750 and 0x004BD160, where no code changes.

## Checks

```
build: 19 rows proven, 0 renames, 14 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 19 row objects, 103 self hits compiled, 0 clashes, 2 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_7: 19 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=11; gained 0
CALLTARGETS C_USED_7: 114 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 20 / 20 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_7 19 rows, 0 not PASS
PKGATE C_USED_7 PASS
KIT_C_USED_7_PRECHECK_PASS
```

- Stage hash 4276d5a8b3a1bdcf86f6e9acb190729a7b9094a3 (19 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: seventeen rows no longer bring destructors and helpers that do less than Fable.exe`
- Body: `The objects of these rows carried copies of other functions that left something out: meshes, animations, handles, surfaces and list nodes were never given back. Nothing ran them, but a plain link could have taken them for the whole program. They are gone now, equal, or call the real destructor. Seven small constructors and destructors come from a landed function that uses their class, as in Fable.exe, and no object defines them strongly any more. Filling a list of definition pointers now leaves a pointer to the same object alone, as Fable.exe does.`
