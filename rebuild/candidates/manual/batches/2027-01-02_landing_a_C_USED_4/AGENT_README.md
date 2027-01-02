# C_USED_4: the Transfer functions of nine definition classes use the shared persist headers, and their object copies are the size code of Fable.exe

14 rows, and one change in the shared header engine/CPersistContext.h: a switch, off by default. No compiler flag changes. 13 test files change. 0x006773F0 is not in this kit; it follows as C_USED_4B (see "Left for C_USED_4B").

## Read this first

- **15 copies differ from Fable.exe, and nothing refers to them.** They stand in DIFFCOPY_OK.txt with the decision of account A of 2027-01-02. All have one of the three sha1 535c5abf, 9e07b02a and e4f91e33. 13 are in the nine changed rows, 2 in the object of the thin row 0x00676AD0. That object is the one of 0x00676BE0, where the same two copies were accepted before; it does not change here.
- **Four homes go from strong to pick-any.** Three are templates: 0x00676AD0, 0x00452045, 0x0040FEF0. The fourth, 0x00450BA0, is a destructor that the compiler writes itself, so it has its line in HOME_CHANGE.tsv.
- **The names of the size-code family stay descriptive.** The PDBs have no one-argument `Transfer(T&)`.

## The fault

Nine rows each had their own model of `CPersistContext` and `CPersistTraits`, eight of them one of `CDataOutputStream` too (not 0x007B5740). The member calls went through a two-argument `Transfer(name, value)` of the model instead of the one-argument form of the shared header, and the objects held copies of it. These are gone (logs/object.txt, "gone").

| Row | Function | Now |
|---|---|---|
| 0x006BC290 | CRegion::TransferGameState | calls `Transfer(value)` of the shared header |
| 0x0074C5F0 | CCreatureGeneratorDef::Transfer | the same |
| 0x0077CE00 | CHighlightItemDef::Transfer | the same |
| 0x007B1F10 | CFishingDef::Transfer | the same |
| 0x007B5740 | CActivateQuestDef::Transfer | the same |
| 0x007B7D20 | COverheadDisplayDef::Transfer | the same |
| 0x007D0070 | CShoveHaPennyRegionDef::Transfer | the same |
| 0x007D0A40 | CTavernGameShoveHaPennyDef::Transfer | the same |
| 0x007E81B0 | CReadableDef::Transfer | the same |
| 0x00676BE0 | CThingBaseDef::Transfer | its own size-code bodies go, they come from the header; the object is the same in every function |
| 0x00676AD0 | `CPersistTraits<CThingComponentSet>::~CPersistTraits` | thin row of 0x00676BE0, under its proven name |
| 0x00452045 | `CPersistContext::Transfer<ETutorialCategory>` | inline, like long, float and bool |
| 0x0040FEF0 | `CPersistTraits<ETutorialCategory>::TransferBinaryIn` | instantiation of the shared body, like long at 0x0040FE60; the local stream class goes |
| 0x00450BA0 | `CThingComponentSet::~CThingComponentSet` | shared header in place of two local classes |

- **0x00676AD0** had the made-up name `CThingComponentSet_dtor`. The new one is in one PDB, FableWin.pdb (thing_base_def.obj, the object of 0x00676BE0). Nothing in Fable.exe calls the function, so no caller changes. ~CThingComponentSet has the same bytes and is 0x00450BA0.
- **0x00450BA0:** Ego_r.pdb and FableWin.pdb mark the destructor as compiler-generated (COMPGEN in the type records). A file that does not write it out is therefore the right form, and such a function is pick-any. 0x00676BE0 still writes the empty destructor `inline CThingComponentSet::~CThingComponentSet() {}`, as at the head; its copy is equal. A small function with a local `CThingComponentSet` makes VC7.1 write the destructor in the file of 0x00450BA0, a form that 66 lines of landed files have. That function has no address in Fable.exe, and the object gains a copy of two constructors of 13 bytes that the object of 0x00676BE0 holds as well. It joins the kit because 0x00676AD0's object holds an equal copy, and a strong home beside a pick-any copy does not link.

