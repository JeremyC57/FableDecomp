# C_GETDEFUI_1: five rows no longer write a strong copy of the lookup of the UI definition

Account C link-first kit, 6 rows, one shared header with one declaration, no name.

**On top.**

- **One unused outside copy, as at HEAD (needs SHIP_UNUSED_OK=1).** The landed row 0x005FF190, not in this kit, writes a pick-any copy of GetDef<CUIMiscThingsDef> with 116 bytes, where the home 0x0042B312 has 98. Its only reference is its own .debug$F record; no code calls it. In link_order.txt the home stands at line 876 and 0x005FF190 at line 12191, so the link takes the home. Step 6b lists it in five lines, one for each row of the kit that stops being strong, all for this one copy. DIFFCOPY_OK.txt names the copy; the kit has no DIFFCOPY_REF.tsv. Not checked: whether the copy behaves as the home.
- **Two strong definitions of other functions stay in 0x005C770C, as at HEAD:** GetSubDef<CWeaponDef> 0x0042B1A6 (162 bytes) and GetSubDef<CObjectAugmentationsDef> 0x0042AF9E (162 bytes). Each is byte equal to its home now, with the same references; at HEAD both were stand-ins of another length. strongdef_check.py counts them as the same two as at HEAD, 0 new. They have to turn to inline copies together with the other strong definitions of CWeaponDef's lookup in 0x0041E6D3 0x0042B1A6 0x006EA5F0 0x008C0900 0x008C89D0 0x008F3020 0x008F3100, and of CObjectAugmentationsDef's in 0x0041E6D3: open work for C_GETSUBDEF_3.
- **One unused copy that differs, as at HEAD:** the destructor of CCountedPointer<CComponent> in 0x00605570, 53 bytes, home 0x00429C53 with 5. Nothing refers to it.
- **One test is a model, as at HEAD:** 0x00605570. It runs a copy of the function written in the test and shows nothing about the row's source. The five others link the row's object.
- **Two compiler flags,** each with its `// Inline-budget:` line: 0x005FB7E0 has /d2inlT39, 0x00605570 has /d2inlT76 (T107 at HEAD, for another reason that is gone). One row has a noinline mark, from HEAD: 0x00605570, on std::__find. No forceinline mark.
- **Scaffolding helpers,** each with a Fidelity comment. VC7.1 gives an explicit specialisation the optimize state at its place. 0x005C770C writes the two GetSubDef that way, 0x00605570 the lookup GetDef<CUIMiscThingsDef>, 0x005FB7E0 three members of CCountedPointer<CComponent>: ReleaseData 0x004291DE, the destructor 0x00429C53 and Reset 0x00429C6F. The text is that of the shared headers.
- Unwind rows of renamed parents: 0. No function changes its name.

## What was wrong

- **GetDef<CUIMiscThingsDef> 0x0042B312** is a member template of CDefinitionManager, so its copies are pick-any. Five rows defined it as a strong function, each with a stand-in body: 0x0041D8E7 0x005C770C 0x005EE3B3 0x005FB630 0x005FB7E0. In 0x0041D8E7 the bytes were right, in the four others not. 0x00605570 wrote a pick-any copy with 116 bytes that nothing uses.
- The five rows modelled the definition manager and the definition pointer with classes of their own. All six rows use the shared headers now.
- **0x005C770C** called the string at +0x3C of the UI definition "weight units". It is SpaceSeparator (Ego_r.pdb).

## What to read

- **Rows with real source changes:** 0x0041D8E7 0x005C770C 0x005EE3B3 0x005FB630 0x005FB7E0 (own classes replaced by the shared ones). 0x0041D8E7 is written like its landed sibling 0x0041D98A; 0x005EE3B3 is the same statement without a manager of its own. In 0x00605570 only the lookup's copy and the flag change.
- **0x005C770C,** the loop that copies the augmentations: a guarded do-while with the size of the destination read once. Fable.exe keeps that size in the dead argument slot (0x005C77D9). The plain loop needs the body of `_M_fill_insert` 0x00440F00 in the file, and the row then writes a copy of it with 281 bytes that differs from the home; so it is only declared.

