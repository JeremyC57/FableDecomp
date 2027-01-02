# C_USEDCOPY_1: eight used copies do what the function at their address does

Nine rows. Eight of them hold a copy of a function that has a home of its own, and the copy was not that function. Now it is, or it is gone. The ninth, 0x00DFA020, moves into the file of 0x00DF5C90. No function of a row changes, no name changes.

## Read this first

- **One copy did something else.** The deleting destructor of CEngineManager in the object of 0x00436FB0 freed neither the engine list nor the area vector. Fable.exe calls ~CEngineManager (0x00437040) there.
- **Each address keeps a function of its own.** Nine rows with nine addresses before the kit and nine after it. The eight homes of the copies are not in the kit and stay as they are.
- **0x0053CB9B:** the copy in the object of 0x0053CEF6 goes. 0x0053CB9B keeps its own function, and its object (stdmap_map_0053cb9b.cpp) supplies it to 0x0053CEF6. The row calls it, and so do its two loops 0x0053CCA5 and 0x0053CCD0, as in Fable.exe.
- **No call gets another target.** In each row's own function every call goes to the address it went to before.

## The copies

"Ran" means: the copy and the code of Fable.exe ran side by side in an emulator, with every call followed.

| Row | Copy of | What the copy did | What it does now |
|---|---|---|---|
| 0x00436FB0 | 0x00437020, deleting destructor of CEngineManager | put the class table of the base back and freed the object, without the list and the vector (ran) | calls ~CEngineManager, equal to Fable.exe |
| 0x00DF5C90 | 0x00DFA080, deleting destructor of CQ_TraderConflictEvilScript | called a destructor that no row has | undoes the timer, the vector and the base itself, equal |
| 0x0053CEF6 | 0x0053CB9B, copy constructor of the map | called the copy constructor of the tree, which has no address (did not run) | gone, see above |
| 0x0066CCC0 | 0x0041C9C0, deleting destructor of CSurface | called ~CSurface, which has no address; with the body from another object the result was the same (ran) | calls CSurface::Uninitialise itself, equal |
| 0x004F932C | 0x004E1CFC, deleting destructor of CAttackHistoryCombo | called ~vector of the pairs, no address; otherwise the same (ran) | frees the pairs itself, equal |
| 0x007D2260 | 0x007D14B0, std::__copy of CShoveHaPennyRegionDef | called operator= of the class, no address; otherwise the same (ran) | copies the members itself, equal |
| 0x00A148D0 | 0x00A14B40, deleting destructor of CAsyncLoadingMemoryPool | called ~CAsyncLoadingMemoryPool, no address; otherwise the same (ran) | calls ~CHandleBasedMemoryPool, equal |
| 0x00B67EC0 | 0x00464ACE, vector<unsigned long>::_M_insert_overflow | also called malloc(0) and free(0); otherwise the same (ran) | without the two calls, equal |

logs/copies.txt has every copy with an address in the nine objects, at the head and in the kit. Three more copies that differed are equal now: placement operator new in 0x004F932C, and the two uninitialized loops (0x0053CCA5, 0x0053CCD0) in 0x0053CEF6. Two differ as before and nothing in the object uses them: `erase` and `resize` of vector<unsigned char> (0x00485B18, 0x00486189) in 0x00B67EC0.

The shared headers bring 58 more small functions without an address into six of the objects, for instance the constructors of the STLport allocators and ~CTexture in 0x0066CCC0. All are pick-any, none is strong.

## The cures

Seven of the eight texts were prepared by account C on 2026-12-28 (naming/link_first/agents/C/state/ORDER_2026-12-28). The text of 0x007D2260 is new. Its switch came with C_WHDR_ENG.

- **Shared headers in place of local classes:** 0x0066CCC0 (CSurface, CTexture, C2DBoxI, CRGBColour), 0x0053CEF6 (C2DVector), 0x00436FB0 (CEngineManager), 0x00DF5C90 (CQ_TraderConflictEvilScript), 0x007D2260 (CShoveHaPennyRegionDef), 0x00B67EC0 (STLport and CEngineLandscapeRenderer).
- **Two classes stay local**, with the warning of the header gate that they had at the head (HDR_AS_HEAD.txt). In 0x0066CCC0 it is CRegionMinimap: the shared header holds its texture as eight plain bytes, which its constructor would not clear; a switch for a typed member would cure it. In 0x004F932C it is CAttackHistoryCombo, in the row and in its test: with the shared header and its STLport the row's own function has other bytes.
- **0x00B67EC0 has the members' real names now:** FastForegroundTextureLoadInfo with TexturesUsedThisFrame, TextureIDToMinPatchDistanceSquared and CurrentTextureLODLevels, as in Ego_r.pdb. The names before were made up.
- **0x00A148D0:** the empty destructor of the class is in sight, as in the row of its home.
- **0x004F932C:** the destructor of the vector is written as STLport has it. `optimize("y", off)` is gone: VC7.1 gives the row's function its frame pointer by itself, and the copy must have none.
- **0x0053CEF6:** the copy constructor of the map is declared only, and `optimize("y", off)` is gone here too. The whole shared STLport does not fit this row; it asks for two names that no row has.
- The Leaf line is written in full now in 0x0066CCC0 and 0x007D2260, and added in 0x00B67EC0.

