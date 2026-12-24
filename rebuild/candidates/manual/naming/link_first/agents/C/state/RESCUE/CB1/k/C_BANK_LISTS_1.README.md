# C_BANK_LISTS_1: the four lists of a sound bank and their keyed bases are classes of libpk

Account C link-first kit, 93 rows: 62 rows with code of their own and 31 rows that are unwind code of nine of them. Built from account A's hand-over (NE4, agents/A/WIP/NE4/BANK_LISTS_1) and the reader's replay of it. Names and class models only: the function of every row keeps its bytes.

## What was wrong

The bank at 0x00C0EDF0 (constructor) and 0x00C0ECE0 (destructor) has four lists as members. Their 60 functions had no common class: some took a table address as class name (`CVtable_012b2560`), others shared a stand-in (`??1T@@QAE@XZ`), the comparators were free functions, and four deleting destructors stood in `CLandscapeBackgroundPatch`, a class of the landscape engine. The bank's constructor and destructor each had models of their own for all four lists.

## The classes

All in libpk/CStreamSoundBank.h, behind the new switch FABLE_RETAIL_BANK_LISTS.

| Member | Class | Table | Sorted by | Keyed base, its table |
|---|---|---|---|---|
| +0x38 | CBufferedSampleList | 0x012B2560 | CBufferedSample::GetPosition (+0x28) | PKCTRKeyedList, 0x012B2440 |
| +0x50 | CDriverList | 0x012B2350 | CDriver::GetSample (+4) | PKCTRMultiKeyedList, 0x012B2488 |
| +0x60 | CDeferredTriggerList | 0x012B23A0 | CDeferredTrigger::GetKey (+0) | PKCTRKeyedList, 0x012B24D0 |
| +0x74 | CDriverGroupList | 0x012B23F0 | CDriverGroup::GetNumber (+4) | PKCTRKeyedList, 0x012B2518 |

The container of the last one is always a tree (PKCTRRedblackTree, built with an allocator); the other three have a PKCTRMorphable.

**PKCTRMultiKeyedList** is a new class of libpk/PKCTRKeyedList.h (switch FABLE_RETAIL_PKCTRMULTIKEYEDLIST). The comparators of the drivers differ from those of the keyed list: 0x00C0F660 `IsEqual` compares the two addresses, 0x00C0F680 `IsLess` orders drivers of one sample by address. So this list takes several drivers with one sample. Its other four functions are as in PKCTRKeyedList.

**CDeferredTrigger** was landed as `CQueuedEvent {type, time, data}`. The bank is an LHA::CBank (type records of Ego_r and FableWin; table 0x012B25A8). Its slot 3 is `RemoveDeferredTriggerTable()`, here 0x00C0EA10, which empties this list. Its slot 4 is `GetDeferredTriggerParams(uint, uint& offset, uint& size)`, here 0x00C0E6B0, which looks one up by its first word and hands out the other two. So the members are m_key, m_offset, m_size. The class name itself is ours.

**Names.** libpk has no PDB and no RTTI, so all 60 new names are descriptive (basis `style`, DESCRIPTIVE.tsv). CDriver, CDriverGroup and CBufferedSample are landed names.

## Eight home changes on A's MAY list (851f6d273a)

These eight are inline functions of the shared header. Fable.exe has each of them inline in the bank's constructor or destructor, and also out of line. The homes 0x00C0F580, 0x00C0F780, 0x00C0F980, 0x00C0FDF0, 0x00C0FE40, 0x00C0FE90, 0x00C0FEE0 and 0x00C0FF30 go from strong to pick-any (HOME_CHANGE.tsv). HOMEX

| Row | Function | Inline in Fable.exe | What refers to the function itself |
|---|---|---|---|
| 0x00C0FDF0 | `CBufferedSampleList` constructor | 0x00C0EE35 to 0x00C0EE4F, in 0x00C0EDF0 | nothing: no call, jump or data word |
| 0x00C0FE90 | `CDriverList` constructor | 0x00C0EE54 to 0x00C0EE78 | nothing |
| 0x00C0FEE0 | `CDeferredTriggerList` constructor | 0x00C0EE7D to 0x00C0EE97 | nothing |
| 0x00C0FF30 | `CDriverGroupList` constructor | 0x00C0EE9C to 0x00C0EEBC | nothing |
| 0x00C0FE40 | `~CBufferedSampleList` | 0x00C0ED94 to 0x00C0EDAE, in 0x00C0ECE0 | call at 0x00C0FF83 (deleting destructor 0x00C0FF80); jumps of the unwind code at 0x012110B5 and 0x01211131 |
| 0x00C0F580 | `~CDriverList` | 0x00C0ED74 to 0x00C0ED8E | call at 0x00C0FB83 (0x00C0FB80); jumps at 0x012110C0 and 0x01211144 |
| 0x00C0F780 | `~CDeferredTriggerList` | 0x00C0ED54 to 0x00C0ED6E | call at 0x00C0FBA3 (0x00C0FBA0); jumps at 0x012110CB and 0x01211157 |
| 0x00C0F980 | `~CDriverGroupList` | 0x00C0ED34 to 0x00C0ED4E | call at 0x00C0FBC3 (0x00C0FBC0); jumps at 0x012110D6 and 0x0121116A |