## Copies that were wrong at HEAD

Fable.exe calls the home at each place: the rows equal it with all their references, and the table goes by the full name with its argument types, so an overload would be another line. Each name has one home.

| home | function | rows, copy used | rows, copy not used |
|---|---|---|---|
| 0x0042B312 | CDefinitionManager::GetDef<CUIMiscThingsDef> | 0x005C770C 0x005EE3B3 0x005FB630 0x005FB7E0 | 0x00605570 |
| 0x0042B1A6 | CDefClassBase::GetSubDef<CWeaponDef> | 0x005C770C | - |
| 0x0042AF9E | CDefClassBase::GetSubDef<CObjectAugmentationsDef> | 0x005C770C | - |
| 0x00428B10 | CCountedPointer<CComponent>::DeleteData | 0x005FB7E0 | - |
| 0x00429C53 | CCountedPointer<CComponent>: destructor | - | 0x005FB7E0 |

Now each of them has the bytes of its home. The home 0x00428B10 is still strong at HEAD; 0x005FB7E0 and 0x00605570 write a pick-any copy of it as before, with equal bytes.

**Cures tried** for the two GetSubDef in 0x005C770C:

- Inline copies: strongdef_check.py stops, because the rows named on top define the same names strongly.
- Only declared: 542 bytes for 519, because VC7.1 has to see that the lookup does not keep the pointer it is given. As explicit specialisations that are only declared the compiler stops with C1001.

**Not in the kit: 0x005FF190.** With its draft the kit stops at the new-self check: the landed rows 0x0060C900 and 0x0060EEB0 define its function CreateMapMarkers strongly, because their own bytes need the body in the file.

## Inline control

| row | device | why |
|---|---|---|
| 0x005FB7E0 | /d2inlT39 | Fable.exe calls Reset 0x00429C6F at 0x005FB87E and expands the destructor. T39 to T58 give 270 bytes, T38 246, T59 and the default 393; /d2inlS4, S10 and S20 change nothing |
| 0x00605570 | /d2inlT76 | for the copy of vector<CUIRegionInfo>::_M_insert_overflow 0x00618420, which push_back calls: Fable.exe expands its three __uninitialized_copy. T76 to T120 give 303 bytes, the length of the home; T75 and the default give 295, with the last one called. The row's own function has its 1890 bytes up to T120 and 2103 from T121 on |
| 0x00605570 | `__declspec(noinline)` on std::__find<long*, long>, by the header opt-in FABLE_RETAIL_STLP_FIND_NOINLINE_BODY (from HEAD) | Fable.exe calls 0x0050E540 at 0x00605ACE. Without the opt-in __find is only declared and the row has 1891 bytes for 1890, with every tried flag (default, T77, T107) |

Tried and left out, because the bytes are the same without it: a noinline mark on the two GetSubDef in 0x005C770C (left out on each alone and on both, 519 bytes each time). In 0x00605570 the flag stands in place of a forceinline mark on __uninitialized_copy (FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE), which gives the same object.

## Shared header

- **engine/CTCInventoryMap.h:** the new opt-in FABLE_RETAIL_CTCINVENTORYMAP_RELATIVEPOSONMAP declares `GetRelativePosOnMap` 0x005FB630 (Ego_r.pdb, FableWin.pdb and Ego_d.pdb: protected, const). No layout change. One row sets it, 0x005FB630. The asserts below it carry HEAD's line numbers (FABLE_STATIC_ASSERT_AT).
- **Header proof.** The preprocessed text of the 91 landed rows that can reach the header (sources and tests, 90 of them outside the kit) was compared before and after (hdreq.py, the comparison of gate step 4b): 0 differ.

## Tests

