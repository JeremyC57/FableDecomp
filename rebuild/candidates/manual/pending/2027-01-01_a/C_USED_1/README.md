# C_USED_1: search and read functions that did something else than Fable.exe

19 rows, all proven by the builder on 54d4398b34: 8 rows with a real fault in a copy that the row uses, 10 rows that hold another copy of the same function (6 source rows, 4 thin rows), and 0x00676BE0, which held a two-mode body under the name of the five-mode one. Every own function keeps its bytes and call targets. Every copy of `Transfer` and of the searches in them is equal to its home in bytes and call targets, with the exceptions listed below. One line more in a shared header. No name changes, no new function, no asm, no volatile, no new compiler flag.

**What main decides or has to read first**

- **The calls in 0x00676BE0 go, in the original, most likely through two wrappers whose names we do not know.** I found this after main had approved the cure. The row calls the one-argument `Transfer<T>(T&)` inside them, and the code is the same. Section "0x00676BE0" has the proof. Main decides whether the wrappers get descriptive names; C_USED_4 depends on it.
- **Two harmless copies (DIFFCOPY_OK.txt, main's decision of 2027-01-01):** the unused `Transfer<long>(long&)` and `Transfer<float>(float&)` in 0x00676BE0.
- **Five functions of Fable.exe have no row:** 0x00676A60, 0x00676A80, 0x00676AF0, 0x00676B40, 0x00676B90. They stand right before 0x00676BE0 and belong to its unit; nothing calls them. The object of 0x00676BE0 holds three of them, equal. They are in LEFT.tsv, with the five of the first hand-back; whether they become rows is open.
- **Four lines of link_order_first.tsv** (homes 0x00410620, 0x00410BE0, 0x007E39D0, 0x00450BA0, row 0x00676BE0) name copies that the row no longer holds, or, for 0x00450BA0, holds equal now. The kit does not touch the file.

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

## 0x00676BE0: the two-mode body under the wrong name

`CThingBaseDef::Transfer` held local bodies of the named `Transfer<long>`, `<float>`, `<CDefString>` and `<CThingComponentSet>(name, value, default)` with only the two binary modes. The homes have five.

- **Why Fable.exe has two modes there:** it is another function, the one-argument `CPersistContext::Transfer<T>(T&)`, which is binary only. Its landed rows are 0x00431102 (long), 0x00431061 (float) and 0x0045228F (CDefString). No PDB has this form, so its name stays the landed descriptive one. FableWin.exe calls the named templates in this function.
- **Fable.exe itself shows it:** 0x00676B40, 78 bytes, is this body for the component set, from the same unit. The copy in our object is equal to it in bytes and call targets. So are the reader and the writer of the set's traits (0x00676A60, 0x00676A80).
- **The wrappers:** 0x00676B90 takes two arguments and 0x00676AF0 three. They do not read the name or the default: both pass the fixed empty text to CheckCRC. FableWin.exe calls the named templates in this function with the same argument counts: three for the eight members with a default, two for the component set, GroupDef and the two definition strings.
  - I compiled two such wrappers around the one-argument body, outside the kit: they are equal to 0x00676B90 (78 bytes) and 0x00676AF0 (65 bytes) in bytes and call targets, and the own function is equal through them as well (logs/control/wrappers.txt).
  - No PDB names them. The float one cannot have the PDB's name `Transfer<float>(name, value, default)`: that is 0x00410620, with five modes. I made up no name.
  - The old local three-argument copy was not 0x00676AF0 either: it passed its name to CheckCRC.
- **No local class is left.** The row reads CThingBaseDef.h, CThingComponentSet.h, CPersistContext.h and CPersistTraits.h. None of the named `Transfer<long>`, `<float>`, `<CDefString>` and `<CThingComponentSet>` is in the object any more; the named `Transfer<bool>` stays an outside call, as in Fable.exe.
- **Equal to their homes now:** `Transfer<CDefString>(T&)`, `~CThingComponentSet` (it differed), the constructor of CDefString, the readers of long and float.
- **The header line**, approved by main, off by default, in rebuild/include/engine/CThingComponentSet.h: `FABLE_RETAIL_CTHINGCOMPONENTSET_TRANSFERBINARYOUT` declares `void TransferBinaryOut(class CDataOutputStream& os) const;`, `?TransferBinaryOut@CThingComponentSet@@QBEXAAVCDataOutputStream@@@Z` in Ego_r.pdb and FableWin.pdb. The header proof compared 1,587 rows that reach the header: only 0x00676BE0 reads another text.

**The two copies that differ, and why the constructor matters**

- The homes 0x00431102 and 0x00431061 store 0 into the traits object (the PDB's constructor of CPersistTraits) and give its address to the reader. The copies leave the store out and give the address of their argument word. Everything else is the same work (side by side in logs/control/emu.txt).
- VC7.1 drops that store when it has seen the body of the reader. The own function needs that, because Fable.exe has no such store in it. The homes were compiled without it. Both cannot hold in one object.
- 0x00676AF0, a float form from the same unit of Fable.exe, leaves the store out as well.
- The readers 0x0040FE60 and 0x0040EFB0 load ecx anew in their first instruction, so they never look at the object (shown in logs/control/emu.txt).
- Proof: 630 runs per function in the emulator, modes 0 to 4, 5 and -1, 15 values, six states of the stream; no difference, every block run in both. One planted mistake in each instruction of the copy: 23 of 24 and 25 of 26 found. The one not found is the address that the reader does not use.
- Nothing in the object refers to either copy, and both homes stand before the row in link_order.txt.

Cures tried for 0x00676be0 0x00431102: (1) readers declared only, traits with their constructor: the long copy is equal, but the own function gets stores of 0 that Fable.exe does not have; (2) traits without a constructor: the own function is equal, both copies still lack the store; (3) the body of the long reader written after the specializations, and after the own function: no change, the compiler puts the reader before its callers; (4) __forceinline: the copies are still in the object; (5) the blocks written out in the own function, as 0x0067E290 does: does not compile without a new friend in CPersistContext.h, and CheckCRC is protected in the PDBs, so the original was not written that way. Nothing in the object refers to the copy.

Cures tried for 0x00676be0 0x00431061: (1) readers declared only, traits with their constructor: the long copy is equal, but the own function gets stores of 0 that Fable.exe does not have; (2) traits without a constructor: the own function is equal, both copies still lack the store; (3) the body of the long reader written after the specializations, and after the own function: no change, the compiler puts the reader before its callers; (4) __forceinline: the copies are still in the object; (5) the blocks written out in the own function, as 0x0067E290 does: does not compile without a new friend in CPersistContext.h, and CheckCRC is protected in the PDBs, so the original was not written that way. Nothing in the object refers to the copy.

**Ten more rows have the same wrong name:** 18 unused copies of the named two-argument `Transfer<T>` with two modes, in 0x006773F0 0x006BC290 0x0074C5F0 0x0077CE00 0x007B1F10 0x007B5740 0x007B7D20 0x007D0070 0x007D0A40 0x007E81B0 (logs/two_mode_copies.tsv; 17 have a home and differ from it, one has none). Two searches agree: the source texts, and the 251 named copies in the link lane's object set of 29 December. They are for C_USED_4.

## The other rows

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

**Functions without an address in our tables.** In the first 18 rows, 24 such functions are new in one of the objects (type flag constants, readers, trait constructors). None is new to the tree, so I booked nothing (my plan had been to book them): landed objects outside the kit already hold each one in the same form (logs/without_address.txt; read in the link lane's object set of 29 December).

- I looked in Fable.exe for places with the same bytes as the 19 that the first eight rows gain. Five of the functions have exactly one place that can start a function: 0x00401570 (`CDataInputStream::Read`), 0x00406020 (`CPersistTraits<CCharString>::TransferBinaryIn`), 0x004870C0 (`CThing::IsAlive`), 0x004FAE10 (`CThingObject::StatGetTypeFlags`), 0x00787BBB (constructor of `CPersistTraits<C3DVector>`). No row and no table names them. No direct call, no jump and no stored address in Fable.exe leads to them, nor to the other 24 places I checked (the same search finds 362 calls of 0x00410620 and the class table entry of 0x007CD7D0). They are in LEFT.tsv, as ordered; I named none.
- 0x00676BE0 adds four functions that no landed object holds: the three equal to 0x00676A60, 0x00676A80 and 0x00676B40, and the destructor of the set's traits, whose bytes stand at 0x00676AD0 (a landed row with a made-up name) and six other places.

## Tests

All 19 rows pass (logs/kit_tests.log). The tests of 0x00676BE0 and of the first eight rows are new or extended and run the row's own object.

- The search rows run in a made-up world of two maps with two layers of cells, or with a list of things, whose type flags include every near miss: 7 without 0x800, 0x1E, 0x0F and so on. Thousands of random worlds per row, compared with a plain count in the test.
- 0x0075E4C0 also loads from a binary stream (mode 2), in chunks of 1 to 39 bytes, so that values stand across the end of a chunk.
- 0x00676BE0 runs in modes 0 to 4, with chunks that end inside a value, and checks every call, every byte of the definition and the twenty bits. The test also calls the object's four copies of `Transfer<T>(T&)` one by one. Ten wrong variants fail it: no binary load, no binary save, save in every other mode, no name check, two members swapped, last member missing, another default, bit not written back, component set after the bits, one bit read from another. The head's object does not link with this test, because it has none of the four copies; its own function was right.
- The objects of the head fail the tests of the first eight rows. That of 0x0075E4C0 does not link with the new test as it is, because it calls two readers that the new object holds itself; I gave it those two readers, and then it fails. So do ten kinds of wrong variant, in each row they apply to (logs/variants.txt): any bit of the mask, mask of the base class, first layer only, last row of cells missing, no search number, scan test lost, no binary load, vector without binary load, binary load sets the default, binary load reads twice.

## Checks

| Check | Result |
|---|---|
| strict leaf and headers | 19 rows, all pass (23 / 23 lines: the four thin rows are read twice) |
| tests | 19 rows, 0 not PASS |
| 3d, landed rows that still use a deleted name | rc 0, 0 orphans |
| header proof (builder, --headers) | 1,587 rows reach the header, 1 reads another text: 0x00676BE0 |
| 5, copies (pkgate) | PASS, with the two harmless copies |
| 6, class tables | 12 objects, 0 bad, 0 refused |
| 6b, strong definitions, with the kit's texts in the tree | 246 self hits, 0 clashes, 4 from HEAD; 190 definers of the functions that are pick-any now, 190 identical |
| 7b, owner link | 0 gained; double definition lines in the log (LNK2005 and LNK1169) with each file linked once: 0 (HEAD 16), with the thin rows as own objects: 5 (HEAD 16) |
| 4c, call targets | 931 references, 0 bad, 0 bad values, 0 names without home or binding, 0 rows not read, 0 reviewed, 4 funclet rows left out, 1 stand-in: 0x00684610 calls 0x004046B0 as `~_List_base<CStringParserCommentBoundaries>` while that row defines `~list<..>`, as at the head |
| pre-check | KIT_C_USED_1_PRECHECK_PASS, no name moves |

- **The builder ran seven times.** Run 1 had the first eight rows; step 6b stopped it on the 11 pairs above. Runs 2 and 3 had 18 rows: run 2 had `__declspec(noinline)` beside `inline` in 0x00684610, which is not needed. Run 4 had 19 rows and stopped at the two copies of 0x00676BE0. Run 5 had them under DIFFCOPY_OK.txt and passed everything, but its copy of `Transfer<CThingComponentSet>` was size code. Run 6 has it as in 0x00676B40. Run 7 corrects the row's comment about the wrappers and is this kit.

## Answers to your questions

- **0x008AD710 and 0x008AD950 v 0x008A86C0, 0x00C1B7D0 v 0x00C1A370, 0x00BA9360 v 0x00BA50A0: our link takes the wrong body.**
  - The rows 0x008A86C0, 0x00C1A370 and 0x00BA50A0 hold strong definitions, not pick-any copies. So do 0x00BA48F0, 0x00BA5260 and 0x00BA6240 for `GetDiffuseTexture`.
  - Their objects stand before the home in link_order.txt. I compiled the ten files at the head and linked each group in that order: link.exe reports LNK2005 for the home's object and stops with LNK1169. With /FORCE it says "second definition ignored": the body of 0x008A86C0, 0x00C1A370 and, for `GetDiffuseTexture`, 0x00BA48F0 stays.
  - order_link.py only knows the pairs in link_order_first.tsv. These pairs have no line there, so its 0 says nothing about them.
  - An order line would not help, because the double definition stays. The cure is to declare the function only. I do that in C_USED_3, with 0x00BA48F0, 0x00BA5260 and 0x00BA6240.
- **0x00437210 in 0x00646762 does the same thing.** The function reads two floats that a virtual function writes into a local. The emulator's stand-in for that call wrote nothing, so it compared two unwritten stack places. With a stand-in that writes the two floats, both give the same result in 90 runs each for ordinary floats, for infinities and quiet not-a-numbers, and for signalling ones. It stays in class C.

## Not checked

- The link tests cover only the objects named here, not the whole program.
- 0x00761C00 keeps its local classes; the strict run warns about them, as at the head.
- The six added source rows keep the tests they had. Those tests pass without the row's object, so for these rows the proof is that their `Transfer` copies are equal to the homes in bytes and call targets.
- 0x00684610 also holds seven `std::list` member copies that differ from their homes. They are as at the head, nothing in the object refers to them, and I did not read them.

## Landing

- Queue subject: `land: seven searches test the type of the things they find, and a spline camera loads from a binary save`
- Body: `Copies of the thing searches in seven rows took things of any type, or any game object; they are the functions of Fable.exe now. CTCCameraPointScriptedSpline::OnSerialseLeaf reads vectors and strings from a binary save, which its local Transfer bodies left out. Six more files with other copies of Transfer hold the original form, and CThingBaseDef::Transfer runs the binary-only Transfer body that Fable.exe has there, on the shared class headers. No own function changes a byte.`
