# C_EVENT_LISTS_1: the lists, the atmosphere class and the visitors of the atmosphere system write whole class tables

Account C link-first kit, 159 rows. 96 are edited. 39 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. Four of them (0x012139DB, 0x012139E3, 0x012139EB, 0x012139F6) named themselves in their `// Leaf:` line (`Unwind@...`), a symbol that no object has; the line names the parent now, as in the other landed unwind rows that have one. 24 are not edited (15 of them unwind rows): the text of an included header, libpk/CSoundAtmos.h, changes, their own code is the same.

## Why

The atmosphere system of the audio library (libpk) keeps the sound atmospheres of the maps and their channels. Its classes stood on small local classes at HEAD, with names made up from an address (`CVtable_012b28d8`, `CVtable_012b29b0`), shared stand-ins (`T`), or classes of other systems (`CEventScript`, `CActionSummonerLightning`), so their class tables had one slot, or no slot of the right name.

- **`CSoundAtmos`** (table 0x012B46FC, eight slots) implements `LHA::CAtmos`; at HEAD it was a "script", `CEventScript` on `CScriptRoot`.
- **`CSoundAtmosList`** (0x012B29B0, 17 slots), at +0x10 of the system, holds the atmospheres. It has no key.
- **`CSoundAtmosBankChannelList`** (0x012B28D8, 18 slots), at +0x40 of the system, holds the channels of all atmospheres by the bank of their driver group.
- **`CSoundAtmosChannelList`** (0x012B46B8, 17 slots), at +0x08 of an atmosphere, holds the channels of that atmosphere. It has no key.
- **`CFlagOverride`** (0x012B4630) implements `LHA::CMixerConfiguration` (0x012B2828): `SetGainFaderSend`, `SetPitchFaderSend` and the destructor.
- **`LHA::CAtmos`** (0x012B463C) has seven pure slots and a destructor.
- **Three visitors** carry the update of each frame: `CAtmosUpdateVisitor` (0x012B283C, on `CAtmosVisitor` 0x012B2834) goes over the atmospheres, `CAtmosChannelUpdateVisitor` (0x012B4664) over the channels of one atmosphere.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the objects of these rows write at HEAD: several numbers where the rows differed, "none" where no row wrote the table.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CTypedListBase` | 0x012B1AB0 | 5 | 1, 5 or 12 | 5 | 0x00C147D0 0x00C15150 0x00C15160 0x00C15170 0x00C15270 0x00C15290 0x00C15380 0x00C15440 0x00C154F0 0x00C15660 0x00C158A0 0x00C158E0 0x00C15900 0x00C15950 0x00C159A0 0x00C159F0 0x00C2C700 0x00C2C710 0x00C2CBD0 0x00C2CC60 0x00C2CD90 0x00C2CFC0 0x00C2CFE0 0x00C2D030 0x00C2D080 0x00C2D0A0 |
| `CVtable_012b1c90` | 0x012B1C90 | 2 | 2 | 2 | 0x00C153A0 0x00C153F0 0x00C15420 0x00C15450 0x00C154A0 0x00C154D0 |
| `LHA::CMixerConfiguration` | 0x012B2828 | 3 | 1 or 3 | 3 | 0x00C147B0 0x00C147D0 0x00C2C6B0 0x00C2C6E0 0x00C2C700 0x00C2C710 0x00C2CBD0 0x00C2CC60 0x00C2CD90 0x00C2CFC0 0x00C2D030 0x00C2D080 0x00C2D0A0 |
| `CAtmosVisitor` | 0x012B2834 | 2 | 1 | 2 | 0x00C14D80 0x00C15100 0x00C15110 0x00C15130 |
| `CAtmosUpdateVisitor` | 0x012B283C | 2 | 1 | 2 | 0x00C14D80 0x00C15100 0x00C15110 |
| `PKCTRList<CSoundAtmosChannel>` | 0x012B2848 | 16 | 16, as `PKCTRList<CEvent>` | 16 | 0x00C147D0 0x00C15170 0x00C15270 0x00C154F0 0x00C15660 0x00C158E0 0x00C159A0 0x00C2C700 0x00C2C710 0x00C2CBD0 0x00C2CD90 0x00C2CFC0 0x00C2CFE0 0x00C2D030 0x00C2D080 0x00C2D0A0 |
| `PKCTRList<CSoundAtmos>` | 0x012B2888 | 16 | 16 | 16 | 0x00C15290 0x00C15380 0x00C15440 0x00C158A0 0x00C15900 0x00C15950 0x00C159F0 |
| `PKCTRItemAdapter<CSoundAtmosChannel>` | 0x012B28C8 | 2 | 2 | 2 | 0x00C153A0 0x00C153F0 0x00C15420 |
| `PKCTRItemAdapter<CSoundAtmos>` | 0x012B28D0 | 2 | 2 | 2 | 0x00C15450 0x00C154A0 0x00C154D0 |
| `CSoundAtmosBankChannelList` | 0x012B28D8 | 18 | 1 | 18 | 0x00C15170 0x00C154F0 0x00C15660 0x00C158E0 0x00C159A0 |
| `PKCTRUnkeyedList<CSoundAtmos>` | 0x012B2920 | 17 | none | 17 | 0x00C15440 0x00C158A0 0x00C15900 0x00C15950 0x00C159F0 |
| `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>` | 0x012B2968 | 18 | none | 18 | 0x00C15170 0x00C154F0 0x00C15660 0x00C158E0 0x00C159A0 |
| `CSoundAtmosList` | 0x012B29B0 | 17 | 1 | 17 | 0x00C15440 0x00C158A0 0x00C15900 0x00C15950 0x00C159F0 |
| `CFlagOverride` | 0x012B4630 | 3 | 1 | 3 | 0x00C147B0 0x00C2C6B0 0x00C2C6E0 |
| `LHA::CAtmos` | 0x012B463C | 8 | 1 or 8 | 8 | 0x00C147D0 0x00C2C700 0x00C2C710 0x00C2CBD0 0x00C2CC60 0x00C2CD90 0x00C2CFC0 0x00C2D030 0x00C2D080 0x00C2D0A0 |
| `CVtable_012b465c` | 0x012B465C | 2 | 1 | 2 | 0x00C2CB80 0x00C2CD40 0x00C2CD50 |
| `CAtmosChannelUpdateVisitor` | 0x012B4664 | 2 | 1 | 2 | 0x00C2CB80 0x00C2CD40 0x00C2CD50 |
| `PKCTRUnkeyedList<CSoundAtmosChannel>` | 0x012B4670 | 17 | none | 17 | 0x00C147D0 0x00C2C700 0x00C2C710 0x00C2CBD0 0x00C2CD90 0x00C2CFC0 0x00C2CFE0 0x00C2D030 0x00C2D080 0x00C2D0A0 |
| `CSoundAtmosChannelList` | 0x012B46B8 | 17 | 1, 12 or 17 | 17 | 0x00C147D0 0x00C2C700 0x00C2C710 0x00C2CBD0 0x00C2CC60 0x00C2CD90 0x00C2CFC0 0x00C2CFE0 0x00C2D030 0x00C2D080 0x00C2D0A0 |
| `CSoundAtmos` | 0x012B46FC | 8 | 8 | 8 | 0x00C147D0 0x00C2C700 0x00C2C710 0x00C2CBD0 0x00C2CC60 0x00C2CD90 0x00C2CFC0 0x00C2D030 0x00C2D080 0x00C2D0A0 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CTypedListBase` 0x012B1AB0: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00C09890
- `CVtable_012b1c90` 0x012B1C90: 0 0x00BFEA08, 1 0x00C0A100
- `LHA::CMixerConfiguration` 0x012B2828: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00C147B0
- `CAtmosVisitor` 0x012B2834: 0 0x00BFEA08, 1 0x00C15130
- `CAtmosUpdateVisitor` 0x012B283C: 0 0x00C14D70, 1 0x00C15110
- `PKCTRList<CSoundAtmosChannel>` 0x012B2848: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00C15270, 5 0x00C151A0, 6 0x00C151B0, 7 0x00C151C0, 8 0x00C151E0, 9 0x00C15200, 10 0x00C153A0, 11 0x00C15220, 12 0x00C15230, 13 0x00C15240, 14 0x00C15250, 15 0x00C15260
- `PKCTRList<CSoundAtmos>` 0x012B2888: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00C15380, 5 0x00C152B0, 6 0x00C152C0, 7 0x00C152D0, 8 0x00C152F0, 9 0x00C15310, 10 0x00C15450, 11 0x00C15330, 12 0x00C15340, 13 0x00C15350, 14 0x00C15360, 15 0x00C15370
- `PKCTRItemAdapter<CSoundAtmosChannel>` 0x012B28C8: 0 0x00C15400, 1 0x00C15420
- `PKCTRItemAdapter<CSoundAtmos>` 0x012B28D0: 0 0x00C154B0, 1 0x00C154D0
- `CSoundAtmosBankChannelList` 0x012B28D8: 0 0x00C155D0, 1 0x00C155F0, 2 0x00C15620, 3 0x00C15640, 4 0x00C15660, 5 0x00C151A0, 6 0x00C151B0, 7 0x00C151C0, 8 0x00C151E0, 9 0x00C15200, 10 0x00C153A0, 11 0x00C15220, 12 0x00C15230, 13 0x00C15240, 14 0x00C15250, 15 0x00C15260, 16 0x00C15540, 17 0x00C155B0
- `PKCTRUnkeyedList<CSoundAtmos>` 0x012B2920: 0 0x00C15710, 1 0x00C15730, 2 0x00C15740, 3 0x00C157F0, 4 0x00C158A0, 5 0x00C152B0, 6 0x00C152C0, 7 0x00C152D0, 8 0x00C152F0, 9 0x00C15310, 10 0x00C15450, 11 0x00C15330, 12 0x00C15340, 13 0x00C15350, 14 0x00C15360, 15 0x00C15370, 16 0x00C156A0
- `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>` 0x012B2968: 0 0x00C155D0, 1 0x00C155F0, 2 0x00C15620, 3 0x00C15640, 4 0x00C158E0, 5 0x00C151A0, 6 0x00C151B0, 7 0x00C151C0, 8 0x00C151E0, 9 0x00C15200, 10 0x00C153A0, 11 0x00C15220, 12 0x00C15230, 13 0x00C15240, 14 0x00C15250, 15 0x00C15260, 16 0x00C15540, 17 0x00C155B0
- `CSoundAtmosList` 0x012B29B0: 0 0x00C15710, 1 0x00C15730, 2 0x00C15740, 3 0x00C157F0, 4 0x00C159F0, 5 0x00C152B0, 6 0x00C152C0, 7 0x00C152D0, 8 0x00C152F0, 9 0x00C15310, 10 0x00C15450, 11 0x00C15330, 12 0x00C15340, 13 0x00C15350, 14 0x00C15360, 15 0x00C15370, 16 0x00C156A0
- `CFlagOverride` 0x012B4630: 0 0x00C2C590, 1 0x00C2C600, 2 0x00C2C6E0
- `LHA::CAtmos` 0x012B463C: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00BFEA08, 5 0x00BFEA08, 6 0x00BFEA08, 7 0x00C2C710
- `CVtable_012b465c` 0x012B465C: 0 0x00BFEA08, 1 0x00C2CD70
- `CAtmosChannelUpdateVisitor` 0x012B4664: 0 0x00C2C740, 1 0x00C2CD50
- `PKCTRUnkeyedList<CSoundAtmosChannel>` 0x012B4670: 0 0x00C2CE30, 1 0x00C2CE50, 2 0x00C2CE60, 3 0x00C2CF10, 4 0x00C2CFC0, 5 0x00C151A0, 6 0x00C151B0, 7 0x00C151C0, 8 0x00C151E0, 9 0x00C15200, 10 0x00C153A0, 11 0x00C15220, 12 0x00C15230, 13 0x00C15240, 14 0x00C15250, 15 0x00C15260, 16 0x00C2CDC0
- `CSoundAtmosChannelList` 0x012B46B8: 0 0x00C2CE30, 1 0x00C2CE50, 2 0x00C2CE60, 3 0x00C2CF10, 4 0x00C2D080, 5 0x00C151A0, 6 0x00C151B0, 7 0x00C151C0, 8 0x00C151E0, 9 0x00C15200, 10 0x00C153A0, 11 0x00C15220, 12 0x00C15230, 13 0x00C15240, 14 0x00C15250, 15 0x00C15260, 16 0x00C2CDC0
- `CSoundAtmos` 0x012B46FC: 0 0x00C2C750, 1 0x00C2C7E0, 2 0x00C2CAD0, 3 0x00C2C970, 4 0x00C2C9D0, 5 0x00C2C730, 6 0x00C2CA40, 7 0x00C2D0A0

