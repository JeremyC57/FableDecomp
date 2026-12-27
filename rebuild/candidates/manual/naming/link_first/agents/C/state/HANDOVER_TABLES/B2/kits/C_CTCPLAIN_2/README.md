# C_CTCPLAIN_2: seven deleting destructors of plain components get their real names

Account C kit (second builder machine): the rest of C_CTCPLAIN_1. 18 rows, no header, no switch: seven change, three get another title comment, eight only another test. Built with `respell_batch.py prep / build` at e5f38ce309, gated at d62ec3cc05.

**On top: what needs reading**

- **This kit answers what account A wrote on 27 December 2026 when it queued C_CTCPLAIN_1 (`COORDINATION_LOG.md`):** seven deleting destructors, slot 0 of tables that C_CTCPLAIN_1 made whole, still had a hand-written row with an old name, and three files said "loading" in the title and "full" in the code.
- **Seven homes go from strong to pick-any without a line in `HOME_CHANGE.tsv`,** because the compiler makes them now: 0x00732C90, 0x00770AA0, 0x007BBA30, 0x007C3E70, 0x007DFC80, 0x007E5B10 and 0x008ECE80, each a deleting destructor: pick-any.
- **Seven new thin rows (`OPTION_S.tsv`).** Each stands on the constructor of its class, a landed row that this kit does not change. The six other lines of the file are thin rows of C_CTCPLAIN_1 whose text stays.
- **0x0074E240, 0x00750010 and 0x00812370 change in the title comment only,** in the source and in the test: the second argument of `OnSerialise` is called `full`, as in the code.
- **Eight rows change in their test only: 0x004E3C6E, 0x004E48DA, 0x0074FDE0, 0x00750850, 0x00750980, 0x00757680, 0x00759550 and 0x00778D20.** Their tests, landed with C_CTCPLAIN_1, asked `_msize` of a block that was already freed, which C does not define. Two tests of C_NAVSOUND_1 with the same question failed once in the full gate; that the question was the cause is not proven. The tests have their own `free` now: it notes the block and leaves the memory alone, and the test asks how often the block was freed.

## 1. What changes, and why

**Problem.** The seven rows were free functions on local structs, or members with the names `ScalarDeletingDestructor` and `Dtor`. A table that needs the deleting destructor by its real name did not find it at its home, only as a copy in the constructor's object.

**Change.** The rows are thin rows of the file that writes the class table.

| Row | Class | Class table, slot 0 | Stands on | Destructor that it calls |
|---|---|---|---|---|
| 0x00732C90 | `CTCClock` | 0x01267044 | 0x00732780 | 0x00732CB0 |
| 0x00770AA0 | `CTCWeaponTrail` | 0x0126A5B4 | 0x0076E620 | 0x00770AC0 |
| 0x007BBA30 | `CTCDrunkenness` | 0x0126DEB4 | 0x007BB800 | 0x00686830 (`~CTCBase`) |
| 0x007C3E70 | `CTCDrainLife` | 0x0126E284 | 0x007C30E0 | 0x007C31C0 |
| 0x007DFC80 | `CTCFish` | 0x0126FD2C | 0x007DFB20 | 0x007DFCA0 |
| 0x007E5B10 | `CTCLifeTimer` | 0x012706A4 | 0x007E5970 | 0x00686830 (`~CTCBase`) |
| 0x008ECE80 | `CTCDegradableBase` | 0x01287F2C | 0x008EC850 | 0x007710A0 |

- **Names:** all seven stand in Ego_d.pdb in the form `??_G<class>@@UAEPAXI@Z`. No landed row outside the kit uses one of the old names; nothing in Fable.exe calls the seven functions, each stands in its class table only.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 18 OK.
- Slot 0 of each of the seven tables has a home row under its real name now (`vtgate2.py` prints no HOME_NAME line).
- Access letters: `access_def.py`, which compares the access and virtual letter of every name in the objects with the PDBs: 18 of 18 objects, 0 names with another letter, before and after the build.
- Copies: every copy in the objects was read against its home in Fable.exe, by the addresses that it is called with: no used copy differs. `stagecheck.sh` prints four lines for 0x00732C90 and 0x007BBA30 because it compiles against an older tree, from before C_CTCPLAIN_1.
- Checks before the gate, with the kit applied at e5f38ce309: pre-check PASS; step 4: 21 of 21 rows; step 4c: 55 references, 0 BAD; step 4d: 18 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 18 rows, 0 not PASS. 18 test files change: seven are new, three only in their title, eight are the repaired ones.
  - The new tests link the row's own object and call the function with the flag values 0 to 7: the destructor runs first, `operator delete` only when bit 0 is set, and the result is the object. The old tests of 0x007E5B10 and 0x008ECE80 only printed that they passed; those of the other five tested a model and not the row.
  - The eight repaired tests ran with a copy of the row that leaves the blocks and with one that frees them twice: all eight failed with each. The seven new ones have no deliberate errors: the compiler makes those functions, so there is no text to spoil.
  - All 18 tests were run once more with every freed block filled with 0xDD: all pass, so none of them reads freed memory.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- **Dead binding lines that stay:** the lines of six names at 0x004E3C6E, 0x004E48DA, 0x00750980, 0x00757680, 0x00759550 and 0x00812370 are used by no object. The kit does not change what these rows define or call, so the lines were unused at HEAD already.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

3 in 3 rows. The bytes of the copy equal Fable.exe. The name that it calls is right and stands in the table at the top; its home has another name at HEAD, so no landed row defines the name. Each object has a copy of the function itself, compiler-made and equal to Fable.exe.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x004E3C6E | `??_GCTCSearchableContainer@@UAEPAXI@Z` | `??1CTCContainer@@UAE@XZ` | 0x004E3C6E `?DestroyMembers@CObject_004e3c6e@@QAEXXZ` | yes |
| 0x0074FDE0 | `??_GCTCContainerRewardHero@@UAEPAXI@Z` | `??1CTCContainer@@UAE@XZ` | 0x004E3C6E `?DestroyMembers@CObject_004e3c6e@@QAEXXZ` | yes |
| 0x00759550 | `??1CTCWound@@UAE@XZ` | `??1?$_List_base@VCWound@CTCWound@@V?$allocator@VCWound@CTCWound@@@std@@@std@@QAE@XZ` | 0x00758B00 `?dtor_00758b00@@YIXPAUTreeList@@@Z` | yes |

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: seven deleting destructors of plain components under their real names (C_CTCPLAIN_2)`
- Body: `Seven deleting destructors in class tables that C_CTCPLAIN_1 made whole still had hand-written rows with old names. They are thin rows of the files that write the tables now. Three title comments name the argument as the code does. No row's own function changes a byte.`