### 0x00DF5C90 and 0x00DFA020 in one file

FableWin.pdb has the constructor and Alloc of CQ_TraderConflictEvilScript in the class: register_scripts.obj, q_traderconflictevil.hpp, line 2 for both. At the head the constructor was strong in 0x00DF5C90, and 0x00DFA020 had a pick-any copy of it; the link refuses such a pair.

Now one file has both. The constructor is inline, Alloc follows and expands it, and both are equal to Fable.exe. 0x00DFA020 is a thin row of 0x00DF5C90. The constructor is pick-any (HOME_CHANGE.tsv, MAY list). Alloc stays strong like the other Alloc rows: written inline it does not come out of the compiler at all, and the constructor with it (compiled once). In Fable.exe the registration at 0x00CD76B3 takes its address; that is another row, and here it would need a helper. So the MAY line for 0x00DFA020 is not needed.

## Header

engine/CQ_TraderConflictEvilScript.h gets the switch FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_ALLOC, off by default. It only declares Alloc. Header proof: 5 landed rows in 5 files, preprocessed with the header of the head and the new one: 0 differ; with a class planted in the header: 5 differ

## Tests

All nine tests are new and run the row's object. The ones before ran a model or a copy of the text. None links without the object (logs/selflink.txt). Five of them also run the cured deleting destructor, with eight values of the flag; the others run their copy through the row's own function.

logs/variants.txt: 418 planted mistakes in the nine own functions and the five deleting destructors, one instruction at a time, 365 rejected. Left are 53:

- 0x00B67EC0, 26: 12 where the priorities are cut, which cannot happen, as the function only gets there when they are too short; 9 in the cut of the flags, where the memmove behind the end has nothing to move and the code never goes there; 5 that give the same value or change an argument that nothing reads.
- 0x0053CEF6, 12, and 0x004F932C, 12: pushes of registers that the test does not read afterwards, the address of the empty tag, and shortcuts that give the same result.
- 0x007D2260, 2: the two arguments of __copy that nothing reads.
- 0x00436FB0, 1: a zero stored one member too far, where the next instruction stores the zero anyway.

## Checks

```
build: 9 rows proven, 0 renames, 8 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
--headers: 7 includers of 1 headers, 2 differ
3d: orphan_check rc 0
orphan check: 0 symbols lose their last address
strong-definition pre-check: 9 row objects, 33 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
new-self check (S2_CST-2): 1 new selves (0 homes define no copy, 0 anonymous-namespace), 7 candidate objects read (0 landed compiled, 0 not compilable), 0 define the self: 0 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
OWNLINK C_USEDCOPY_1: 9 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=2; gained 0
CALLTARGETS C_USEDCOPY_1: 40 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 5 objects, 0 bad
strict leaf + headers: 9 / 9 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USEDCOPY_1 9 rows, 0 not PASS
PKGATE C_USEDCOPY_1 PASS
alignment: 9 rows, 0 differ
KIT_C_USEDCOPY_1_PRECHECK_PASS
```

- home_change.py --report, both directions: 9 rows measured, 8 unchanged, 1 changed, 0 not measured. logs/home_change.txt.
- Expected moves: none, as no name changes. logs/moves_tracker.txt is what the tracker printed: the two lists are equal.
- HDR_AS_HEAD.txt has the two rows with a class of their own, 0x0066CCC0 and 0x004F932C. The other seven went through the strict header check.
- Owner link with one object per unit, as the gate does it: nothing gained, and the two lines that the head has for the pair 0x00DF5C90 and 0x00DFA020 are gone (logs/ownlink_unit.log). A second link with one object per row names Alloc twice, because 0x00DFA020's object is the one of its unit; the gate takes one object per unit (`onetu` in land_check.sh).
- strongdef by hand, once more strict than the gate: as if every row without a line in self_symbols.tsv got one. 0 clashes (logs/prebuild.txt). The kit itself adds no line to that table.
- Built at 82cc0db0e9. C_SLOT_1 and C_STATIC_1 have landed since. At 29c9adcb84, which has both, no file and no table line of the kit's rows differs; the nine rows compiled there have the same functions in every object, and their nine tests pass.
- None of the nine rows is in the lists of C_SLOT_2 to _4, C_STATIC_1 or C_STATIC_2 (0x00CB21A0 to 0x00CB5180).
- Stage hash d5134a37154e85b1bd7efe379ae3423900e6246e (19 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.
- The old copy in 0x0053CEF6 was not run.

## Landing

- Queue subject: `land: eight used copies of landed functions are the function of Fable.exe, and the engine manager frees its lists`
- Body: `The deleting destructor of CEngineManager in the object of its singleton left out the list and the vector. Seven other copies called functions without an address or differed in form. Each is now equal to its address or gone, with a test on the object.`
