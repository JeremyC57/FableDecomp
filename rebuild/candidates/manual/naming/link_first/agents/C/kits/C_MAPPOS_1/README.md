# C_MAPPOS_1: the mini map's marker functions share one text and hold no differing copy (19 homes at HEAD); 0x005B3440 comes from the shared header

Account C link-first kit, 5 rows in two families: **mini map** (0x005FABA0 0x005FBAA0 0x005FE840 0x00603000), the four functions of `CTCInventoryMap` that place markers, and 0x005B3440, a small function that one of them expands. One new shared header, stlport/fable_ui_size_copies.h; no landed header changed, no function changes its name.

**On top.**

- 0x00603000 holds 18 copies at HEAD that differ from their homes, 0x005FE840 holds 3, 19 homes in all. In this kit no object of a row holds one.
- Two of the 5 tests stay models, of 0x005FE840 and 0x00603000: see "Open work". The three others link the row's object.
- The new header is scaffolding, marked so: five explicit inline specializations of shared templates under the size setting, with the templates' own text.
- 0x00603000 keeps three fitted spellings, without a change of behaviour: see "0x00603000". Four others of HEAD are gone.
- 0x005B3440 turns from strong to pick-any: HOME_CHANGE.tsv, one line.
- Unwind rows of renamed parents: 0, no function changes its name.

**Rows with real source changes:** 0x005FABA0 (it holds the text of all four functions of the mini map; that of 0x00603000 is changed, the three others keep theirs but for the pragma lines in 0x005FE840), 0x005B3440. 0x005FBAA0, 0x005FE840 and 0x00603000 are thin rows of 0x005FABA0 with their own head comments.

## Mini map

**Why one text.** All four functions stand in tc_inventory_map.cpp; lines in FableWin.pdb:

| Row | Function | Lines |
|---|---|---|
| 0x005FBAA0 | `GetRelativePosOnMiniMap` | 2685 to 2735 |
| 0x00603000 | `CreateMiniMapMarkers` | 2739 to 3253 |
| 0x005FE840 | `ConstructRegionExitMarkers` | 3257 to 3428 |
| 0x005FABA0 | `IsThingAsPosBeingDrawn` | 4436 to 4455 |

The two large functions need the bodies of the small ones, measured on the final text:

| Form | 0x005FE840 (2379 bytes) | 0x00603000 (9571 bytes) |
|---|---|---|
| all four in one file, taken | equal | equal |
| 0x005FBAA0 only declared | 2395 | 9665 |
| 0x005FABA0 only declared | equal | 9474 |

With the body of 0x005FBAA0 in sight VC7.1 knows that the vector it gets by reference does not escape, and keeps each marker's position in registers over the call of AddChild. At HEAD 0x005FE840 and 0x00603000 wrote the bodies of the small functions out for the second and third time.

**What was wrong with the copies.** The file is compiled for speed. The templates that the UI's units share were kept by Fable.exe from a unit compiled for size (0x00428000 to 0x0042E000), so the object's own copies differ from their homes. VC7.1 compiles every instance of a template with the setting at the end of the file, but an explicit specialization with the setting at its definition.

**What to read.**

- stlport/fable_ui_size_copies.h: `_M_find` and `find` of `map<CCharString, long>`, and `ReleaseData`, the destructor and `Reset` of `CCountedPointer<NUISystem::CComponent>`. It must stand before engine/NUISystem_CSprite.h. Without it 0x00603000 differs at +0xC23.
- `Reset`: Fable.exe calls it in five places and expands it in all others. With a size-built body VC7.1 expands it everywhere, 2555 and 9794 bytes. `#pragma inline_depth(0)` round the five statements gives the calls; each covers one statement and is taken back with `inline_depth()`. The Inline-budget line names the sites. /d2inlS1 to S8 and S12 and /d2inlT20 to T70 give neither row.
- The other copies follow from switches of the shared headers. The CUIState map's index 0x0042D5B1 only calls `insert` 0x0042D4D3 now (FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28), so the tree functions below it leave the object.

## 0x00603000

FableWin.pdb has the names and scopes of the function's locals, and FableWin.exe its unoptimized code. The text takes the names from there.

**Gone from HEAD's text:** three guards round loops, the do-while form of the traders' loop, a local for the length of the marker's name, and the user-declared `~CSubDefClassBase` (FABLE_RETAIL_CSUBDEFCLASSBASE_DECLARED_DTOR, listed debt; both PDBs mark that destructor as made by the compiler).

