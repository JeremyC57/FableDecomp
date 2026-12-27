# C_CTCPLAIN_1: plain thing components with their whole class tables (chests, wounds, spells, timers and others)

Account C kit (second builder machine): the first kit from the list of open class tables between 0x00727000 and 0x00B10000. 54 rows, 15 changed headers of `engine/`, three new ones. Built with `respell_batch.py prep / build` at 7b035f0cb7, gated at 8cd7885f04.

**On top: what needs reading**

- **0x004E3C6E is `CTCContainer::~CTCContainer`, and its home goes from strong to pick-any (`HOME_CHANGE.tsv`).** Its row had an invented class and name. Ego_r.pdb and FableWin.pdb mark this destructor as the compiler's; FableWin.pdb and Ego_d.pdb have the name. Fable.exe calls it at 0x004E48DD and 0x0074FE33, jumps to it at 0x004E3CD2, and expands it in 0x0074FDE0 and 0x00750850. It is a thin row of 0x004E48A7 now, the constructor of `CTCSearchableContainer`, a file compiled for size that writes these 19 bytes by itself.
- **Two files have a scaffolding function for it, 0x0074E6B0 and 0x00750850.** VC7.1 writes the compiler's destructor where it is used first, in the mode that holds there. Compiled for speed the copy has 57 bytes. A small function in an unnamed namespace, marked in the source, uses it first in a region compiled for size, so the copy is that of the home. For whoever tries this cure next: that function alone did not help, because the constructor of `CTCContainer` stood in the class, and a constructor uses the destructor of its class too, so the first use was in the header. Now the class only declares the constructor, and the file of 0x0074E6B0 writes it `inline` behind the function; Fable.exe has no copy of it.
- **0x00750850 has a second scaffolding, marked in the source.** The destructor and the constructor of `CIntelligentPointer<CThing>` stand in the row once more, with the bodies of `engine/CIntelligentPointer.h`. The file ends with a region compiled for size for its template copies; without these two lines that region would also reach the copy of the pointer's deleting destructor 0x004A9710.
- **Three new headers: `CTCForcePushPower.h`, `CTCLifeTimer.h` and `CTCSearchableContainer.h`.** Members and functions of the class records of both PDBs, slots read from Fable.exe. The sizes are those that Fable.exe allocates: 0x28 at 0x004D4D1C, 0x14 at 0x004D652D and 0x20 at 0x004E746E. The member of `CTCSearchableContainer` stands 4 bytes lower than in Ego_r.pdb, because Fable.exe's vector is that much smaller. Two virtual functions of the PDBs, for the editor, are not in Fable.exe's table; the header names them.
- **Nine more homes go from strong to pick-any without a line in `HOME_CHANGE.tsv`:** the compiler makes them now, and a function written by hand stood there before.
  - 0x004E48DA, deleting destructor of `CTCSearchableContainer`: pick-any.
  - 0x0074FE30, deleting destructor of `CTCContainerRewardHero`: pick-any.
  - 0x00750980, deleting destructor of `CTCChest`: pick-any.
  - 0x007512A0, deleting destructor of `CTCExplodingObject`: pick-any.
  - 0x00759550, deleting destructor of `CTCWound`: pick-any.
  - 0x00778D00, deleting destructor of `CTCFamilyMember`: pick-any.
  - 0x007934D0, deleting destructor of `CTCDivineWrath`: pick-any.
  - 0x0079F510, deleting destructor of `CTCPhysicalShieldSpell`: pick-any.
  - 0x00758B00, `std::_List_base<CTCWound::CWound>::~_List_base`, a function of a class template: pick-any.
- **26 thin rows (`OPTION_S.tsv`), all new.** Two stand on files that this kit does not change: 0x009002C9 on 0x009025B1 and 0x009A4E40 on 0x009A3C20.
- **`/Gr` for three files and their thin rows (`CATALOG_EDITS.tsv`): 0x004E48A7, 0x0074E6B0 and 0x00750850.** Fable.exe calls STLport's `__destroy_aux` 0x004DD782 for the list of items with its arguments in ecx and edx (at 0x004E34C0); STLport gives this function no calling convention. The last two files end with `#pragma optimize("s", on)`: the template copies are size copies in Fable.exe, and VC7.1 writes them at the end of the file. The functions of the rows are not affected.
- **0x00757680 has `CTCWound::CWound::Kill` 0x007573C0 in the same file, without `inline`.** Fable.exe expands it in the destructor and calls it in 0x00757760.
- **0x00758B00 had a generated name.** It is `std::_List_base<CTCWound::CWound>::~_List_base`: the destructor of `CTCWound` calls it for the member `Wounds`, a `std::list<CTCWound::CWound>` in Ego_r.pdb and FableWin.pdb. FableWin.pdb lists the other functions of this instance, not this one. It is the only name of the kit that is not in Ego_d.pdb.