## The header

`FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_SIZE` gives `Transfer<long>`, `<float>`, `<bool>`, `<CDefString>` and `TransferVector<long>` as size code. Fable.exe has them so at 0x00431102, 0x00431061, 0x0043314A, 0x0045228F and 0x00466A47, while the functions that expand them are speed code. VC7.1 gives a template instance the mode at the end of the file and a specialization the mode at its definition, so each body stands in the block a second time. One sentence there says that a change to one has to be made in the other.

Proof (logs/header_reach.txt): 1,019 landed rows reach the header, through 1,084 files and up to five levels deep. Preprocessed with the header of the head and the new one, 0 differ. With a class planted in the header 928 differ, so the comparison does see the file. The text of the other 91 does not change with the planted class either.

## The 15 copies

The size-code copies of long, float and bool leave out one store: Fable.exe writes 0 to the traits' default value, our copy does not. No function that is called reads that value.

- logs/emu has 735 runs for each copy beside its home: 0 different, blocks 5 of 5 and 5 of 5. The home's value is read 0 times; a planted reader is counted.
- Each copy has one planted mistake that the runs do not find: the address handed to the reader as its `this`, which the first instruction of the reader overwrites.
- No relocation in the objects leads to a copy.
- The measurements were made on 87d343e159, as DIFFCOPY_OK.txt says, not repeated. On 700e40ddd7 the sha1 of all 15 copies was measured again and is the same, and harmless_copy.py accepts them (logs/prebuild.txt).
- Cures tried are in the lines below. In short: with the readers declared only, the copies are equal, but the nine own functions grow by stores that Fable.exe does not have.