**Slots that several tables share.** Slots 5 to 15 of a list table are the members of its base, and each function has one name, that of its own row, in every table that holds it:

- 0x00C151A0 `MorphToArray`, 0x00C151B0 `MorphToTree`, 0x00C151C0 `Find`, 0x00C151E0 `Remove`, 0x00C15200 `Add`, 0x00C153A0 `ForEach`, 0x00C15220 `GetFirst`, 0x00C15230 `GetLast`, 0x00C15240 `GetItemByIndex`, 0x00C15250 `Reserve` and 0x00C15260 `GetCount` are members of `PKCTRList<CSoundAtmosChannel>`: in 0x012B2848, 0x012B2968, 0x012B4670, 0x012B28D8 and 0x012B46B8. At HEAD 0x00C151A0, 0x00C151B0, 0x00C151C0 and 0x00C15200 stood on the stand-in `T`, the other seven on `PKCTRList<CEvent>`.
- 0x00C152B0, 0x00C152C0, 0x00C152D0, 0x00C152F0, 0x00C15310, 0x00C15450, 0x00C15330, 0x00C15340, 0x00C15350, 0x00C15360 and 0x00C15370, the same members in the same order, belong to `PKCTRList<CSoundAtmos>`: in 0x012B2888, 0x012B2920 and 0x012B29B0. At HEAD they stood on `PKCTRList<CEventScript>`.

