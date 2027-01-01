# C_STRONG_2B: the cover search sorts with the comparison of Fable.exe, one object per original file

Thirty-two rows, all proven by the builder: the two functions `ProcessCoverThingList`, which choose cover points for a creature, and the `std::sort` that each of them calls. Two rows hold a unit each, thirty are thin rows. Every function keeps its bytes and its call targets. One shared header gets the body of one function, two catalog lines change. No new row, no name move, no asm, no volatile.

## Real faults of the head, cured here

**1. Twenty-one rows brought a wrong comparison.** Each held its own copy of `CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator()`, 51 bytes with a helper beside it, where Fable.exe has 286 (0x00978790 and 0x0097ABF0). The copy does not round two intermediate values to a float. I let the comparison of each of the 21 head objects work inside the real sort of Fable.exe (emulator, x87 unit at 53 bits). All 21 behave alike:

| lists | run differently | end in another order |
|---|---|---|
| random places | 4 of 11 | 0 |
| pairs mirrored about the direction | 5 of 5 | 5 |
| two things at the same place | 4 of 5 | 4 |
| made to reach the depth limit | 0 of 1 | 0 |

Of 600 more random lists of 8 to 64 things, 268 run differently and none ends in another order. So the fault changes the sequence of comparisons in ordinary lists, and the final order only between things of practically equal weight (logs/headrun.txt, and headrate.txt for the 600, made with the object of 0x00978A00 in the first file's sort).

**2. The two callers could never be linked.** 0x00979260 and 0x0097AAE0 only declared `std::sort` for a class of their own unnamed namespace. The name of such a function is peculiar to one object, so no other object can supply it. The sort now stands in the same object as its caller, as in the original files.

**Why 53 bits.** `CMainGameComponent::Update` sets this precision itself on every run (0x004182AF: fnstcw, and 0xFFFFFEFF, or 0x200, fldcw), and `UpdateForcedTickSpeed` does the same at 0x004177AB. The other `fldcw` in the game change only the rounding mode. `_controlfp` has one caller, 0x0040135C at start-up. Direct3D is created with D3DCREATE_FPU_PRESERVE (0x009BF7E0). Not checked: code in the DLLs, and which thread runs the AI code.

## Two files, one class

FableWin.pdb has the class once, in an unnamed namespace of ai_state_group_creature_use_cover_base.hpp: constructor line 81, `GetWeightFromParams` 83-86, `operator()` 88-120. Two .cpp files include it, so Fable.exe has two private sets.

| functions | advance_in_cover.obj | ranged_combat_use_cover.obj |
|---|---|---|
| `ProcessCoverThingList` (.cpp 18-20 and 62-64) | 0x00979260, unit | 0x0097AAE0, unit |
| `operator()` | 0x00978790 | 0x0097ABF0 |
| `sort`, `__introsort_loop`, `__final_insertion_sort` | 0x00979870, 0x00979760, 0x009792F0 | 0x0097B660, 0x0097B4E0, 0x0097B240 |
| `__median`, `__unguarded_partition` | 0x00978920, 0x00978A80 | 0x0097AD10, 0x0097AE60 |
| `__insertion_sort`, `__linear_insert`, `__unguarded_linear_insert`, `__unguarded_insertion_sort_aux` | 0x00978DA0, 0x00978C50, 0x009789B0, 0x00978B00 | 0x0097B180, 0x0097B030, 0x0097ADA0, 0x0097AEE0 |
| `__partial_sort`, `__make_heap`, `sort_heap`, `__adjust_heap`, `__push_heap` | 0x00979650, 0x00978D00, 0x00979370, 0x00978B90, 0x00978A00 | 0x0097B320, 0x0097B0E0, 0x0097B2C0, 0x0097AF70, 0x0097ADF0 |

FableWin was built with another standard library, so its sort functions have other names and another division; the table follows Fable.exe. The constructor and `GetWeightFromParams` have no address of their own there: they are expanded where they are used.

**Not in the units**, rows of their own as before:
- first file: `GetCoverThingList` 0x00978FD0, `IsRunnableLeaf` 0x00978E60, `IsStillRunnable` 0x00978F10, `Update` 0x009790F0, and the template `GetAllThingsInRoughArea` 0x009793D0
- second file: `IsInMeleeWithCombatWheelAttackers` 0x00979910, `InitStateGroup` 0x00979900, `IsRunnableLeaf` 0x00979D80, `IsStillRunnable` 0x00979E90, `AttackTargetThing` 0x00979F70, `MoveFromCoverToFiringPosition` 0x0097A1B0, `Update` 0x0097A630, and four functions of `CCreatureAction_JumpOutFromCover` (0x0097B3F0 0x0097B4C0 0x0097B5F0 0x0097B620)
- in FableWin's two objects, but no row in this stretch has the name: `MoveToFiringPositionInCover`, `HasBeenToValidCover`, the base class's `GetCoverThingList`, and the small filter templates of the first file

## What needs reading

- **engine/CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h**: `operator()` has its body in the class, and the comment gives the source lines. No switch, as agreed: its four readers are all in this kit.
- **No new sort text.** The units switch on the bodies that stlport/fable_containers.h has already, the same switches as the sort family 0x009328D0. Two more existing switches keep `__median` and `__final_insertion_sort` out of line. The one for `__median` was made for a sound row and has its name from there; it gives the same STLport text with `__declspec(noinline)`, where the row 0x00978920 had a plain template. The header's only other form would be `inline` and not `__fastcall`.
- **`operator()` goes from strong to pick-any**, in 23 objects: the 21 rows, whose wrong copies go, and the two homes 0x00978790 and 0x0097ABF0. It is inline in the original header (FableWin 02c16bc0 and 02c1f1d0). HOME_CHANGE.tsv states the two homes; account A's MAY lines are in 5892784132. With that version of home_change.py both lines fit the measured objects, and the report finds no other change among the 32 rows. The sort functions are templates and were pick-any before.
- **Catalog**: 0x009789B0 and 0x0097ADA0 lose /Gr, because as thin rows they compile the unit. Both are equal without it.
- **Warnings of strict that stay**: STANDIN_LEAF for 0x009789B0, 0x00978A00 and 0x0097ADA0, and RELOC_NAME at four of their callers. Their labels in auto-re-candidates.tsv are old descriptive or wrong names (`std_sort_SiftUp_HeuristicBitch`, `_Push_heap<float*,...>`). The symbols are right and do not change here; the labels are not part of this kit.
- **No local classes** in the 32 sources any more, so no SHARED_HEADER_AVAILABLE case. The tests use two small structs of their own for a thing and its position.
- **Comment heads**: each thin row keeps its own. Out of them: remarks on the local stand-ins that are gone, and the build line. 0x00979760 and 0x0097B4E0 said 272 bytes; it is 258 and padding.

## The hash of the unnamed namespace

VC7.1 makes the names of an unnamed namespace external and adds a hash, `?A0x` and eight digits. It comes from the path of the compiled file: the same source in two folders gave two hashes. So it differs in every build place, and nothing here depends on it. In the builder's objects the unit 0x00979260 has 071bd924 and the unit 0x0097AAE0 has ff1ad83e; all 32 objects have different ones. The two units therefore share no copy of the comparison or the sort, as in Fable.exe, and no other object can hold the same name.

How each check finds its function:
- **Grading a row**: the `// Leaf:` line stops before the hash, and verify_and_land.py (lines 75-97) blanks the eight digits on both sides. Each leaf fits one function of the unit's object.
- **First or second file**: the thin row's `#include` decides, and bytes and call targets are compared with Fable.exe at the row's own address.
- **Call targets** (step 6): 98 references, 0 bad.
- **6b**: 23 symbols from NODUPLICATES to pick-any (the `operator()` above); 23 new names, all of an unnamed namespace; 0 clashes, no copy outside.
- **Tests**: they bind only `ProcessCoverThingList`, which has no hash.

## Tests

All 32 are new and link the row's own object. The test calls `ProcessCoverThingList`, supplies `GetPos`, and writes down which thing is asked. The number of comparisons, their sequence and the final order of 22 lists must be those of Fable.exe. The test sets 53 bits itself.

- Emulator, Fable.exe against the builder's objects of both units: 25 lists, no difference, every instruction reached except eight `lea ecx,[ecx]` that only align (logs/emurun.txt). Three of the lists call `__partial_sort` directly: its loop over the rest of the list never runs in this sort, so the tests cannot reach it.
- Wrong variants: 33 of 33 rejected, at least one for each function of the sort. Seven are for `operator()`, in both units; one of them is the comparison of the 21 head rows, word for word (logs/variants.txt).
- The new tests cannot link the 21 head objects themselves, because those hold no `ProcessCoverThingList`. For the objects the fault is shown by logs/headrun.txt.

## Results

- builder, at 4837fdd17b: 32 rows proven, 0 self respellings, 0 table lines, 0 lines left; the header has 32 readers after the change, the 32 rows
- strict leaf and headers: 60 of 60 RELOCATION_MATCH with PASS
- tests: 32 of 32 PASS
- 3d: orphan_check rc 0
- 6: 98 references, 0 bad; 6b: 0 clashes
- 7b: gained 0 by unit. Linked row by row, the two `ProcessCoverThingList` are doubled, because each thin row compiles the whole unit
- package gate PASS, pre-check PASS (run before HOME_CHANGE.tsv was added; that file was checked by itself, see above)

Hand-written files: CATALOG_EDITS.tsv and HOME_CHANGE.tsv, two lines each. The builder ran with a local commit that held only the catalog lines (7ed348d788); it is taken back and was never pushed. logs/edits.patch is left out (646 kB); the stage holds the same texts.

## Not checked

- No full link and no run of the game.
- In the emulator `pow`, the conversion to long, `memmove`, `GetPos`, `GetPItem` and `Normalise` are stand-ins. In the tests `pow` is that of the C runtime, the last three are stand-ins. The expected numbers were made with the emulator's `pow`, and both agree on all 22 lists.
- 0x004963A0 is not in this kit: the shared header lacks nine declarations that it needs.

## Landing

- Queue subject: `land: the cover search sorts with the comparison of Fable.exe, one object per original file`
- Body: `Twenty-one rows of the two cover sorts brought a shortened comparison that rounds differently and orders cover points of equal weight differently. The two callers only declared a sort that no other object could supply. The comparison now stands once in its shared header, and each ProcessCoverThingList holds the sort it calls. All 32 functions keep their bytes and call targets; every row has a test that runs its own object.`