Cures tried for 0x0074c5f0 0x00431102: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 218 to 234 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 61 bytes and not the store; (3) the older switches without the size code: the own function does not come out (the one-argument form has no body there); (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x0077ce00 0x00431102: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 445 to 505 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 61 bytes and not the store; (3) the speed-code body of the header without the new switch: the copy is speed code of 65 bytes, not equal; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x007b1f10 0x00431102: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 1016 to 1160 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 61 bytes and not the store; (3) the speed-code body of the header without the new switch: the copy is speed code of 65 bytes, not equal; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x007d0a40 0x00431102: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 1159 to 1319 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 61 bytes and not the store; (3) the speed-code body of the header without the new switch: the copy is speed code of 65 bytes, not equal; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x00676ad0 0x00431102: the object is that of 0x00676BE0, which this kit does not change; the cures for its copy stand in the README of C_USED_1. In short: with the readers declared only, the long copy is equal, but 0x00676BE0 gets stores of 0 that Fable.exe does not have.
Cures tried for 0x0077ce00 0x00431061: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 445 to 505 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 65 bytes and not the store; (3) the speed-code body of the header without the new switch: the copy is speed code of 65 bytes, not equal; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x007b1f10 0x00431061: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 1016 to 1160 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 65 bytes and not the store; (3) the speed-code body of the header without the new switch: the copy is speed code of 65 bytes, not equal; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x007d0070 0x00431061: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 125 to 141 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 65 bytes and not the store; (3) the speed-code body of the header without the new switch: the copy is speed code of 65 bytes, not equal; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x007d0a40 0x00431061: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 1159 to 1319 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 65 bytes and not the store; (3) the speed-code body of the header without the new switch: the copy is speed code of 65 bytes, not equal; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x00676ad0 0x00431061: the object is that of 0x00676BE0, which this kit does not change; the cures for its copy stand in the README of C_USED_1. In short: with the readers declared only, the long copy is equal, but 0x00676BE0 gets stores of 0 that Fable.exe does not have.
Cures tried for 0x006bc290 0x0043314a: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 184 to 201 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 63 bytes and not the store; (3) the speed-code body of the header without the new switch: the copy is speed code of 67 bytes, not equal; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x0077ce00 0x0043314a: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 445 to 505 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 63 bytes and not the store; (3) the speed-code body of the header without the new switch: the copy is speed code of 67 bytes, not equal; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x007b5740 0x0043314a: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 124 to 129 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 63 bytes and not the store; (3) the older switches without the size code: the own function does not come out (the one-argument form has no body there); (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x007b7d20 0x0043314a: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 184 to 201 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 63 bytes and not the store; (3) the speed-code body of the header without the new switch: the copy is speed code of 67 bytes, not equal; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.
Cures tried for 0x007e81b0 0x0043314a: (1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from 69 to 74 bytes by stores of 0 that Fable.exe does not have; (2) the traits without a constructor: the own function is equal, the copy has 63 bytes and not the store; (3) the speed-code body of the header without the new switch: the copy is speed code of 67 bytes, not equal; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.

## Tests

13 tests are new and run the row's own object; the ones they replace ran a model, and the one of 0x00676AD0 only printed its pass line. None links without the object (logs/selflink.txt). The test of 0x00676BE0 is unchanged.

logs/variants.txt: 866 planted mistakes, one instruction at a time, 822 rejected. 0x0077CE00 is done at every second place, 0x007B1F10 and 0x007D0A40 at every fourth, the others at every place. The 44 that the tests do not notice:

- **31, in the nine changed rows:** `lea ecx` of the address handed to the reader as its `this`. The first instruction of each reader overwrites it.
- **2, in 0x00452045:** `push ecx` or `push esi` left out. They only spoil esi for the caller, which the test does not look at. This is a gap of the test; the byte comparison catches both.
- **11, in 0x0040FEF0:** seven are jumps (+d, +f three times, +13, +17, +19) whose outcome is fixed, because eax is 0 and a `test` never sets the carry. The change leads to the same place. Three (+76, +7a, +7f) lie in the block at +73, which only those jumps could reach. One (+6c) reads the local that the source leaves unset when the position is out of range.

## Left for C_USED_4B

0x006773F0 (CActionUseDef::Transfer) needs 0x00452045 as a pick-any home first: strongdef_check.py compares a home whose selection changes in a kit with every copy, and the copy in 0x006773F0 is one of the accepted ones that differ. It comes with its two lines and with the header's switch for ETutorialCategory, which has no user before.

## For the reviewer

- Order lines: the pairs home:row are in logs/pairs.txt, 15 as before, but without the two of 0x006773F0 and with 00431102:00676ad0 and 00431061:00676ad0.
- The line of 0x00676AD0 in link_order.txt is to be cleaned after the landing.
- The pass line of 0x00452045 still says CEngineLightingManager. It is on the clean-up list with that of 0x004944C0.

## Checks

```
build: 14 rows proven, 1 renames, 14 leafeq, 1 self respells, 1 table lines, 1 predicted moves (tracker check: matches (1 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 14 row objects, 44 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_4: 14 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=2; gained 0
CALLTARGETS C_USED_4: 346 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 14 / 14 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_4 14 rows, 0 not PASS
PKGATE C_USED_4 PASS
KIT_C_USED_4_PRECHECK_PASS
```

- The owner link (7b) above counts the unit of 0x00676BE0 once, with its thin row: 2 lines of double definitions at the head, none now. Another run in my hand-over script links the thin row and its unit as two objects and so says "gained 1" (`CThingBaseDef::Transfer`); logs/ownlink_unit.log is the one that counts.
- No shared-header warning in any file of the kit.

- home_change.py --report, both directions: 14 rows measured, 10 unchanged, 4 from strong to pick-any (the four above), none from pick-any to strong. logs/home_change.txt.
- harmless_copy.py and strongdef_check.py were also run by hand over all rows before the build: 15 of 15 copies accepted, 0 clashes. logs/prebuild.txt.
- Stage hash 53f5759161165827069d65977d10700f6767fcf5 (28 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: nine definition classes persist through the shared headers, and the destructor of the component set's traits has its PDB name`
- Body: `The Transfer functions of nine definition classes had their own models of the persist context; they use the shared headers now and hold the size-code forms of Fable.exe. Fifteen unused copies leave out one store of a value that nothing reads; they are accepted on measurements. The destructor at 0x00676AD0 gets its name from FableWin.pdb. Thirteen tests run the row's own object instead of a model.`