**Tables that this kit is the first to bind.** 0x012B2848, 0x012B2920, 0x012B2968 and 0x012B4670 have no binding at HEAD. Each address stands in Fable.exe once, in a small constructor that has no row and that nothing refers to. TABLE_CHANGES.tsv binds each by its slot 4, the deleting destructor, which is a row of the kit. vtgate2.py stops on such a table because only the kit binds it; every slot was read and is equal. VT_ACCEPT.tsv has one record per row, 31 in all. A granted these records on 2026-12-26 for these four tables and these rows, as the first binding of each table.

| Table | Stored at | In the constructor | Rows with a record |
|---|---|---|---|
| 0x012B2848 | 0x00C15186 | 0x00C15180 | 0x00C147D0 0x00C15170 0x00C15270 0x00C154F0 0x00C15660 0x00C158E0 0x00C159A0 0x00C2C700 0x00C2C710 0x00C2CBD0 0x00C2CD90 0x00C2CFC0 0x00C2CFE0 0x00C2D030 0x00C2D080 0x00C2D0A0 0x01211B10 0x01211BB0 0x012139DB 0x012139E3 0x012139EB 0x012139F6 0x01213A80 0x01213AA0 |
| 0x012B2920 | 0x00C15689 | 0x00C15680 | 0x00C15440 0x00C158A0 0x00C15900 0x00C15950 0x00C159F0 0x01211B70 0x01211B90 |
| 0x012B2968 | 0x00C158C9 | 0x00C158C0 | 0x00C15170 0x00C154F0 0x00C15660 0x00C158E0 0x00C159A0 0x01211B10 0x01211BB0 |
| 0x012B4670 | 0x00C2CDA9 | 0x00C2CDA0 | 0x00C147D0 0x00C2C700 0x00C2C710 0x00C2CBD0 0x00C2CD90 0x00C2CFC0 0x00C2CFE0 0x00C2D030 0x00C2D080 0x00C2D0A0 0x012139DB 0x012139E3 0x012139EB 0x012139F6 0x01213A80 0x01213AA0 |

**Rows outside the kit that hold one of these tables:** none is wrong any more. 0x00C473F0 (0x012B1AB0), 0x00C0A100 (0x012B1C90) and 0x00C2CD70 (0x012B465C) were the last ones on the list of wrong tables; they were compiled at HEAD and write all slots now (5, 2 and 2).

The system itself, its constructor 0x00C14E40 and destructor 0x00C14F90 with the table 0x012B29F8, and the channel class with 0x012B53B0 and 0x012B53A0 are rows of C_ATMOS_1, which lands directly after this kit.

## What changes in the code

- **One header for the family.** All rows work on libpk/CSoundAtmos.h. The three lists stand there on the templates `PKCTRUnkeyedList` and `PKCTRMultiKeyedList` with their real container, so VC7.1 writes their tables and those of the bases.
- **Which of two equal functions is whose.** ~PKCTRList, ~PKCTRUnkeyedList and ~PKCTRMultiKeyedList have the same seven bytes. The deleting destructor that calls each, and the class table that holds that deleting destructor, tell them apart: 0x00C15150 from 0x00C15270 (table 0x012B2848), 0x00C15170 from 0x00C158E0 (0x012B2968), 0x00C15440 from 0x00C158A0 (0x012B2920), 0x00C2CD90 from 0x00C2CFC0 (0x012B4670).
- **The slots of the atmosphere.** 0x00C2C750, 0x00C2C7E0, 0x00C2CAD0, 0x00C2C970, 0x00C2C9D0, 0x00C2C730 and 0x00C2CA40 are slots 0 to 6 of 0x012B46FC, under the names of `LHA::CAtmos`; at HEAD they stood on classes of the combat system. `AddToMapSystem` 0x00C2CA40 calls `CResourceRegistry::AddEntry` 0x00C2A490 and `Play` 0x00C2CAD0 calls `CInstanceRegistry::CreateInstance` 0x00C2BB10; these two stood on the game classes `CTCPropertyContainer` and `CTCMapwho` and are in the kit too.
- **The two error functions** of a list without a key, 0x00C15740 and 0x00C157F0 (and 0x00C2CE60, 0x00C2CF10 for the channel list), were "NScript" functions at HEAD. They are `IsKeyEqual` and `IsKeyLess` of `PKCTRUnkeyedList`: slots 2 and 3 of their tables, and their text says that a key object cannot be resolved.
- **The visitors.** `PKCDeferredBank::UpdateAtmospheres` 0x00C14D80 and `CSoundAtmos::UpdateChannels` 0x00C2CB80 build a visitor and send it over the list. Both were "activators" at HEAD. The three visitor classes stand in the new header libpk/CAtmosVisitors.h. 0x00C2CB80's visitor derives from `CVtable_012b465c` of libpk/CAllocateVisitor.h, the class that the landed visitors of the same table use.

## Homes on A's MAY list

