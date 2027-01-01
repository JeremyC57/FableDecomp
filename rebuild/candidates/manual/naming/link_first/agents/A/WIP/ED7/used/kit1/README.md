# C_USED_1: search and read functions that did something else than Fable.exe

18 rows, all proven by the builder on 54d4398b34: 8 rows with a real fault in a copy that the row uses, and 10 rows that hold another copy of the same function (6 source rows, 4 thin rows). Every own function keeps its bytes and call targets. Every copy of `Transfer` and of the searches in them is equal to its home in bytes and call targets, with the exceptions listed below. No name changes, no shared header changes, no new function, no asm, no volatile, no new compiler flag, no table line.

**The ship dry run stops at one point (rc 1), so main has to decide before the kit can be queued.** Step 6b reads 198 definers of the functions that are pick-any now and 190 identical ones. All 8 lines are about one row outside the kit, 0x00676BE0, with its copies of `Transfer<long>` and `Transfer<float>`.

- I compiled 0x00676BE0 at the head and read its object. The two copies have only the two binary modes. No function in the object refers to them: its own function calls `Transfer<bool>` and nothing else of that name.
- Both homes (0x00410BE0, 0x00410620) stand before 0x00676BE0 in link_order.txt, so the link takes the homes.
- The choice: accept it after your review (DIFFCOPY_OK.txt, which I did not write, or the override, which I did not use), or claim 0x00676BE0 for a cure. A cure has to replace the local model of CPersistContext in that row.

**The fault.** These copies are not the row's own function. The row's own code calls them, so our program would run the wrong code wherever the link takes this copy.

| Row | Copy | At HEAD | Now |
|---|---|---|---|
| 0x0075E4C0 | `CPersistContext::Transfer<C3DVector>`, home 0x004859AD | the jump table has no target for mode 2 (loading a binary save): it jumps to address 0 plus garbage | the home, byte for byte |
| 0x0075E4C0 | `CPersistContext::Transfer<CCharString>`, home 0x004109A0 | the same | the home, byte for byte |
| 0x007F5AE0 | `GetPBestThingInRoughArea<..CThingPhysical>` | takes every thing | type flags 3 |
| 0x007F67C0, 0x007F68B0 | `GetPBestThingInRoughArea<..CThingAICreature>` | takes every thing | type flags 0x1F |
| 0x008DCB60 | `GetAllThings<CThingAICreature>` | takes every thing | type flags 0x1F |
| 0x00914650 | `GetPBestThingInRoughArea<..CThingCreatureBase>` | takes every thing | type flags 0xF |
| 0x00947EB0 | `GetAllThings<CThingObject>` | tests 7 (any game object) | type flags 0x807 |
| 0x00959800 | `GetAllThingsInRoughArea<CThingObject>` and `<CThingDeadCreature>` | takes every thing | type flags 0x807 and 0x87 |

**Correction to my measurement:** I had sorted `Transfer<CCharString>` of 0x0075E4C0 as "same", as RS4 and the newer scan do. It is the third wrong "same" I know of, with 0x0094B490 in 0x00947EB0 and 0x006CA850 / 0x006CB200.

**What to read**

- **The seven search rows set the switches of the home rows**, so every search copy is now byte-equal to its home, not only the flag test. That also cures the copies of `CThingCompare_Nearest::operator()<CThingAICreature>` (0x007F67C0, 0x007F68B0), the box constructor 0x00434740 (0x00914650) and `CThing::IsIncludedInThingScans` (0x008DCB60).
- **0x0075E4C0 uses the shared `Transfer<T>` of engine/CPersistContext.h**, as ordered. Its four local bodies and three local `GetDefaultVal` bodies are gone. The own function stays equal. Declared only, it differs; with `extern template` the compiler stops with C1001.
- **Why ten more rows.** The Transfer copies of 0x0075E4C0 were strong definitions and are pick-any now. Step 6b then compares them with every other copy and stopped on 11 pairs:
  - 0x00B0D360 and 0x00B1A870 held `Transfer<C3DVector>` in speed form. They include engine/CPersistContext_TransferC3DVectorSize.h now, the home's form. The header was in the tree, used by no row.
  - 0x00B17030 held `Transfer<long>` and `<unsigned long>` in another form: one existing switch.
  - 0x004B05C0 had a local body: it uses the shared one.
  - 0x00684610 defined `Transfer<long>` and 0x00761C00 `Transfer<float>` as strong functions. Both have the word `inline` now, nothing else changes there. The thin rows 0x0121EE30 0x0121EE50 0x01229A80 0x01229A90 include the file of 0x00761C00; each still holds its own function (builder and strict run).
- **Why pick-any is right for `Transfer<T>`.** FableWin.pdb has the lines of `Transfer<float>`, `<long>`, `<unsigned long>` and `<CWideString>` in lib_persist_context.hpp, lines 309 to 350, all the same lines: one template body in a header (coordinator/srclines.py, user_profile_manager.obj 553 to 569).
- **None of the six added source rows lacked mode 2.** I read the jump table of each Transfer copy in their objects at the head: six targets each. In 0x0075E4C0 `Transfer<C3DVector>` and `<CCharString>` had five. So these rows keep their tests.

**Copies that stay in another form, and do the same thing**

| Row | Copy | What I compared |
|---|---|---|
| 0x0075E4C0, 0x00B0D360 | two-argument `Transfer<C3DVector>`, home 0x00485B44 | both put a zero vector on the stack and call 0x004859AD with name, value and it; the copy writes the zeros with `mov`, the home with `fldz`/`fstp` |
| 0x007F68B0 | `CThing::PeekTC<CTCPerceiveThing const>`, home 0x006564B3 | same bit (0x34) of the interface set, same `LowerBound` with 0x34, same test of the found entry, same store and result; the home calls `bitset::test`, the copy has it in place |