With the shared classes 0x00C0EDF0 and 0x00C0ECE0 still compile to retail's bytes, and the copies of these eight in their objects equal the homes.

SELX

**Units.** The constructor row of each list holds its five functions: constructor, destructor, deleting destructor, and the two destructors of the keyed base. The other sixteen are Option S thin rows of it.

**Destructors.** All are written out in the headers. The lists' own destructors store their own table first, which VC7.1's implicit destructor does not do. For the keyed classes retail's bytes do not tell whether the author wrote one; they follow PKCTRKeyedList, which has it.

**Flags.** Twelve rows get `/EHsc` (CATALOG_EDITS.tsv: old value none, new `/O2 /Oy /W3 /EHsc`): 0x00C0F040, 0x00C0F050, 0x00C0F060, 0x00C0F4D0, 0x00C0FB80, 0x00C0FBA0, 0x00C0FBC0, 0x00C0FD10, 0x00C0FD50, 0x00C0FD90, 0x00C0FDD0, 0x00C0FF80. With it the deleting destructors call the destructor, as retail does; without it VC7.1 writes the destructor out in eight of them (45 and 31 bytes). In the first four it is a used copy of a deleting destructor that needs it (homes 0x00C0F270, 0x00C0F490, 0x00C0F160). The rest of the unit in retail has the same flag: the constructors have an exception frame. For the build one local commit held these twelve flag lines, because the builder reads flags from the committed catalog; it was never pushed and is dropped. Pre-check and gate ran on plain FullDecomp-C. Four rows get a new PassPattern, because their tests no longer print the name of the landscape class.

**Shared headers.** Four, add-only: the two above, and a key getter each in libpk/CCustomDriver.h (`CDriver::GetSample`) and libpk/CDriverGroup.h (`CDriverGroup::GetNumber`), both behind FABLE_RETAIL_BANK_LISTS.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Class tables.** Every table that a row's own function stores was read against Fable.exe: 31 tables, 273 slots right, 41 pure slots; the deleting destructors in the objects have the bytes of the ones the tables name, and carry their landed names. Three slots are still wrong, as at HEAD: 0x00C0ECE0 and 0x00C0EDF0 have stand-in classes of one slot for the bank's own tables 0x012B25A8 and 0x012B221C. The next kit, C_BANK_CLASS_1, gives both rows the bank's class and cures them.
- **Copies.** usedcopies.py finds no used copy in the objects that differs from its home. NONAME lines for the kit's own rows: none.
- **Copies outside the kit (step 6b).** OUTSIDE
- **Tests.** The tests of 0x00C0ECE0 and 0x00C0EDF0 are unchanged, models of their own. The other 60 rows and 0x01211200 have tests that run their own code with one small container and plain items; before, most only printed their line or tested a model. A's agent tried 121 wrong bodies on them, and none passed (agents/A/WIP/NE4/BANK_LISTS_1/mutants.log; not repeated here). All 93 rows of the kit pass.
- **Including rows (--headers).** INCL
- **Local models.** 71 row sources, no new model.

**Names closed.** EXPECTED_MOVES.tsv: 62 addresses, 58 functions and four class tables, all from a split or a stand-in to one agreed name. No name of A's wait list.

**LEFT.tsv.** Empty: no row was left out.

## Open work

- The bank itself keeps its address names (0x00C0EDF0, 0x00C0ECE0) and its members 0x00C0EA10, 0x00C0E6B0 and 0x00C0E9E0 their own models; the views CDriverList and CDriverGroupList in libpk/CScriptHost.h stay with them. All that goes with the bank's own kit (C_BANK_CLASS_1). In the unwind code of 0x00C0EDF0 the base and the array member keep local names; Fable.exe calls ~LHA::CBank 0x00C0E580 and the destructor of CPtrArray<CSample*> 0x00C0EF40 there.
- Two functions of this family have no row: 0x00C0F290, the constructor of PKCTRList<CDeferredTrigger> (stores table 0x012B22C8), and 0x00C0F3A0, the same for PKCTRList<CDriverGroup> (table 0x012B2308).
- 0x00C0F8E0, 0x00C0F930 and 0x00C0F960 use the visitor base `CVtable_012b1c90` of libpk/PKCTRList.h. Its better name is PKCTRVisitor; that is a kit with all users of the header.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the four lists of a sound bank and their keyed bases are classes of libpk
- Body: 93 rows. The lists had table addresses as class names, and four of their functions stood in a landscape class. The drivers' list takes several items with one key, so it gets a keyed base of its own. Eight inline functions of the shared header become pick-any (MAY list). Twelve rows get /EHsc, which retail's unit has. Every own function still equals Fable.exe. Built from account A's hand-over (NE4).
