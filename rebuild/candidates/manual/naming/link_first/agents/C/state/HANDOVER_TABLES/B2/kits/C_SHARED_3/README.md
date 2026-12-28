# C_SHARED_3: iterators of the shop maps and two list functions get their own names, three rows take the shared stance enumeration

Account C kit (second builder machine). 14 changed rows, no changed header, no new row. Built with `respell_batch.py prep / build` at afc43a4078, gated at 3a28da3aa3.

**On top: what needs reading**

- **Eight tree-iterator operators: the operator is proven, the element type is not.** 0x005B1546, 0x005B167F, 0x005B16E8 and 0x005B172E are `operator++`, 0x005B198D, 0x005B199E, 0x005B19AF and 0x005B19C0 are `operator--` of STLport's `_Rb_tree_iterator`. All `++` have one code and all `--` have one code (37 and 32 functions of Fable.exe); nothing in Fable.exe refers to any of the eight, and no PDB names them, because all three were built with another standard library. The type in the name comes from the place in the object and may be exchanged within the four types of the file. Each has its descriptive line that says so; none is to be counted as proven. **0x005B1546 and 0x005B167F are well supported, the other six are weaker** (section 2).
- **0x005B157D keeps its name and body; its comment was wrong.** It said that nothing refers to the function. 0x005B1E23 `_M_erase` calls it at 0x005B1E42, and 0x005B19D1 at 0x005B19D3. Its test only printed the pass text; it has a test on its object now.
- **0x007119C0 and 0x00711E30 are thin rows of 0x0070E710,** the constructor of `CAnimateThing`, like the functions of the same lists in C_SHARED_2A. Their objects therefore hold that constructor too, as a strong copy beside its strong home, like every thin row of a file with a strong function; the link takes the owners' objects, and step 6b finds no clash.
- **8 homes turn from strong to pick-any:** 0x005B1546, 0x005B167F, 0x005B16E8, 0x005B172E, 0x005B198D, 0x005B199E, 0x005B19AF, 0x005B19C0. All are members of templates or made by the compiler; no line in `HOME_CHANGE.tsv` is needed.
- **0x004E82C7 `CVillageDef::Transfer` stands on `engine/CVillageDef.h` now** and loses its local `CVillageDef`, `CDefClassBase`, `CDefString`, `CCharString` and two enumerations, one with the made-up enumerator `VILLAGE_STANCE_DEFAULT`. 0x004E850A and 0x004E854B include `engine/EVillageStanceToHero.h` instead of an empty enumeration of their own.
- **Clean portable C++.** No assembler, no `volatile`. In the ten rewritten sources with a size mode the `#pragma optimize` stands in `#ifdef _MSC_VER`; 0x004E850A and 0x004E854B keep the pragmas of HEAD.
- **Used copies that differ from their home: 0 at HEAD, 0 now, 0 new.**

## 1. What changes, and why

**Problem.** The eight iterators stood under `CRegion::SetMiniMapRegionExitTextOffsetX` stand-ins and `RBTreeIteratorSetToMaxNode`, the two list functions under a list without its allocator.

**Change.** Section "On top". No function changes a byte.

## 2. Evidence

- All 14 rows are equal to Fable.exe.
- Unwind rows of renamed parents: 0.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 14 OK.
- Checks before the gate, with the kit applied at afc43a4078: pre-check PASS; step 4: 14 of 14 rows; step 4c: 63 references, 0 BAD; step 4d: 14 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 14 rows, 0 not PASS. 12 rows have a test that links their own object; 20 deliberate errors in copies of the objects, 19 caught (the other one: section 3). 0x004E850A and 0x004E854B keep their landed tests: only the place of the enumeration changes. The test of 0x004E82C7 has the order, the places and the transfer functions of the 43 members read from the code of Fable.exe.

**The element types of the eight iterators.** The object of `CTCInventoryTrade` has insert functions for maps from `CComponent*` to four types: `pair<long, long>`, `CList*`, `pair<CWideString, long>` and `CComponent*`, and there are four operators of each kind.

1. *Source order.* In FableWin.pdb the functions of `tc_inventory_trade.obj` appear to stand in the order of the source. The uses of each map were taken from the landed rows.
2. *Compiled model.* A small file with these uses in this order, compiled with our compiler, puts the functions so (first column). The game has at the same places (second column):

| Model | Fable.exe |
|---|---|
| `++` of `CList*` | 0x005B1546 |
| `std::__distance` of `CList*` | 0x005B155A, landed under this name |
| deleting destructor of the pair with `pair<CWideString, long>` | 0x005B157D, landed under this name |
| pair copy constructors, the one with `CWideString` among them | up to 0x005B1653, landed under this name |
| `++` of `pair<long, long>` | 0x005B167F |
| constructor of `pair<CComponent* const, pair<long, long> >` from two values | 0x005B1690: copies 4 and 8 bytes |
| `++` of `pair<CWideString, long>` | 0x005B16E8 |
| `++` of the const iterator of `map<long, long>` | 0x005B16FF, landed under this name |
| `++` of `CComponent*` | 0x005B172E |
| `--` of `pair<long, long>`, `CList*`, `pair<CWideString, long>`, `CComponent*` | 0x005B198D, 0x005B199E, 0x005B19AF, 0x005B19C0 |

3. *How far it holds.* Four source orders were tried. `++` of `CList*` before `__distance`, and `++` of `pair<long, long>` directly before its pair constructor, came out in all four: 0x005B1546 and 0x005B167F. The places of the other six come out only with the order of FableWin.pdb.
4. *Limits of the model.* It is not the original source. It also uses the local `map<CComponent*, long>` of `ConstructNormalShopList` and then has one more `++` and one more `--`, which Fable.exe does not have at this place; that an earlier object supplies them is assumed, not shown. It has two pair copy constructors behind the one with `CWideString` that Fable.exe does not have there.

**0x007119C0, 0x00711E30.** The object of 0x0070E710 holds both, 74 and 82 bytes equal to Fable.exe, under the names with the real allocator. Fable.exe calls 0x007119C0 at eight places, 0x0070E877 in the constructor among them, and 0x00711E30 at 0x00711ED5 and 0x00711F28.

## 3. Not checked, and open work

- **0x005B19D1** (`std::_Destroy` of the same pair, 8 bytes) has no row and stands in `rebuild/manifest/function_partition/UNREFERENCED_INCOMPLETE_*.tsv`: nothing refers to it, and it stays out.
- **0x005B1690** and the other small functions between 0x005B1557 and 0x005B1746 that nothing refers to have no row either.
- One deliberate error in 0x00711E30 is not caught: the function writes 0 into the new list's pointer and writes the pointer again before anything reads it; the error changes the 0.
- The eight iterators have no place for a deliberate error in their own code: each only calls `_M_increment` or `_M_decrement` with the node.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: iterators of the shop maps and two list functions get their own names (C_SHARED_3)`
- Body: `Eight tree iterators and two functions of the animation lists stood under names of other classes. CVillageDef::Transfer and two functions beside it take the shared classes. The element types of the iterators are best evidence, not proven. 14 rows change. No function changes a byte.`