**Still fitted:**

| Spelling | FableWin | Result with FableWin's form |
|---|---|---|
| `const CUIMiniMapMarker& mini_map_marker` in the first loop, used once | no such local | same length, other registers from +0xE on |
| `AddChild` in both arms of the hero's `if` | once, after the `if` | 9555 bytes |
| the found map iterator in a local | a reference `graphic_name` instead | same length, other order from +0x31 on |

The first form was tried again on the final text, in 48 combinations with the other two, with `IS_THING_ALIVE(phero)` and with the information filter as a temporary; none is equal.

## Two small functions that stood strong

The objects of the thin rows would hold pick-any copies of both, and a strong home clashes with such a copy.

- **0x005B3440** `CDefString::operator==(const char*)`: at HEAD on local classes. Now the inline member of engine/CDefString.h. FableWin.pdb has it with line 78 of lib_definition_string.hpp, so it is a header function and pick-any. `g_keepCDefStringEqual` takes its address, so that VC7.1 emits the copy; marked as scaffolding.
- **0x00428B10** `CCountedPointer<NUISystem::CComponent>::DeleteData`, no row of the kit, stays strong. Of the four functions only 0x00603000 uses it, and only its address: where `Reset` is expanded, the address goes into the count block, for example at 0x00603A89. In 0x005FE840 both `Reset`s are calls, 0x005FABA0 and 0x005FBAA0 have no counted pointer. So the text only declares it now (FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY). At HEAD 0x005FE840 and 0x00603000 held a copy of it. It cannot turn to pick-any yet: see "Open work".

## One name, one home

For every copy that differed at HEAD: each name has one home in our records, and the calls in Fable.exe go there. "Expanded" means that Fable.exe has the function's instructions in place, so nothing is called; the object only carries the copy.

| Copy | Home | In Fable.exe | Now |
|---|---|---|---|
| `CCountedPointer<CComponent>::ReleaseData` | 0x004291DE | expanded in the two large rows; called at 0x004276AF in 0x00427216 | equal |
| `_Rb_global<bool>::_M_increment` | 0x004292C0 | no use in the four; called at 0x00429D00 in the iterator's `operator++` | not in the object |
| `_Rb_global<bool>::_M_decrement` | 0x004294E2 | no use in the four; called at 0x0042A592 | equal |
| `~CCountedPointer<CComponent>` | 0x00429C53 | expanded; called at 0x0054522E in 0x00544D20 | equal |
| `CCountedPointer<CComponent>::Reset` | 0x00429C6F | called at 0x005FEBA1, 0x005FEF10, 0x0060328E, 0x006034D7, 0x00603838; expanded elsewhere | equal |
| `operator++` of the CUIState map's iterator | 0x00429CFB | called at 0x00420E86 only | not in the object |
| copy constructor of `CUIState` | 0x00429E29 | called at 0x0042AAA8 in the pair's constructor | equal |
| `pair<const unsigned long, CUIState>(key, value)` | 0x0042AA96 | called at 0x0042D5E2 in the map's index | equal |
| `less<CCharString>::operator()` | 0x0042AAB3 | called at 0x0042B484 and 0x0042B4AD in `_M_find` | equal |
| `_M_find<CCharString>` | 0x0042B467 | called at 0x0060305C, 0x00603080, 0x006030A9, 0x006030D8 | equal |
| `_M_create_node` of the CUIState tree | 0x0042BDF0 | called at 0x0042CB30 in `_M_insert` | not in the object |
| `map<CCharString, long>::find() const` | 0x0042BEF2 | expanded in 0x00603000; called at 0x00426403 | equal |
| `_M_insert` of the CUIState tree | 0x0042CB08 | called at 0x0042CF45 in `insert_unique` | not in the object |
| `insert_unique(value)` | 0x0042CEE3 | called at 0x0042D3F2 | not in the object |
| `insert_unique(place, value)` | 0x0042D2C6 | called at 0x0042D4E4 in `insert` | not in the object |
| `map<unsigned long, CUIState>::insert(place, value)` | 0x0042D4D3 | called at 0x0042D5F3 in the map's index | only called |
| `map<unsigned long, CUIState>::operator[]` | 0x0042D5B1 | called at 0x005FEC5D, 0x005FEFCE, 0x006032BC, 0x0060351C and more | equal |
| `CThing::GetTC<CTCBase>` (in 0x005FE840) | 0x005943A2 | no call anywhere | not in the object |
| `_M_insert_overflow` of the marker vector | 0x006182F0 | called at 0x00603C14 and six more places in 0x00603000 | equal |