## 1. What changes, and why

**Problem.** These rows had local classes that listed only one of the virtual functions, or invented one. The compiler then writes a class table that is too short or has a wrong function, and a link may take it for the right one. A table counts as right when the names of all its slots fit and no copy that it uses differs from its home; in this kit both hold for all tables.

**Change.** The rows use the shared headers, or they are thin rows of a file that has the whole class.

| Table | Class | Rows whose object had it wrong | Slots |
|---|---|---|---|
| 0x01238C6C | `CIntelligentPointer<CThing>` | 0x007A54A0, 0x007B0150, 0x007C30E0 | 1 |
| 0x012431F4 | `CTCSearchableContainer` | 0x004E48A7 | 28 |
| 0x01267044 | `CTCClock` | 0x00732780 | 28 |
| 0x012693AC | `CTCContainer` | 0x0074E6B0 | 28 |
| 0x01269424 | `CTCContainerRewardHero` | 0x0074E6B0 | 28 |
| 0x0126957C | `CTCChest` | 0x00750850, 0x007508D0 | 28 |
| 0x01269674 | `CTCExplodingObject` | 0x00750BE0, 0x00750CD0 | 28 |
| 0x012698B4 | `CTCWound` | 0x00757680 | 28 |
| 0x0126A5B4 | `CTCWeaponTrail` | 0x0076E620 | 28 |
| 0x0126AADC | `CTCFamilyMember` | 0x00778AE0 | 28 |
| 0x0126AF14 | `CTCHighlightItem` | 0x0077C920, 0x0077CD30, 0x0077D140 | 28 |
| 0x0126BE84 | `CTCDivineWrath` | 0x0078F5A0 | 28 |
| 0x0126C41C | `CTCSummonableCreature` | 0x0079C240, 0x0079C570 | 28 |
| 0x0126C53C | `CTCPhysicalShieldSpell` | 0x0079E990 | 29 |
| 0x0126C9BC | `CTCForcePushPower` | 0x007A54A0, 0x007A62D0 | 28 |
| 0x0126D51C | `CTCFishingSpot` | 0x007B0150 | 28 |
| 0x0126DA14 | `CTCCrateStack` | 0x007B6610 | 28 |
| 0x0126DEB4 | `CTCDrunkenness` | 0x007BB800 | 28 |
| 0x0126E284 | `CTCDrainLife` | 0x007C30E0 | 28 |
| 0x0126FD2C | `CTCFish` | 0x007DFB20 | 28 |
| 0x012706A4 | `CTCLifeTimer` | 0x007E5970 | 28 |
| 0x01287F2C | `CTCDegradableBase` | 0x008EC850 | 31 |

0x009002C9 and 0x009A4E40 wrote wrong tables of their base classes (0x01288C60, 0x01289890, 0x01231710, 0x0129C95C, 0x0129AB38); now they have the objects of 0x009025B1 and 0x009A3C20.