- **Four new tests link the row's object,** 0x0041D8E7 0x005C770C 0x005EE3B3 0x005FB630; the one of 0x005FB7E0 is new too. At HEAD all five were models.
  - 0x0041D8E7: the definition from the manager's own definition manager and from the game's, a game manager that changes between the two steps, index 0 and -1, a missing definition, its last reference.
  - 0x005EE3B3: the same cases without a manager of its own.
  - 0x005FB630: the extent of 1, 2, 3, 8 and 9 maps with map 0 left out, each side of the box set by an early and by a late map, no maps, the definition's last reference.
  - 0x005C770C: classes 1 to 4, item with and without augmentations, more slots than values and more values than slots, no slot, the per-item data before the copy, the storage freed exactly once, the last reference of each of the four definitions.
  - 0x005FB7E0: both containers, both kinds of parent, the definition found and not found, its last reference.
- **Control.** In the object one instruction at a time was changed and the test linked with it:

| row | changed objects | fail | what the others change |
|---|---|---|---|
| 0x0041D8E7 | 14 | 14 | - |
| 0x005C770C | 42 | 41 | the size of the stack frame (0x005C770F) |
| 0x005EE3B3 | 7 | 7 | - |
| 0x005FB630 | 45 | 37 | eight places, below |
| 0x005FB7E0 | 13 | 13 | - |

- **The eight places of 0x005FB630** give the same result for every input:
  - `add eax,20h` at 0x005FB693, 0x005FB6CC, 0x005FB761: the value is written over in the next instruction but one.
  - The factor of the division by 72 at 0x005FB698, 0x005FB6D9, 0x005FB766: with 4 more the quotient grows by less than 1/8 for every number of bytes that a 32-bit program can have, and that number is always a multiple of 72, so the whole part stays.
  - `shr eax,1Fh` at 0x005FB6A4 and 0x005FB6E5: a shift by 3 adds an eighth of the number of maps. There it is only asked if that number is above 0 and above 1, which it does not change. The third such place, 0x005FB772, bounds the loop, and the cases with 9 and 10 maps find it.

## Proof

- **Bytes.** All 6 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** No object of the kit holds a class table.
- **Copies that the rows use.** usedcopies.py: 0 used copies differ from their home. One unused copy does, the destructor in 0x00605570 named on top.
- **Copies outside the kit (step 6b).** 0 clashes. 5 lines for one differing copy, the unused one in 0x005FF190 named on top: it is identical to its own copy at HEAD (comdat_cmp) and nothing refers to it. DIFFCOPY_OK.txt names it.
- **Selection change (step 7d).** No home changes its selection.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 6 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the header (--headers).** 90 landed rows outside the kit include the changed header. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Call targets (step 4c).** 160 references read, 0 to a wrong address or value. The check lists one name: 0x005C770C calls 0x005C30D3 as RefreshActiveWeaponData const, the name of all three PDBs, which reloc_bindings.tsv holds; the row 0x005C30D3 itself still has it without const in self_symbols.tsv.
- **Things (ROWDATA).** 6 rows read, 25 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 6 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv is empty.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): one name is listed, `vector<long>::resize(unsigned int, const long&)` 0x004428F0: Ego_r.pdb and FableWin.pdb have the form with the value by value. It is the name of the shared STLport header, and the binding at HEAD holds it already.

**LEFT.tsv.** No line: the build proved all 6 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- The two strong GetSubDef in 0x005C770C (C_GETSUBDEF_3).
- The unused copy of GetDef in 0x005FF190; its row waits for 0x0060C900 and 0x0060EEB0.
- The unused destructor copy and the model test of 0x00605570.

**Gate.** The full gate passed on FullDecomp-C bbd2f385a9; stage sha c85f353deef02e48014ef8f03d14079b1761c2e1.

## Landing

- Queue subject: land: the lookup of the UI definition has one body, and five rows stop defining it strongly
- Body: 6 rows. 0x0041D8E7 0x005C770C 0x005EE3B3 0x005FB630 0x005FB7E0 wrote CDefinitionManager::GetDef<CUIMiscThingsDef> as a strong function with a stand-in body; they and 0x00605570 now write the pick-any copy with the bytes of 0x0042B312. The six rows use the shared headers, and five tests run the rows' own objects.