HOME_CHANGE.tsv has nine lines (A's lists of 2026-12-23 and 2026-12-26 01:32 UTC).

| Home | Function | Why it is not a function of one source file |
|---|---|---|
| 0x00C15900 | `CSoundAtmosList` constructor | expanded in 0x00C14E40, member +0x10 |
| 0x00C159A0 | `CSoundAtmosBankChannelList` constructor | expanded in 0x00C14E40, member +0x40 |
| 0x00C15950 | `CSoundAtmosList` destructor | expanded in 0x00C14F90, member +0x10 |
| 0x00C154F0 | `CSoundAtmosBankChannelList` destructor | expanded in 0x00C14F90, member +0x40 |
| 0x00C2CFE0 | `CSoundAtmosChannelList` constructor | expanded in 0x00C2CBD0, member +0x08 |
| 0x00C15740 0x00C157F0 | `PKCTRUnkeyedList<CSoundAtmos>::IsKeyEqual`, `IsKeyLess` | members of a class template; they load the file name `...\libpk\PKCTRList.h` (0x012B1D14), and nothing calls them: the only references are slots 2 and 3 of 0x012B2920 and 0x012B29B0 |
| 0x00C2CE60 0x00C2CF10 | the same of `PKCTRUnkeyedList<CSoundAtmosChannel>` | the same text; slots 2 and 3 of 0x012B4670 and 0x012B46B8 |

## The tests

88 tests change. "HEAD" says what the test was before:

- **A**, 24 rows: it had no check; it created an object at most and printed the pass text.
- **B**, 58 rows: it held a copy of the function on classes of its own and checked that copy, not the row.
- **C**, 6 rows: it ran the code of the row already.

The tests of the four unwind rows include the test of 0x00C2CBD0. Their part on exceptions, like that of 0x00C2CBD0, runs only in a build with /EHsc; the lane compiles tests without it. All four passed both ways.

A new test includes the row's file and calls the row's function; the functions that one calls are recorders in the test. What the old test asked of the function is asked again, now of the row itself. The pass text is the one in the catalog.

| Row | HEAD | What the test checks now |
|---|---|---|
| 0x00C08B80 | C | as before; only a small class PKCDeferredBank is added, which the shared header no longer gives to this test |
| 0x00C147B0 | A | through its slot the destructor runs, and the object is freed only when it is deleted |
| 0x00C147D0 | A | the destructor leaves another class table behind and touches nothing else |
| 0x00C15150 | A | PKCTRList<CSoundAtmosChannel>: the destructor leaves another class table behind and touches nothing else |
| 0x00C15160 | A | PKCTRList<CSoundAtmos>: the destructor leaves another class table behind and touches nothing else |
| 0x00C15170 | A | the destructor leaves another class table behind and touches nothing else |
| 0x00C151A0 | A | PKCTRList<CSoundAtmosChannel>::MorphToArray makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C151B0 | A | PKCTRList<CSoundAtmosChannel>::MorphToTree makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C151C0 | A | PKCTRList<CSoundAtmosChannel>::Find makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C151E0 | A | PKCTRList<CSoundAtmosChannel>::Remove makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15200 | A | PKCTRList<CSoundAtmosChannel>::Add makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15220 | B | PKCTRList<CSoundAtmosChannel>::GetFirst makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15230 | B | PKCTRList<CSoundAtmosChannel>::GetLast makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15240 | B | PKCTRList<CSoundAtmosChannel>::GetItemByIndex makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15250 | B | PKCTRList<CSoundAtmosChannel>::Reserve makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15260 | B | PKCTRList<CSoundAtmosChannel>::GetCount makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15270 | A | PKCTRList<CSoundAtmosChannel>: through slot 4 the destructor runs, and the object is freed only when it is deleted |
| 0x00C15290 | B | PKCTRList<CSoundAtmos>: the constructor keeps the container it is given at +4 and calls nothing on it |
| 0x00C152B0 | C | PKCTRList<CSoundAtmos>::MorphToArray makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C152C0 | C | PKCTRList<CSoundAtmos>::MorphToTree makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C152D0 | C | PKCTRList<CSoundAtmos>::Find makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C152F0 | C | PKCTRList<CSoundAtmos>::Remove makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15310 | C | PKCTRList<CSoundAtmos>::Add makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15330 | B | PKCTRList<CSoundAtmos>::GetFirst makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15340 | B | PKCTRList<CSoundAtmos>::GetLast makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15350 | B | PKCTRList<CSoundAtmos>::GetItemByIndex makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15360 | B | PKCTRList<CSoundAtmos>::Reserve makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15370 | B | PKCTRList<CSoundAtmos>::GetCount makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back |
| 0x00C15380 | B | PKCTRList<CSoundAtmos>: through slot 4 the destructor runs, and the object is freed only when it is deleted |
| 0x00C153A0 | B | PKCTRList<CSoundAtmosChannel>: ForEach sends an adapter through the container, and the caller's visitor gets the item itself |
| 0x00C153F0 | B | PKCTRList<CSoundAtmosChannel>: the adapter's destructor leaves the table of its base behind and touches nothing else |
| 0x00C15400 | B | PKCTRList<CSoundAtmosChannel>: the adapter hands the visitor the item, not the container's entry |
| 0x00C15420 | B | PKCTRList<CSoundAtmosChannel>: through slot 1 the adapter's destructor runs, and the block is freed only when it is deleted |
| 0x00C15440 | A | the destructor leaves another class table behind and touches nothing else |
| 0x00C15450 | B | PKCTRList<CSoundAtmos>: ForEach sends an adapter through the container, and the caller's visitor gets the item itself |
| 0x00C154A0 | B | PKCTRList<CSoundAtmos>: the adapter's destructor leaves the table of its base behind and touches nothing else |
| 0x00C154B0 | B | PKCTRList<CSoundAtmos>: the adapter hands the visitor the item, not the container's entry |
| 0x00C154D0 | B | PKCTRList<CSoundAtmos>: through slot 1 the adapter's destructor runs, and the block is freed only when it is deleted |
| 0x00C154F0 | B | the destructor destroys the tree at +8 and frees nothing |
| 0x00C15540 | B | TransferAllFrom reserves room for both counts, moves every channel over in order and leaves the source empty |
| 0x00C155B0 | A | the container is asked with the list and the address of the key, and its answer comes back |
| 0x00C155D0 | A | two channels are equal only when they are one object, also when they play one bank |
| 0x00C155F0 | B | channels are in the order of their banks, unsigned, and those of one bank in the order of their addresses |
| 0x00C15620 | B | the key is a pointer to a bank; it matches the channels of that bank |
| 0x00C15640 | B | the key is below a channel when its bank is, as unsigned numbers |
| 0x00C15660 | A | through slot 4 the list is destroyed, and it is freed only when it is deleted |
| 0x00C156A0 | B | TransferAllFrom reserves room for both counts, moves every item over in order and leaves the source empty |
| 0x00C15710 | A | two entries are equal only when they are one object |
| 0x00C15730 | A | the order is that of the addresses, as unsigned numbers |
| 0x00C15740 | B | asking an unkeyed list for a key gives 0 after the message with file and line 39 and one debugger break; the message goes to the hook when there is one |
| 0x00C157F0 | B | asking an unkeyed list for a key gives 0 after the message with file and line 44 and one debugger break; the message goes to the hook when there is one |
| 0x00C158A0 | A | through slot 4 the destructor runs, and the object is freed only when it is deleted |
| 0x00C158E0 | B | through slot 4 the destructor runs, and the object is freed only when it is deleted |
| 0x00C15900 | B | the base gets the container at +8, which is built with the allocator |
| 0x00C15950 | B | the destructor destroys the tree at +8 and frees nothing |
| 0x00C159A0 | B | the base gets the container at +8, which is built with the allocator |
| 0x00C159F0 | B | through slot 4 the list is destroyed, and it is freed only when it is deleted |
| 0x00C2C590 | B | SetGainFaderSend hands the fader, the state and its own two words to SetMaskBit16, under the lock |
| 0x00C2C600 | B | SetPitchFaderSend hands the fader, the state and its own two words to SetMaskBit8, under the lock |
| 0x00C2C6B0 | B | the constructor clears the four words at +4 to +0xa and nothing behind them |
| 0x00C2C6E0 | B | through its slot the destructor runs, and the object is freed only when it is deleted |
| 0x00C2C700 | A | the destructor leaves another class table behind and touches nothing else |
| 0x00C2C710 | A | through its slot the destructor runs, and the object is freed only when it is deleted |
| 0x00C2C730 | A | the mixer settings are the member at +0x38 |
| 0x00C2C750 | B | DeleteMe asks the system, under the lock, to delete this atmosphere |
| 0x00C2C7E0 | B | no bank or an unknown group gives 0 and makes nothing; a known one gives a new channel that both parts of the system hear of, under the lock |
| 0x00C2C8F0 | B | both parts of the system hear of the channel before it is destroyed and freed, all under the lock |
| 0x00C2C970 | B | the count is that of the atmosphere's own channel list, read under the lock |
| 0x00C2C9D0 | B | the channel comes from the atmosphere's own list by its index, under the lock |
| 0x00C2CA40 | B | the map system gets the atmosphere, the id, the last value and then the other four in order; its answer comes back |
| 0x00C2CAD0 | B | each call takes the next handle of the event manager and passes a copy of the position; the answer comes back |
| 0x00C2CBD0 | B | a new atmosphere knows its system, has a list without channels and mixer settings, and is in the system's list; the steps, their order and the system read last; with exceptions also the unwinding |
| 0x00C2CC60 | B | the destructor deletes every channel that is left, takes the atmosphere out of the system's list and destroys its own list |
| 0x00C2CD90 | A | the destructor leaves another class table behind and touches nothing else |
| 0x00C2CDC0 | B | TransferAllFrom reserves room for both counts, moves every channel over in order and leaves the source empty |
| 0x00C2CE30 | A | two entries are equal only when they are one object |
| 0x00C2CE50 | A | the order is that of the addresses, as unsigned numbers |
| 0x00C2CE60 | B | asking an unkeyed list for a key gives 0 after the message with file and line 39 and one debugger break; the message goes to the hook when there is one |
| 0x00C2CF10 | B | asking an unkeyed list for a key gives 0 after the message with file and line 44 and one debugger break; the message goes to the hook when there is one |
| 0x00C2CFC0 | B | through slot 4 the destructor runs, and the object is freed only when it is deleted |
| 0x00C2CFE0 | B | the base gets the container at +8, which is built with the allocator |
| 0x00C2D030 | B | the destructor destroys the tree at +8 and frees nothing |
| 0x00C2D080 | B | through slot 4 the list is destroyed, and it is freed only when it is deleted |
| 0x00C2D0A0 | B | through slot 7 the destructor runs, and the object is freed only when it is deleted |
| 0x012139DB | B | the whole test of 0x00C2CBD0; with exceptions each throwing step again, for four fillings of the memory and with and without another system: the destructor of the interface base `LHA::CAtmos` runs in every case, leaves the class table of its base behind, and nothing outside the object changes |
| 0x012139E3 | B | the whole test of 0x00C2CBD0; with exceptions each throwing step again, for four fillings of the memory and with and without another system: the base destructor of the channel list runs also when the list's tree throws, leaves the class table of its base behind, and nothing outside the object changes |
| 0x012139EB | B | the whole test of 0x00C2CBD0; with exceptions each throwing step again, for four fillings of the memory and with and without another system: the destructor of the channel list runs when the second or the third step throws, leaves the class table of its base behind, and nothing outside the object changes |
| 0x012139F6 | B | the whole test of 0x00C2CBD0; with exceptions each throwing step again, for four fillings of the memory and with and without another system: the destructor of the mixer settings runs when the third step throws, leaves the class table of its base behind, and nothing outside the object changes |


## Names

`LHA::CAtmos` and `LHA::CMixerConfiguration` and the names of their slots come from the class records of FableWin.pdb and Ego_r.pdb. libpk itself has no PDB record and no RTTI, so the names of its own classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. `CSoundAtmos` follows the pattern of the library, where `CSoundSystem` implements `LHA::CSystem`; the game's own `CSoundAtmosLH` is another class. The class name `PKCDeferredBank` for the system stays, by the owner's decision of 2026-11-01. No address has two names, and no name stands on two addresses.

Renamed functions of the kit:

- 0x00C147B0 `LHA::CMixerConfiguration::`scalar_deleting_destructor'` (at HEAD `??_GCVtable_012b2828@@UAEPAXI@Z`)
- 0x00C14D70 `CAtmosUpdateVisitor::Visit` (at HEAD `?sub_00c14d70@CClass_00c14d70@@UAEXPAUCObject_00c2cb80@@@Z`)
- 0x00C14D80 `PKCDeferredBank::UpdateAtmospheres` (at HEAD `?OnActivate@CActivator_00c14d80@@QAEXXZ`)
- 0x00C15100 `CAtmosUpdateVisitor::~CAtmosUpdateVisitor` (at HEAD `??1T@@QAE@XZ`)
- 0x00C15110 `CAtmosUpdateVisitor::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c15110@T@@QAEPAXI@Z`)
- 0x00C15130 `??_GCAtmosVisitor@@UAEPAXI@Z` (at HEAD `??_GCVtable_012b2834@@UAEPAXI@Z`)
- 0x00C15150 `PKCTRList<CSoundAtmosChannel>::~PKCTRList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C15160 `PKCTRList<CSoundAtmos>::~PKCTRList` (at HEAD `??1?$PKCTRList@VCEventScript@@@@UAE@XZ`)
- 0x00C15170 `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::~PKCTRMultiKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C151A0 `PKCTRList<CSoundAtmosChannel>::MorphToArray` (at HEAD `?MorphToArray_00c151a0@T@@QAEXXZ`)
- 0x00C151B0 `PKCTRList<CSoundAtmosChannel>::MorphToTree` (at HEAD `?MorphToTree_00c151b0@T@@QAEXXZ`)
- 0x00C151C0 `PKCTRList<CSoundAtmosChannel>::Find` (at HEAD `?Find_00c151c0@T@@QAE_NPAX@Z`)
- 0x00C151E0 `PKCTRList<CSoundAtmosChannel>::Remove` (at HEAD `?Remove@?$PKCTRList@UCEvent@@@@UAEXPAUCEvent@@@Z`)
- 0x00C15200 `PKCTRList<CSoundAtmosChannel>::Add` (at HEAD `?Add_00c15200@T@@QAEXH@Z`)
- 0x00C15220 `PKCTRList<CSoundAtmosChannel>::GetFirst` (at HEAD `?GetFirst@?$PKCTRList@UCEvent@@@@UAEPAUCEvent@@XZ`)
- 0x00C15230 `PKCTRList<CSoundAtmosChannel>::GetLast` (at HEAD `?GetLast@?$PKCTRList@UCEvent@@@@UAEPAUCEvent@@XZ`)
- 0x00C15240 `PKCTRList<CSoundAtmosChannel>::GetItemByIndex` (at HEAD `?GetItemByIndex@?$PKCTRList@UCEvent@@@@UAEPAUCEvent@@J@Z`)
- 0x00C15250 `PKCTRList<CSoundAtmosChannel>::Reserve` (at HEAD `?Reserve@?$PKCTRList@UCEvent@@@@UAEXJ@Z`)
- 0x00C15260 `PKCTRList<CSoundAtmosChannel>::GetCount` (at HEAD `?GetCount@?$PKCTRList@UCEvent@@@@UAEJXZ`)
- 0x00C15270 `PKCTRList<CSoundAtmosChannel>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c15270@T@@QAEPAXI@Z`)
- 0x00C15290 `PKCTRList<CSoundAtmos>::PKCTRList` (at HEAD `??0?$PKCTRList@VCEventScript@@@@QAE@PAVPKCContainer_00c17b70@@@Z`)
- 0x00C152B0 `PKCTRList<CSoundAtmos>::MorphToArray` (at HEAD `?MorphToArray@?$PKCTRList@VCEventScript@@@@UAEXXZ`)
- 0x00C152C0 `PKCTRList<CSoundAtmos>::MorphToTree` (at HEAD `?MorphToTree@?$PKCTRList@VCEventScript@@@@UAEXXZ`)
- 0x00C152D0 `PKCTRList<CSoundAtmos>::Find` (at HEAD `?Find@?$PKCTRList@VCEventScript@@@@UAEPAVCEventScript@@PBV2@@Z`)
- 0x00C152F0 `PKCTRList<CSoundAtmos>::Remove` (at HEAD `?Remove@?$PKCTRList@VCEventScript@@@@UAEXPAVCEventScript@@@Z`)
- 0x00C15310 `PKCTRList<CSoundAtmos>::Add` (at HEAD `?Add@?$PKCTRList@VCEventScript@@@@UAEXPAVCEventScript@@@Z`)
- 0x00C15330 `PKCTRList<CSoundAtmos>::GetFirst` (at HEAD `?GetFirst@?$PKCTRList@VCEventScript@@@@UAEPAVCEventScript@@XZ`)
- 0x00C15340 `PKCTRList<CSoundAtmos>::GetLast` (at HEAD `?GetLast@?$PKCTRList@VCEventScript@@@@UAEPAVCEventScript@@XZ`)
- 0x00C15350 `PKCTRList<CSoundAtmos>::GetItemByIndex` (at HEAD `?GetItemByIndex@?$PKCTRList@VCEventScript@@@@UAEPAVCEventScript@@J@Z`)
- 0x00C15360 `PKCTRList<CSoundAtmos>::Reserve` (at HEAD `?Reserve@?$PKCTRList@VCEventScript@@@@UAEXJ@Z`)
- 0x00C15370 `PKCTRList<CSoundAtmos>::GetCount` (at HEAD `?GetCount@?$PKCTRList@VCEventScript@@@@UAEJXZ`)
- 0x00C15380 `PKCTRList<CSoundAtmos>::`scalar_deleting_destructor'` (at HEAD `??_G?$PKCTRList@VCEventScript@@@@UAEPAXI@Z`)
- 0x00C153A0 `?ForEach@?$PKCTRList@VCSoundAtmosChannel@@@@UAEXPAX@Z` (at HEAD `?ForEach@?$PKCTRList@UCEvent@@@@UAEXPAX@Z`)
- 0x00C153F0 `PKCTRItemAdapter<CSoundAtmosChannel>::~PKCTRItemAdapter` (at HEAD `??1?$PKCTRItemAdapter@UCEvent@@@@UAE@XZ`)
- 0x00C15400 `PKCTRItemAdapter<CSoundAtmosChannel>::Visit` (at HEAD `?Visit@?$PKCTRItemAdapter@UCEvent@@@@UAEXPAX@Z`)
- 0x00C15420 `PKCTRItemAdapter<CSoundAtmosChannel>::`scalar_deleting_destructor'` (at HEAD `??_G?$PKCTRItemAdapter@UCEvent@@@@UAEPAXI@Z`)
- 0x00C15440 `PKCTRUnkeyedList<CSoundAtmos>::~PKCTRUnkeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C15450 `?ForEach@?$PKCTRList@VCSoundAtmos@@@@UAEXPAX@Z` (at HEAD `?ForEach@?$PKCTRList@VCEventScript@@@@UAEXPAX@Z`)
- 0x00C154A0 `PKCTRItemAdapter<CSoundAtmos>::~PKCTRItemAdapter` (at HEAD `??1?$PKCTRItemAdapter@VCEventScript@@@@UAE@XZ`)
- 0x00C154B0 `PKCTRItemAdapter<CSoundAtmos>::Visit` (at HEAD `?Visit@?$PKCTRItemAdapter@VCEventScript@@@@UAEXPAX@Z`)
- 0x00C154D0 `PKCTRItemAdapter<CSoundAtmos>::`scalar_deleting_destructor'` (at HEAD `??_G?$PKCTRItemAdapter@VCEventScript@@@@UAEPAXI@Z`)
- 0x00C154F0 `CSoundAtmosBankChannelList::~CSoundAtmosBankChannelList` (at HEAD `??1CVtable_012b28d8@@QAE@XZ`)
- 0x00C15540 `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::TransferAllFrom` (at HEAD `?TransferAllFrom@CEventIndex@@UAEXPAV?$PKCTRList@UCEvent@@@@@Z`)
- 0x00C155B0 `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::FindByKey` (at HEAD `?ForwardToMemberVirtual_00c155b0@T@@QAEXH@Z`)
- 0x00C155D0 `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::IsEqual` (at HEAD `?PKCTRList_IsEqual_00c155d0@@YG_NPAX0@Z`)
- 0x00C155F0 `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::IsLess` (at HEAD `?Less@CVtable_012b28d8@@UBEHPBUCUnprovenItem_012b28d8@@0@Z`)
- 0x00C15620 `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::IsKeyEqual` (at HEAD `?EqualToKey@CVtable_012b28d8@@UBEHABKPBUCUnprovenItem_012b28d8@@@Z`)
- 0x00C15640 `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::IsKeyLess` (at HEAD `?LessThanKey@CVtable_012b28d8@@UBEHABKPBUCUnprovenItem_012b28d8@@@Z`)
- 0x00C15660 `CSoundAtmosBankChannelList::`scalar_deleting_destructor'` (at HEAD `?VecDel@T@@QAEPAXI@Z`)
- 0x00C156A0 `PKCTRUnkeyedList<CSoundAtmos>::TransferAllFrom` (at HEAD `?TransferAllFrom_CItemCollectionOwner_00c156a0@CItemCollectionOwner_00c156a0@@QAEXPAUCItemSource@@@Z`)
- 0x00C15710 `PKCTRUnkeyedList<CSoundAtmos>::IsEqual` (at HEAD `?PKCTRList_IsEqual_00c15710@@YG_NPAX0@Z`)
- 0x00C15730 `PKCTRUnkeyedList<CSoundAtmos>::IsLess` (at HEAD `?PKCTRList_IsLess_00c15730@@YGHII@Z`)
- 0x00C15740 `PKCTRUnkeyedList<CSoundAtmos>::IsKeyEqual` (at HEAD `?NScript_CreatePredicateChain_00c15740@@YGJPAX0@Z`)
- 0x00C157F0 `PKCTRUnkeyedList<CSoundAtmos>::IsKeyLess` (at HEAD `?NScript_BuildFilterPredicate_00c157f0@@YGJPAX0@Z`)
- 0x00C158A0 `PKCTRUnkeyedList<CSoundAtmos>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c158a0@T@@QAEPAXI@Z`)
- 0x00C158E0 `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C15900 `CSoundAtmosList::CSoundAtmosList` (at HEAD `??0CVtable_012b29b0@@QAE@PAX@Z`)
- 0x00C15950 `CSoundAtmosList::~CSoundAtmosList` (at HEAD `??1CVtable_012b29b0@@QAE@XZ`)
- 0x00C159A0 `CSoundAtmosBankChannelList::CSoundAtmosBankChannelList` (at HEAD `??0CVtable_012b28d8@@QAE@PAX@Z`)
- 0x00C159F0 `CSoundAtmosList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2A490 `CResourceRegistry::AddEntry` (at HEAD `?AddProperty@CTCPropertyContainer_00c2a490@@QAEJPAXJJ0000@Z`)
- 0x00C2BB10 `CInstanceRegistry::CreateInstance` (at HEAD `?CreateInstance@CTCMapwho_00c2bb10@@QAEPAXPAX000PBUCVector3_00c2bb10@@JJ@Z`)
- 0x00C2C590 `CFlagOverride::SetGainFaderSend` (at HEAD `?GetLeafDataFromWindow@CTCCameraPointFixedPoint_00c2c590@@QAEXPAX_N@Z`)
- 0x00C2C600 `CFlagOverride::SetPitchFaderSend` (at HEAD `?GetLeafDataFromWindow@CTCCameraPointFixedPoint_00c2c600@@QAEXPAX_N@Z`)
- 0x00C2C6E0 `CFlagOverride::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2C700 `LHA::CAtmos::~CAtmos` (at HEAD `??1CScriptRoot@@UAE@XZ`)
- 0x00C2C710 `LHA::CAtmos::`scalar_deleting_destructor'` (at HEAD `??_GCVtable_012b463c@@UAEPAXI@Z`)
- 0x00C2C730 `CSoundAtmos::GetMixerConfiguration` (at HEAD `?GetMemberAddress_00c2c730@T@@QAEPAUSub@@XZ`)
- 0x00C2C740 `CAtmosChannelUpdateVisitor::Visit` (at HEAD `?sub_00c2c740@CClass_00c2c740@@UAEXPAUCObject_00c38550@@@Z`)
- 0x00C2C750 `CSoundAtmos::DeleteMe` (at HEAD `?Register@CParticleProgram_00c2c750@@QAEXXZ`)
- 0x00C2C7E0 `CSoundAtmos::NewChannel` (at HEAD `?CreateParryBlockEvent@CCombatEventSource_00c2c7e0@@QAEPAUCEvent_00c2c7e0@@PAUCTarget_00c2c7e0@@PAX1@Z`)
- 0x00C2C8F0 `CSoundAtmos::DeleteChannel` (at HEAD `?HandleBlockParryEvent@CCombat_00c2c8f0@@QAEXPAUCEvent_00c2c8f0@@@Z`)
- 0x00C2C970 `CSoundAtmos::GetChannelCount` (at HEAD `?Query@CHTE_Executioner_00c2c970@@QAEJXZ`)
- 0x00C2C9D0 `CSoundAtmos::GetChannel` (at HEAD `?Query@CHTE_Executioner_00c2c9d0@@QAEJPAX@Z`)
- 0x00C2CA40 `CSoundAtmos::AddToMapSystem` (at HEAD `?CreateParryBlockEvent@CCombat_00c2ca40@@QAEPAXPAX00000@Z`)
- 0x00C2CAD0 `CSoundAtmos::Play` (at HEAD `?CreateInstance@CCombat_00c2cad0@@QAEPAXPAX0PBUC3DVector_00c2cad0@@00@Z`)
- 0x00C2CB80 `CSoundAtmos::UpdateChannels` (at HEAD `?OnActivate@CActivator_00c2cb80@@QAEXXZ`)
- 0x00C2CBD0 `CSoundAtmos::CSoundAtmos` (at HEAD `??0CEventScript@@QAE@PAUCScriptOwner@@@Z`)
- 0x00C2CC60 `CSoundAtmos::~CSoundAtmos` (at HEAD `??1CEventScript@@UAE@XZ`)
- 0x00C2CD40 `CAtmosChannelUpdateVisitor::~CAtmosChannelUpdateVisitor` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2CD50 `CAtmosChannelUpdateVisitor::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2cd50@T@@QAEPAXI@Z`)
- 0x00C2CD90 `PKCTRUnkeyedList<CSoundAtmosChannel>::~PKCTRUnkeyedList` (at HEAD `??1?$PKCTRList@UCEvent@@@@UAE@XZ`)
- 0x00C2CDC0 `PKCTRUnkeyedList<CSoundAtmosChannel>::TransferAllFrom` (at HEAD `?TransferAllFrom@CEventContainer@@UAEXPAV?$PKCTRList@UCEvent@@@@@Z`)
- 0x00C2CE30 `PKCTRUnkeyedList<CSoundAtmosChannel>::IsEqual` (at HEAD `?PKCTRList_IsEqual_00c2ce30@@YG_NPAX0@Z`)
- 0x00C2CE50 `PKCTRUnkeyedList<CSoundAtmosChannel>::IsLess` (at HEAD `?PKCTRList_IsLess_00c2ce50@@YGHII@Z`)
- 0x00C2CE60 `PKCTRUnkeyedList<CSoundAtmosChannel>::IsKeyEqual` (at HEAD `?PKCTRList_KeyErrorHandler_00c2ce60@@YGJPAX0@Z`)
- 0x00C2CF10 `PKCTRUnkeyedList<CSoundAtmosChannel>::IsKeyLess` (at HEAD `?PKCTRList_KeyErrorHandler_00c2cf10@@YGJPAX0@Z`)
- 0x00C2CFC0 `PKCTRUnkeyedList<CSoundAtmosChannel>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2cfc0@T@@QAEPAXI@Z`)
- 0x00C2CFE0 `CSoundAtmosChannelList::CSoundAtmosChannelList` (at HEAD `??0CVtable_012b46b8@@QAE@PAX@Z`)
- 0x00C2D030 `CSoundAtmosChannelList::~CSoundAtmosChannelList` (at HEAD `??1CEventContainer@@UAE@XZ`)
- 0x00C2D080 `CSoundAtmosChannelList::`scalar_deleting_destructor'` (at HEAD `??_GCEventContainer@@UAEPAXI@Z`)
- 0x00C2D0A0 `CSoundAtmos::`scalar_deleting_destructor'` (at HEAD `??_GCEventScript@@UAEPAXI@Z`)