- **Why the neighbours come along:** a destructor or deleting destructor that the same file writes; a function whose own name was wrong (0x0074E240, 0x00750010, 0x004E48C3, 0x004E3C6E, 0x00758B00, 0x00750E20, 0x0077CDE0, 0x004D37C6, 0x004D3E13); a deleting destructor that called the destructor under a false name (0x004E48DA, 0x00778D00, 0x007934D0, 0x0079F510); and 0x007B6C90, the deleting destructor of `CTCCrateStack`, whose object had a second constructor of that class with other bytes than 0x007B6610.
- **Changed headers, each by switches that are off by default:** `CTCChest.h`, `CTCClock.h`, `CTCContainer.h`, `CTCContainerRewardHero.h`, `CTCCrateStack.h`, `CTCDrainLife.h`, `CTCDrunkenness.h`, `CTCExplodingObject.h`, `CTCFamilyMember.h`, `CTCFish.h`, `CTCFishingSpot.h`, `CTCSummonableCreature.h`, `CTCWound.h` (every virtual function of the class records), `CExplodingObjectDef.h` (`StatGetTypeName`), `CWillButtonHelperTimer.h` (no destructor: the compiler's in both PDBs).
- **Names.**
  - 0x0074E240 and 0x00750010 are `OnSerialise`, slot 1, in Ego_r.pdb and FableWin.pdb; they were called `Persist`.
  - 0x004E48C3 is `CTCContainer::GetInterfaceType` (FableWin.pdb): it is slot 21 of `CTCContainer`'s own table, and `CTCSearchableContainer` inherits it.
  - 0x0076E620 is private and takes a `CThing&`; 0x0077CDE0, 0x00750E20 and the deleting destructors have the names of their classes.
  - 0x004D37C6 and 0x004D3E13 are `Alloc` of `CTCContainerRewardHero` and `CTCWeaponTrail` in both PDBs; their only landed user, 0x004EE23F, has these names already.
  - 0x00812370 changes only in the call of 0x0074E240. No landed row outside the kit uses one of the old names.

**Records (`VT_GONE.tsv`).**
  - 0x0079C570 and 0x007A62D0 no longer write a table named `??_7CIntelligentPointer@@6B@`, an invented class. HEAD binds that name to ten addresses. The objects have the real templates now: `??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@` 0x0123E7D8 in 0x0079C570 and `??_7?$CIntelligentPointer@VCThing@@@@6B@` 0x01238C6C in 0x007A62D0, both by the RTTI in front of the table. The rows' own functions do not use these tables, and their bytes do not change.
  - 0x009002C9 no longer writes three tables of base classes, which 0x008FD255, 0x0099A2D0 and 0x00A01C10 write.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 51 OK; for 0x0079C570, 0x007A62D0 and 0x009002C9 every table in the new object is right (`vtgate2.py`: OK). For the first two `vtbetter.py`, which the builder also runs, cannot match the invented name of HEAD (see Records); the gate asks it only when a table is wrong.
- Access letters: `access_def.py`, which compares the access and virtual letter of every name in the objects with the PDBs: 54 objects, 0 names with another letter.
- Copies: every copy in the objects was read against its home in Fable.exe (`stagecheck.sh`, `uc_count.py`), and once more by the addresses in Fable.exe's own code, without any name of HEAD: 99 functions, none differs.
- Header readers with the switches off: 162 rows can reach one of the changed headers. Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at 7b035f0cb7: pre-check PASS; step 4: 57 of 57 rows; step 4c: 259 references, 0 BAD; step 4d: 54 rows, 0 differ; step 6b: exit code 0, 0 clashes, 0 copies outside the kit that differ; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 54 rows, 0 not PASS. Each of the 54 rows has a new test that links the row's own object; the test of 0x009A4E40 includes the row instead, because that file uses functions of an anonymous namespace.
  - Constructors start from memory that is not zero; the values and the order of the calls were read from Fable.exe.
  - Destructors run by themselves and through slot 0 with both flags, with living, dead and missing particles, and with empty and filled lists.
  - 0x007DFB20 runs with eight seeds, one of them with an empty range.
  - 31 deliberate errors, each in a copy of a row: all 31 tests failed. The rows made by the compiler have none.
  - The callees are stand-ins, so the tests say nothing about them.

- What the build wrote into the sources: one `// Flags:` line in each of the nine rows that are compiled with `/Gr` (0x004E48A7, 0x004E48DA, 0x004E3C6E, 0x0074E6B0, 0x0074FE30, 0x0074FDE0, 0x00750850, 0x007508D0, 0x00750980). Nothing else differs from the drafts; no `// Leaf:` line was touched.

## 3. Not checked, and open

- Open: in 0x0074E240, 0x00750010 and 0x00812370 the title comment calls the second argument of `OnSerialise` "loading", the code calls it `full`. The next kit that edits them corrects the comment.
- The order of functions in a linked image.
- 0x007876D0 (`CTCSwitchableNavigation`'s destructor) is left out: the row and the names of its table come out right, but its copy of the deleting destructor 0x004D486F has 30 bytes, the home 28. Only a constructor compiled for size in the same file cures it, and that is the home 0x004D483F of another file.

## Landing
- Queue subject: `land: plain thing components with their whole class tables (C_CTCPLAIN_1)`
- Body: `54 rows of plain thing components had local classes, and the class tables in their objects were short or had invented functions. They use the shared headers now, three of them new. Nineteen functions get their real names. No row's own function changes a byte.`