- **More than one signature.** `insert_unique` is two functions, for a value and for a value with a place, each with its own home. `find` has a const and a not const form; `player_gui_def` is const, so the const one is meant.
- 0x00429C53 and 0x006182F0 differ in both large rows at HEAD, the 17 others in one.
- **0x005B3440** has two overloads, for `const CDefString&` and for `const CCharString&` (0x004B7980). The body compares with a C string, so this is the one of the three.

## Tests

- **0x005FABA0 and 0x005FBAA0** link the row's object. 0x005FABA0 is asked on both sides of the limits Z 51 and Y 4740 for each flag; 0x005FBAA0 for regions of one, two and three maps, wide and tall.
- **0x005B3440** links the row's object. At HEAD its test ran a copy of the function that was written in the test. 16 strings, each compared with each; the string table is asked once, for the right number.
- **0x005FE840 and 0x00603000** keep HEAD's tests, models that do not link the object.
- **Control.** One instruction at a time was changed in the row's object (a jump turned round, a constant or a field's offset raised by 4) and the test linked with it: 55 changed objects, 51 fail. The 4 that pass do the same as the function:

| row | changed instruction | why the function does the same |
|---|---|---|
| 0x005FABA0 | `test ah, 41h` is 45h, at +0x19 and +0x67 | the additional bit is set only for a value that is no number, and then the two others are set as well |
| 0x005FBAA0 | `add eax, 1D24h` at +0x3F | nothing reads the sum |
| 0x005B3440 | `sbb eax, -1` is 3, at +0x49 | the result is only compared with 0 and stays different from 0 |

## Proof

- **Bytes.** All 5 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** One home, 0x005B3440, goes from strong to pick-any. It stands in HOME_CHANGE.tsv and on the MAY list of home_change.py. No other home changes.
- **Strong copies (foreignsel.py).** 2036 functions of other rows are defined in the five objects, all pick-any but 12: the four rows of the mini map each define their unit, the three other functions of tc_inventory_map.cpp.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 5 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** No landed header changes. No landed row includes the new one.
- **Call targets (step 4c).** 486 references read, 0 to a wrong address or value. calltgt.sh, which reads an older list of names, shows seven callees of 0x005FE840 and 0x00603000 under older names (0x00515CC0 0x00617BB0 0x00617CA0 0x006186F0 0x00618790 0x00618CA0 0x00618E60), as at HEAD; the bytes of all seven are equal. They count again for each thin row, 28 lines in all.
- **Things (ROWDATA).** 5 rows read, 72 things compared, 0 rows differ.
- **Local models.** local_models.py: 5 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 2 addresses that got a name: 1 end as split_unknown, 1 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names with another signature than in the PDBs.

**LEFT.tsv.** No line: the build proved all 5 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- **Model tests:** 0x005FE840 and 0x00603000. For state/MODEL_TESTS.tsv.
- **0x00603000:** the three fitted spellings above.
- **0x00428B10** is an explicit specialization over a local class. As an instance of the header's body it is equal and pick-any, but 17 landed objects then hold a different copy that they use, for example 0x00546320, 0x005AE6AF and 0x006276F0: the class is only declared there, so `delete` does not find the destructor. Those rows come first.
- **0x01253D40** (51.0f) has a second name, `?g_mapEdgeZ@@3MB`, which 0x005BEB57 still uses. 0x005FABA0 uses the constant itself now. The line in reloc_bindings.tsv stays for 0x005BEB57; the one of `?g_mapEdgeY@@3MB` for 0x01257088 goes, because it has no user any more.

**Gate.** The full gate passed on FullDecomp-C 13d1e2b281; stage sha 63fee8d6424158c8de9817a0b5591f0b66177665.

## Landing

- Queue subject: land: the mini map's marker functions stand in one text and hold no differing copy; CDefString's comparison with a C string comes from the shared header
- Body: 5 rows. 0x00603000 held 18 pick-any copies that differ from Fable.exe and 0x005FE840 three; now they hold none. The four functions of tc_inventory_map.cpp are one text with three thin rows, because VC7.1 needs the bodies of the two small ones in the two large ones. The new header stlport/fable_ui_size_copies.h gives five shared UI templates the size-built form that Fable.exe kept. 0x00603000 takes the names of its locals from FableWin.pdb and loses four fitted spellings.