## Headers

New: libpk/CAtmosVisitors.h (the three visitors).

Changed: libpk/CSoundSystemOwner.h. Its own two-member model of `PKCDeferredBank` stands behind `#ifndef FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS` now, because the same class stands whole in libpk/CSoundAtmos.h and one file cannot have both. Only 0x00C08B80 (with its test) and 0x00C2CAD0 set the switch; every other row reads the header as before.

Changed: libpk/CSoundAtmos.h without a switch. The lists stand on the list templates, the channel class stands before the lists, the system gets its constructor, its destructor and all 18 slots, and the two registries move to libpk/CResourceRegistry.h, which C_PKTABLES_3 lands. A new switch, FABLE_RETAIL_FLAG_OVERRIDE_DESTRUCTOR_INLINE, is off by default. libpk/LHA_CChannel.h gets FABLE_RETAIL_LHA_CCHANNEL_MIXER, off by default: the result type of slot 2 as in the class records of both PDBs.

**24 rows are in the kit only because the text of an included header, libpk/CSoundAtmos.h, changes for them; their own code is the same:** 0x00C2BAF0 0x00C37990 0x00C37C90 0x00C37DA0 0x00C38330 0x00C38350 0x00C37B90 0x00C47340 0x00C473F0 and the unwind rows 0x01214660 0x01214699 0x012146A4 0x012146AC 0x012146C1 0x012146CC 0x012146D7 0x01215670 0x01215678 0x01215683 0x0121568B 0x012156A0 0x012156AB 0x012156B6 0x012156BE. They reach the header through libpk/CSoundEmitter.h. None of their files changes.