**Functions without an address in our tables.** 24 such functions are new in one of the objects (type flag constants, readers, trait constructors). None is new to the tree, so I booked nothing (my plan had been to book them): landed objects outside the kit already hold each one in the same form (logs/without_address.txt; read in the link lane's object set of 29 December).

- I looked in Fable.exe for places with the same bytes as the 19 that the first eight rows gain. Five of the functions have exactly one place that can start a function: 0x00401570 (`CDataInputStream::Read`), 0x00406020 (`CPersistTraits<CCharString>::TransferBinaryIn`), 0x004870C0 (`CThing::IsAlive`), 0x004FAE10 (`CThingObject::StatGetTypeFlags`), 0x00787BBB (constructor of `CPersistTraits<C3DVector>`). No row and no table names them. No direct call, no jump and no stored address in Fable.exe leads to them, nor to the other 24 places I checked (the same search finds 362 calls of 0x00410620 and the class table entry of 0x007CD7D0). Whether they become rows is your decision; I named none.

## Tests

All 18 rows pass (logs/kit_tests.log). The tests of the first eight rows are new or extended and run the row's own object.

- The search rows run in a made-up world of two maps with two layers of cells, or with a list of things, whose type flags include every near miss: 7 without 0x800, 0x1E, 0x0F and so on. Thousands of random worlds per row, compared with a plain count in the test.
- 0x0075E4C0 also loads from a binary stream (mode 2), in chunks of 1 to 39 bytes, so that values stand across the end of a chunk.
- The objects of the head fail all eight tests. That of 0x0075E4C0 does not link with the new test as it is, because it calls two readers that the new object holds itself; I gave it those two readers, and then it fails. So do ten kinds of wrong variant, in each row they apply to (logs/variants.txt): any bit of the mask, mask of the base class, first layer only, last row of cells missing, no search number, scan test lost, no binary load, vector without binary load, binary load sets the default, binary load reads twice.

## Checks

| Check | Result |
|---|---|
| strict leaf and headers | 18 rows, all pass (22 / 22 lines: the four thin rows are read twice) |
| tests | 18 rows, 0 not PASS |
| 3d, landed rows that still use a deleted name | rc 0, 0 orphans |
| 5, copies (pkgate) | PASS |
| 6, class tables | 12 objects, 0 bad, 0 refused |
| 6b, strong definitions, with the kit's texts in the tree | 239 self hits, 0 clashes, 3 from HEAD |
| 7b, owner link | 0 gained; double definition lines in the log (LNK2005 and LNK1169) with each file linked once: 0 (HEAD 18), with the thin rows as own objects: 5 (HEAD 18) |
| 4c, call targets | 842 references, 0 bad, 0 bad values, 0 names without home or binding, 0 rows not read, 0 reviewed, 4 funclet rows left out, 1 stand-in: 0x00684610 calls 0x004046B0 as `~_List_base<CStringParserCommentBoundaries>` while that row defines `~list<..>`, as at the head |
| pre-check | KIT_C_USED_1_PRECHECK_PASS, no name moves |

- **The builder ran three times.** Run 1 had the first eight rows; step 6b stopped it on the 11 pairs above. Run 2 had all 18 rows and passed everything, but 0x00684610 had `__declspec(noinline)` beside `inline`, which is not needed. Run 3 without it is this kit.

## Answers to your questions

- **0x008AD710 and 0x008AD950 v 0x008A86C0, 0x00C1B7D0 v 0x00C1A370, 0x00BA9360 v 0x00BA50A0: our link takes the wrong body.**
  - The rows 0x008A86C0, 0x00C1A370 and 0x00BA50A0 hold strong definitions, not pick-any copies. So do 0x00BA48F0, 0x00BA5260 and 0x00BA6240 for `GetDiffuseTexture`.
  - Their objects stand before the home in link_order.txt. I compiled the ten files at the head and linked each group in that order: link.exe reports LNK2005 for the home's object and stops with LNK1169. With /FORCE it says "second definition ignored": the body of 0x008A86C0, 0x00C1A370 and, for `GetDiffuseTexture`, 0x00BA48F0 stays.
  - order_link.py only knows the pairs in link_order_first.tsv. These pairs have no line there, so its 0 says nothing about them.
  - An order line would not help, because the double definition stays. The cure is to declare the function only. I do that in C_USED_3 and add 0x00BA48F0, 0x00BA5260 and 0x00BA6240 if they are free.
- **0x00437210 in 0x00646762 does the same thing.** The function reads two floats that a virtual function writes into a local. The emulator's stand-in for that call wrote nothing, so it compared two unwritten stack places. With a stand-in that writes the two floats, both give the same result in 90 runs each for ordinary floats, for infinities and quiet not-a-numbers, and for signalling ones. It stays in class C.

## Not checked

- The link tests cover only the objects named here, not the whole program.
- 0x00761C00 keeps its local classes; the strict run warns about them, as at the head.
- The six added source rows keep the tests they had. Those tests pass without the row's object, so for these rows the proof is that their `Transfer` copies are equal to the homes in bytes and call targets.
- 0x00684610 also holds seven `std::list` member copies that differ from their homes. They are as at the head, nothing in the object refers to them, and I did not read them.

## Landing

- Queue subject: `land: seven searches test the type of the things they find, and a spline camera loads from a binary save`
- Body: `Copies of the thing searches in seven rows took things of any type, or any game object; they are the functions of Fable.exe now. CTCCameraPointScriptedSpline::OnSerialseLeaf reads vectors and strings from a binary save, which its local Transfer bodies left out. Six more files with other copies of Transfer hold the original form. No own function changes a byte.`