The kit uses headers of C_PKLISTS_1, C_PKTABLES_2, C_PKLISTS_2 and C_PKTABLES_3, which have landed.

Headers that another kit of account C changes too, with the order: libpk/CSoundSystemOwner.h (before C_ATMOS_1 and C_BANK_CLASS_1; C_PKTABLES_7 has landed), libpk/CSoundAtmos.h (before C_BANK_CLASS_1).

libpk/CStreamBuffer.h gets the opt-in FABLE_RETAIL_LIBPK_REQUEST_HANDLERS, which only 0x00C26DE0 sets. With it the header takes `CStreamCompletionHandler` from libpk/PKCRequestHandlers.h (kit C_PKTABLES_4), where the class has its interface as base. HEAD's own text of the class stays in CStreamBuffer.h for the other files that include it: 308 landed rows, 292 of them through libpk/CSoundEventLists.h. None of them defines or calls anything of the class. Taking the old text out would change the text of all of them; that is open work for a kit of its own after the tables.

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

libpk/CEventScript.h and libpk/CConstraintRepeat_00c38470.h have no user left but 0x00C38400, 0x00C38410, 0x00C38570 and 0x00C38600 after this kit. All four are rows of C_ATMOS_1, which lands directly after it and ends both headers.

## Compiler flags

15 rows get new flags in the catalog (CATALOG_EDITS.tsv):

- from `none` to `/O2 /Oy /W3 /EHsc`: 0x00C147B0, 0x00C15100, 0x00C15110, 0x00C15170, 0x00C15440, 0x00C15660, 0x00C158A0, 0x00C158E0, 0x00C159F0, 0x00C2C6B0, 0x00C2C6E0, 0x00C2C710, 0x00C2CD40, 0x00C2CD50, 0x00C2CFC0

Fifteen rows get the flags /O2 /Oy /W3 /EHsc of the file they include (CATALOG_EDITS.tsv; A's yes of 2026-12-26, 01:32 and 01:58 UTC). None has a frame of its own; the ties are read in Fable.exe: 0x00C15100, 0x00C15170, 0x00C15440 and 0x00C2CD40 are called from unwind code; 0x00C15110, 0x00C158E0, 0x00C158A0 and 0x00C2CD50 call these four; 0x00C15660 and 0x00C159F0 call 0x00C154F0 and 0x00C15950, which have a frame; 0x00C2CFC0 calls 0x00C2CD90, which has the flag at HEAD. 0x00C2C6B0 is called by 0x00C14E40, 0x00C2CBD0 and 0x00C38570, all with a frame; 0x00C2C6E0 calls 0x00C147D0, which has the flag at HEAD. 0x00C147B0 and 0x00C2C710 are thin rows of files with the flag: their own bytes are the same with and without it, so they prove nothing by themselves; the tables of their classes, 0x012B2828 and 0x012B463C, are stored in functions of the same file group.

The own function of each of these rows is byte-equal to Fable.exe with the flags, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

OPEN_CALLERS.tsv names the landed callers outside the kit that bind another name for a function of this kit. All are rows of C_ATMOS_1, which lands directly after it and gives them the right names; these names stood there at HEAD. One line goes the other way: 0x00C2C7E0 calls the constructor of the channel, 0x00C38570, by the name that C_ATMOS_1 gives it, so for one landing that address has two names. Its class writes the tables 0x012B53B0 and 0x012B53A0 and would have brought eleven more rows.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C15100, 0x00C15110 of 0x00C14D80
- 0x00C15440, 0x00C158A0, 0x00C15950, 0x00C159F0 of 0x00C15900
- 0x00C15170, 0x00C154F0, 0x00C15660, 0x00C158E0 of 0x00C159A0
- 0x00C147B0, 0x00C2C6E0 of 0x00C2C6B0
- 0x00C2CD40, 0x00C2CD50 of 0x00C2CB80
- 0x00C147D0, 0x00C2C700, 0x00C2C710, 0x00C2CD90, 0x00C2CFC0, 0x00C2D030, 0x00C2D080, 0x00C2D0A0 of 0x00C2CBD0

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** 78 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). 31 of them need the VT_ACCEPT records named above. Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 37 homes, 0x00C15110, 0x00C15150, 0x00C15170, 0x00C151A0, 0x00C151B0, 0x00C151C0, 0x00C15200, 0x00C15270, 0x00C15440, 0x00C154F0, 0x00C15540, 0x00C155B0, 0x00C155D0, 0x00C155F0, 0x00C15620, 0x00C15640, 0x00C15660, 0x00C156A0, 0x00C15710, 0x00C15730, 0x00C15740, 0x00C157F0, 0x00C158A0, 0x00C158E0, 0x00C15900, 0x00C15950, 0x00C159A0, 0x00C159F0, 0x00C2C6E0, 0x00C2CD50, 0x00C2CDC0, 0x00C2CE30, 0x00C2CE50, 0x00C2CE60, 0x00C2CF10, 0x00C2CFC0, 0x00C2CFE0, go from strong to pick-any. 9 of them are deleting destructors (0x00C15110 0x00C15270 0x00C15660 0x00C158A0 0x00C158E0 0x00C159F0 0x00C2C6E0 0x00C2CD50 0x00C2CFC0), which VC7.1 always makes pick-any. 19 are members of class templates (0x00C15150 0x00C15170 0x00C151A0 0x00C151B0 0x00C151C0 0x00C15200 0x00C15440 0x00C15540 0x00C155B0 0x00C155D0 0x00C155F0 0x00C15620 0x00C15640 0x00C156A0 0x00C15710 0x00C15730 0x00C2CDC0 0x00C2CE30 0x00C2CE50): the language rule makes them pick-any. 9 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00C154F0 0x00C15740 0x00C157F0 0x00C15900 0x00C15950 0x00C159A0 0x00C2CE60 0x00C2CF10 0x00C2CFE0). The 9 unwind rows of such a home change with it: 0x01211B10 0x01211B30 0x01211B50 0x01211B70 0x01211B90 0x01211BB0 0x01213A40 0x01213A60 0x01213A80. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 159 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers or a changed source (--headers).** 523 landed rows outside the kit include one of the 4 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 135 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 110 addresses that got a name: 65 end as agree_descriptive, 31 end as agree_std, 13 end as agree_unverified, 1 end as standin.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names have another signature in a PDB.

**LEFT.tsv.** No line: all 159 rows proved.

**Open work.**

- The constructors 0x00C15180, 0x00C158C0, 0x00C15680 and 0x00C2CDA0 of the four tables above have no row. They are missing rows, claimed by account C, and come after the class tables; they are not part of this kit.
- 0x00C2C7E0 and 0x00C2C8F0 call 0x00C2A7F0, 0x00C2BCF0, 0x00C2A840 and 0x00C2BD40 by stand-in names, as at HEAD.
- 0x012B465C, the table of the base of the channel visitor, keeps its class name with an address, `CVtable_012b465c`, as the landed visitors have it.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 7d0f5bff28; stage sha 9ab7782aeba13afab7ef173dd03bcfbca3fb47f1.

## Landing

- Queue subject: land: the lists, the atmosphere class and the visitors of the atmosphere system write whole class tables, 159 rows
- Body: 159 rows, 96 of them edited. The three lists of the atmosphere system, the class CSoundAtmos and the visitors that update them each frame stand on shared classes of libpk, so VC7.1 writes all slots of their class tables. The interface names come from both PDBs, the names of the library classes are descriptive. 15 rows get the /EHsc flag of the file they include. Lands before C_ATMOS_1.
