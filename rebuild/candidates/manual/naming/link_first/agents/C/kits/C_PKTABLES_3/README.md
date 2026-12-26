# C_PKTABLES_3: the lists of the atmosphere system and the sound emitter write whole class tables

Account C link-first kit, 185 rows. 111 are edited. 74 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys.

## Why

The atmosphere system of the audio library (libpk) keeps its sounds, map cells and emitters in typed lists. The list classes derive from `PKCTRKeyedList`, `PKCTRMultiKeyedList` or `PKCTRUnkeyedList`, these from `PKCTRList`, and that from `CTypedListBase`. At HEAD the constructors and destructors stood on small local classes: a table had one slot, or twelve, in place of 17 or 18, and most of the classes had made-up names. C_PKLISTS_2 has landed the names of the functions in the slots and the shared headers. This kit puts the constructors, destructors and deleting destructors on those classes, so VC7.1 writes the tables itself.

The root table 0x012B1AB0 (`CTypedListBase`) is stored by every list destructor: the store is what is left of the base destructors, which are inline and empty.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CTypedListBase` | 0x012B1AB0 | 5 | 1 | 5 | 0x00C2A9B0 0x00C2ACD0 0x00C2ACE0 0x00C2ACF0 0x00C2B170 0x00C2B220 0x00C2B380 0x00C2B4E0 0x00C2B940 0x00C2BE10 0x00C2BFA0 0x00C2C0C0 0x00C2C170 0x00C2C4D0 0x00C2F970 0x00C302B0 0x00C30550 0x00C30940 0x00C30BD0 0x00C30E20 0x00C36590 0x00C368B0 0x00C36B00 0x00C37130 0x00C37460 0x00C37470 0x00C37DA0 0x00C38060 0x00C382B0 0x00C3AC40 0x00C3ADE0 0x00C3B040 0x00C452C0 0x00C45750 0x00C478D0 0x00C47E00 |
| `CResourceSoundList` | 0x012B4268 | 18 | 1 | 18 | 0x00C2A8C0 0x00C2A9B0 0x00C2B220 0x00C2B990 |
| `CResourceKeyIndex` | 0x012B42B0 | 18 | 1 | 18 | 0x00C2A8C0 0x00C2A9B0 0x00C2B380 0x00C2B9E0 |
| `CResourceOwnerIndex` | 0x012B42F8 | 18 | 1 | 18 | 0x00C2A8C0 0x00C2A9B0 0x00C2B4E0 0x00C2BA30 |
| `CGridCursorList` | 0x012B4460 | 18 | 1 | 18 | 0x00C2A8C0 0x00C2A9B0 0x00C2B8F0 0x00C2B940 |
| `CEmitterKeyIndex` | 0x012B4510 | 18 | 12 | 18 | 0x00C2BD90 0x00C2BE10 0x00C2C170 0x00C2C520 |
| `CEmitterSourceIndex` | 0x012B45E8 | 18 | 12 | 18 | 0x00C2BD90 0x00C2BE10 0x00C2C480 0x00C2C4D0 |
| `the abstract visitor (CVtable_012b465c)` | 0x012B465C | 2 | 1,2 | 2 | 0x00C37F10 |
| `CSampleHeaderList` | 0x012B4B48 | 18 | 12 | 18 | 0x00C302B0 0x00C30400 0x00C304F0 0x00C30550 |
| `CLoadMessageList` | 0x012B4CC0 | 18 | 12 | 18 | 0x00C308F0 0x00C30940 0x00C30DD0 0x00C30E20 |
| `CAllocationRegistry` | 0x012B5180 | 18 | 12 | 18 | 0x00C364A0 0x00C36590 0x00C36AB0 0x00C36B00 |
| `CResourceWorldList` | 0x012B51F0 | 17 | 1 | 17 | 0x00C37130 0x00C372C0 0x00C37470 0x00C37720 |
| `CCreateEntryVisitor` | 0x012B528C | 2 | 1 | 2 | 0x00C37BD0 |
| `CAmbientSourceList` | 0x012B5328 | 18 | 12 | 18 | 0x00C37C90 0x00C37DA0 0x00C38260 0x00C382B0 |
| `CSoundEmitter` | 0x012B5370 | 12 | 1 | 12 | 0x00C37C90 0x00C37DA0 |
| `CDriverIndexList` | 0x012B5578 | 18 | 12 | 18 | 0x00C3ABF0 0x00C3AC40 0x00C3AFF0 0x00C3B040 |
| `CAmbientSoundList` | 0x012B7CE8 | 17 | 1 | 17 | 0x00C45700 0x00C45750 |
| `CAmbientChannelList` | 0x012B7FD0 | 17 | 1 | 17 | 0x00C47DB0 0x00C47E00 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CTypedListBase` 0x012B1AB0: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00C09890
- `CResourceSoundList` 0x012B4268: 0 0x00C2B300, 1 0x00C2B320, 2 0x00C2B340, 3 0x00C2B360, 4 0x00C2B640, 5 0x00C2AD20, 6 0x00C2AD30, 7 0x00C2AD40, 8 0x00C2AD60, 9 0x00C2AD80, 10 0x00C2B030, 11 0x00C2ADA0, 12 0x00C2ADB0, 13 0x00C2ADC0, 14 0x00C2ADD0, 15 0x00C2ADE0, 16 0x00C2B270, 17 0x00C2B2E0
- `CResourceKeyIndex` 0x012B42B0: 0 0x00C2B460, 1 0x00C2B480, 2 0x00C2B4A0, 3 0x00C2B4C0, 4 0x00C2B660, 5 0x00C2AE30, 6 0x00C2AE40, 7 0x00C2AE50, 8 0x00C2AE70, 9 0x00C2AE90, 10 0x00C2B0D0, 11 0x00C2AEB0, 12 0x00C2AEC0, 13 0x00C2AED0, 14 0x00C2AEE0, 15 0x00C2AEF0, 16 0x00C2B3D0, 17 0x00C2B440
- `CResourceOwnerIndex` 0x012B42F8: 0 0x00C2B5C0, 1 0x00C2B5E0, 2 0x00C2B600, 3 0x00C2B620, 4 0x00C2B680, 5 0x00C2AE30, 6 0x00C2AE40, 7 0x00C2AE50, 8 0x00C2AE70, 9 0x00C2AE90, 10 0x00C2B0D0, 11 0x00C2AEB0, 12 0x00C2AEC0, 13 0x00C2AED0, 14 0x00C2AEE0, 15 0x00C2AEF0, 16 0x00C2B530, 17 0x00C2B5A0
- `CGridCursorList` 0x012B4460: 0 0x00C2B750, 1 0x00C2B780, 2 0x00C2B7B0, 3 0x00C2B7E0, 4 0x00C2BA80, 5 0x00C2AF40, 6 0x00C2AF50, 7 0x00C2AF60, 8 0x00C2AF80, 9 0x00C2AFA0, 10 0x00C2B180, 11 0x00C2AFC0, 12 0x00C2AFD0, 13 0x00C2AFE0, 14 0x00C2AFF0, 15 0x00C2B000, 16 0x00C2B6C0, 17 0x00C2B730
- `CEmitterKeyIndex` 0x012B4510: 0 0x00C2C250, 1 0x00C2C270, 2 0x00C2C290, 3 0x00C2C2B0, 4 0x00C2C2D0, 5 0x00C2BFD0, 6 0x00C2BFE0, 7 0x00C2BFF0, 8 0x00C2C010, 9 0x00C2C030, 10 0x00C2C0D0, 11 0x00C2C050, 12 0x00C2C060, 13 0x00C2C070, 14 0x00C2C080, 15 0x00C2C090, 16 0x00C2C1C0, 17 0x00C2C230
- `CEmitterSourceIndex` 0x012B45E8: 0 0x00C2C3A0, 1 0x00C2C3C0, 2 0x00C2C3E0, 3 0x00C2C400, 4 0x00C2C570, 5 0x00C2BFD0, 6 0x00C2BFE0, 7 0x00C2BFF0, 8 0x00C2C010, 9 0x00C2C030, 10 0x00C2C0D0, 11 0x00C2C050, 12 0x00C2C060, 13 0x00C2C070, 14 0x00C2C080, 15 0x00C2C090, 16 0x00C2C310, 17 0x00C2C380
- `the abstract visitor (CVtable_012b465c)` 0x012B465C: 0 0x00BFEA08, 1 0x00C2CD70
- `CSampleHeaderList` 0x012B4B48: 0 0x00C2FF70, 1 0x00C2FF90, 2 0x00C2FFB0, 3 0x00C2FFD0, 4 0x00C303A0, 5 0x00C2F4C0, 6 0x00C2F4D0, 7 0x00C2F4E0, 8 0x00C2F500, 9 0x00C2F520, 10 0x00C2F980, 11 0x00C2F540, 12 0x00C2F550, 13 0x00C2F560, 14 0x00C2F570, 15 0x00C2F580, 16 0x00C2FEE0, 17 0x00C2FF50
- `CLoadMessageList` 0x012B4CC0: 0 0x00C30D30, 1 0x00C30D50, 2 0x00C30D70, 3 0x00C30D90, 4 0x00C30E70, 5 0x00C30AE0, 6 0x00C30AF0, 7 0x00C30B00, 8 0x00C30B20, 9 0x00C30B40, 10 0x00C30BE0, 11 0x00C30B60, 12 0x00C30B70, 13 0x00C30B80, 14 0x00C30B90, 15 0x00C30BA0, 16 0x00C30CA0, 17 0x00C30D10
- `CAllocationRegistry` 0x012B5180: 0 0x00C36A10, 1 0x00C36A30, 2 0x00C36A50, 3 0x00C36A70, 4 0x00C36B50, 5 0x00C367C0, 6 0x00C367D0, 7 0x00C367E0, 8 0x00C36800, 9 0x00C36820, 10 0x00C368C0, 11 0x00C36840, 12 0x00C36850, 13 0x00C36860, 14 0x00C36870, 15 0x00C36880, 16 0x00C36980, 17 0x00C369F0
- `CResourceWorldList` 0x012B51F0: 0 0x00C37530, 1 0x00C37550, 2 0x00C37560, 3 0x00C37610, 4 0x00C376C0, 5 0x00C2AE30, 6 0x00C2AE40, 7 0x00C2AE50, 8 0x00C2AE70, 9 0x00C2AE90, 10 0x00C2B0D0, 11 0x00C2AEB0, 12 0x00C2AEC0, 13 0x00C2AED0, 14 0x00C2AEE0, 15 0x00C2AEF0, 16 0x00C374C0
- `CCreateEntryVisitor` 0x012B528C: 0 0x00C379F0, 1 0x00C37F20
- `CAmbientSourceList` 0x012B5328: 0 0x00C381C0, 1 0x00C381E0, 2 0x00C38200, 3 0x00C38220, 4 0x00C38300, 5 0x00C37F70, 6 0x00C37F80, 7 0x00C37F90, 8 0x00C37FB0, 9 0x00C37FD0, 10 0x00C38070, 11 0x00C37FF0, 12 0x00C38000, 13 0x00C38010, 14 0x00C38020, 15 0x00C38030, 16 0x00C38130, 17 0x00C381A0
- `CSoundEmitter` 0x012B5370: 0 0x00C38320, 1 0x00C37A00, 2 0x00C37A10, 3 0x00C37A20, 4 0x00C37A30, 5 0x00C37A40, 6 0x00C37A70, 7 0x00C37A80, 8 0x00C37980, 9 0x00C37A90, 10 0x00C37AC0, 11 0x00C37AB0
- `CDriverIndexList` 0x012B5578: 0 0x00C3AF40, 1 0x00C3AF70, 2 0x00C3AF90, 3 0x00C3AFB0, 4 0x00C3B090, 5 0x00C3ACF0, 6 0x00C3AD00, 7 0x00C3AD10, 8 0x00C3AD30, 9 0x00C3AD50, 10 0x00C3ADF0, 11 0x00C3AD70, 12 0x00C3AD80, 13 0x00C3AD90, 14 0x00C3ADA0, 15 0x00C3ADB0, 16 0x00C3AEB0, 17 0x00C3AF20
- `CAmbientSoundList` 0x012B7CE8: 0 0x00C454B0, 1 0x00C454D0, 2 0x00C454E0, 3 0x00C45590, 4 0x00C457C0, 5 0x00C2AD20, 6 0x00C2AD30, 7 0x00C2AD40, 8 0x00C2AD60, 9 0x00C2AD80, 10 0x00C2B030, 11 0x00C2ADA0, 12 0x00C2ADB0, 13 0x00C2ADC0, 14 0x00C2ADD0, 15 0x00C2ADE0, 16 0x00C45440
- `CAmbientChannelList` 0x012B7FD0: 0 0x00C47B60, 1 0x00C47B80, 2 0x00C47B90, 3 0x00C47C40, 4 0x00C47E70, 5 0x00C47730, 6 0x00C47740, 7 0x00C47750, 8 0x00C47770, 9 0x00C47790, 10 0x00C478E0, 11 0x00C477B0, 12 0x00C477C0, 13 0x00C477D0, 14 0x00C477E0, 15 0x00C477F0, 16 0x00C47AF0

**Rows outside the kit that hold one of these tables and are still wrong:**

- 0x012B1AB0: 0x00C473F0
- 0x012B465C: 0x00C2CD70
- 0x012B7CE8: 0x00C44F80
- 0x012B7FD0: 0x00C473F0

0x012B1AB0 is still written with one slot by further rows of the audio library: 0x00C09380 0x00C098D0 0x00C0A160 0x00C14F90 0x00C2CC60 0x00C2DBE0 0x00C44F80 0x00C46860 0x00C473F0. They are rows of C_PKLISTS_3, C_BANK_CLASS_1 and C_ATMOS_1.

0x012B465C is the table of an abstract visitor. 0x00C37F10 writes both slots of it; its class keeps the landed stand-in name; C_EVENT_LISTS_1 names that as open work.

**Slot 4 of two tables gets its name in C_LISTDEL_1**, which lands after this kit: 0x00C2ADF0 in 0x012B4190 and 0x00C2AF00 in 0x012B41D0. These rows write the right function there, but its own row still has a made-up name. VT_ACCEPT.tsv has the lines; account A agreed to them (log, 2026-12-26 00:05 UTC). The two tables do not count as finished before that. Slots 8 and 10 of the lists over `CResourceWorld` have their names since C_RESWORLD_1.

## What changes in the code

- **The list classes** are those of the headers of C_PKLISTS_2: libpk/CResourceLists.h, CGridCursorList.h, CEmitterLists.h, CAmbientEmitterList.h, CAmbientSourceList.h, CAmbientTriggerLists.h, CLoadMessageList.h, and libpk/CIndexNodeLists.h and CBankRecordLists.h of C_PKLISTS_1.
- **`CSoundEmitter`** (0x00C37C90, 0x00C37DA0) writes its table 0x012B5370 with twelve slots, all of them rows of this kit. The slots are those of the shared interface `CSoundControl`.
- **`CResourceRegistry`** and **`CInstanceRegistry`** (0x00C2A8C0, 0x00C2A9B0, 0x00C2BD90, 0x00C2BE10) have their lists as members, from the new header libpk/CResourceRegistry.h.
- **`CGridCursor`** and **`CResourceWorld`** (0x00C37130, 0x00C372C0, 0x00C364A0, 0x00C36590): at HEAD the constructor and the destructor of one class had two different class names. Now each pair has one.
- **`CLoadLog`** (0x00C308F0, 0x00C30940) and `CRecordList<SSampleHeader>` (0x00C304F0, 0x00C30550) are the records of the bank loader.

## CCreateEntryVisitor

The table 0x012B528C holds 0x00C379F0 and 0x00C37F20. It is stored at one place only, 0x00C37BD8 in the constructor 0x00C37BD0, which `CSoundEmitter::CreateEntriesForSource` 0x00C37C40 calls. So all four rows of the class (0x00C37BD0, 0x00C379F0, 0x00C37F10, 0x00C37F20) hang on 0x00C37C40, whose file they are thin rows of. The file writes the table only through the constructor.

At HEAD 0x00C37BD0 (`CVtable_012b528c`) and 0x00C379F0 (`ForwardToMember_00c379f0`) had made-up names. No PDB and no SDK file has a name for them; the new ones are descriptive and have their lines.

## The constructors and destructors of the list classes

14 constructors and 14 destructors of the list classes go from strong to pick-any (HOME_CHANGE.tsv; on the MAY list by A's answer of 2026-12-25 18:41 UTC). They are inline functions of the shared headers. Fable.exe has them expanded in the constructor or destructor of the object that owns the list:

| Constructor | Class | Table | In Fable.exe |
|---|---|---|---|
| 0x00C2B8F0 | CGridCursorList | 0x012B4460 | expanded in 0x00C2A8C0; no caller |
| 0x00C2B990 | CResourceSoundList | 0x012B4268 | expanded in 0x00C2A8C0; no caller |
| 0x00C2B9E0 | CResourceKeyIndex | 0x012B42B0 | expanded in 0x00C2A8C0; no caller |
| 0x00C2BA30 | CResourceOwnerIndex | 0x012B42F8 | expanded in 0x00C2A8C0; no caller |
| 0x00C2C480 | CEmitterSourceIndex | 0x012B45E8 | expanded in 0x00C2BD90; no caller |
| 0x00C2C520 | CEmitterKeyIndex | 0x012B4510 | expanded in 0x00C2BD90; no caller |
| 0x00C30400 | CSampleHeaderList | 0x012B4B48 | expanded in 0x00C304F0; no caller |
| 0x00C30DD0 | CLoadMessageList | 0x012B4CC0 | expanded in 0x00C308F0; no caller |
| 0x00C36AB0 | CAllocationRegistry | 0x012B5180 | expanded in 0x00C364A0; no caller |
| 0x00C37720 | CResourceWorldList | 0x012B51F0 | expanded in 0x00C372C0; no caller |
| 0x00C38260 | CAmbientSourceList | 0x012B5328 | expanded in 0x00C37C90; no caller |
| 0x00C3AFF0 | CDriverIndexList | 0x012B5578 | expanded in 0x00C3ABF0; no caller |
| 0x00C45700 | CAmbientSoundList | 0x012B7CE8 | expanded in 0x00C44EB0; no caller |
| 0x00C47DB0 | CAmbientChannelList | 0x012B7FD0 | expanded in 0x00C47340; no caller |

| Destructor | Class | Table | Expanded in | Callers in Fable.exe (address of the call or jump) |
|---|---|---|---|---|
| 0x00C2B220 | CResourceSoundList | 0x012B4268 | 0x00C2A9B0 | the deleting destructor (0x00C2B643); unwind code 0x012135F0, 0x0121362B |
| 0x00C2B380 | CResourceKeyIndex | 0x012B42B0 | 0x00C2A9B0 | the deleting destructor (0x00C2B663); unwind code 0x01213603, 0x01213636 |
| 0x00C2B4E0 | CResourceOwnerIndex | 0x012B42F8 | 0x00C2A9B0 | the deleting destructor (0x00C2B683); nothing else |
| 0x00C2B940 | CGridCursorList | 0x012B4460 | 0x00C2A9B0 | the deleting destructor (0x00C2BA83); unwind code 0x012135DD, 0x01213620 |
| 0x00C2C170 | CEmitterKeyIndex | 0x012B4510 | 0x00C2BE10 | the deleting destructor (0x00C2C2D3); nothing else |
| 0x00C2C4D0 | CEmitterSourceIndex | 0x012B45E8 | 0x00C2BE10 | the deleting destructor (0x00C2C573); unwind code 0x01213831, 0x0121384E |
| 0x00C302B0 | CSampleHeaderList | 0x012B4B48 | 0x00C30550 | the deleting destructor (0x00C303A3); unwind code 0x01213E9B, 0x01213EB3 |
| 0x00C30E20 | CLoadMessageList | 0x012B4CC0 | 0x00C30940 | the deleting destructor (0x00C30E73); unwind code 0x01213FB7 |
| 0x00C36B00 | CAllocationRegistry | 0x012B5180 | 0x00C36590 | the deleting destructor (0x00C36B53); unwind code 0x0121447B, 0x01214490 |
| 0x00C37470 | CResourceWorldList | 0x012B51F0 | 0x00C37130 | the deleting destructor (0x00C376C3); unwind code 0x0121459F, 0x012145C4 |
| 0x00C382B0 | CAmbientSourceList | 0x012B5328 | 0x00C37DA0 | the deleting destructor (0x00C38303); unwind code 0x012146B2, 0x012146D2 |
| 0x00C3B040 | CDriverIndexList | 0x012B5578 | 0x00C3AC40 | the deleting destructor (0x00C3B093); unwind code 0x01214D85 |
| 0x00C45750 | CAmbientSoundList | 0x012B7CE8 | 0x00C44F80 | the deleting destructor (0x00C457C3); unwind code 0x0121538D, 0x012153C6 |
| 0x00C47E00 | CAmbientChannelList | 0x012B7FD0 | 0x00C473F0 | the deleting destructor (0x00C47E73); unwind code 0x01215691, 0x012156B1 |

That they are inline functions, and not functions of one source file, shows in their order. 0x00C222D0 (`CSoundEventSet`) uses ten list constructors, and the ten stand in Fable.exe in exactly the order in which it uses them, expanded or called alike: 0x00C25230, 0x00C252D0, 0x00C25370, 0x00C25410, 0x00C25460, 0x00C254B0, 0x00C25500, 0x00C25550, 0x00C255A0, 0x00C255F0. The constructors that 0x00C2A8C0 (four) and 0x00C2BD90 (two) use stand in the order of use as well. The destructors of seven of the ten classes stand 0xB20 bytes and more before their constructors. A source file that defines both one after the other does not give that: the compiler wrote them on demand, from inline bodies. The class names are descriptive, each with its line in rebuild/oracles/descriptive_names.tsv.


## The constructors and destructors of `CRecordList<T>`

2 homes, 0x00C304F0, 0x00C30550, go from strong to pick-any as well. `CRecordList<T>` is a class template with three item types. In Fable.exe the constructor of `CBankData` (0x00C2EED0) calls the three constructors 0x00C304F0, 0x00C305E0 and 0x00C306D0 one after the other (at 0x00C2EEED, 0x00C2EEFD, 0x00C2EF0A), and they stand in that order, each with its destructor directly behind it (0x00C30550, 0x00C30640, 0x00C30730). As members of a class template they are pick-any. The check of an unwind row takes the change of its parent only from HOME_CHANGE.tsv, so they have lines there; all six are on the MAY list (A, 2026-12-25). The other four were rows of C_PKTABLES_2, which has landed.

## Names

libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The template names come from C_PKLISTS_1 and C_PKLISTS_2, whose READMEs say what they rest on. No address has two names, and no name stands on two addresses.

Renamed functions of the kit:

- 0x00C15090 `CInstanceRegistry::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C150B0 `CResourceRegistry::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c150b0@T@@QAEPAXI@Z`)
- 0x00C2A8C0 `CResourceRegistry::CResourceRegistry` (at HEAD `??0CTCDPhysicalObstruction_00c2a8c0@@QAE@PAX0@Z`)
- 0x00C2A9B0 `CResourceRegistry::~CResourceRegistry` (at HEAD `??1CTCDPhysicalObstruction_00c2a9b0@@QAE@XZ`)
- 0x00C2ACD0 `PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2ACE0 `PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2ACF0 `PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::~PKCTRMultiKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2B170 `PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2B220 `CResourceSoundList::~CResourceSoundList` (at HEAD `??1CVtable_012b4268@@QAE@XZ`)
- 0x00C2B380 `CResourceKeyIndex::~CResourceKeyIndex` (at HEAD `??1CVtable_012b42b0@@QAE@XZ`)
- 0x00C2B4E0 `CResourceOwnerIndex::~CResourceOwnerIndex` (at HEAD `??1CVtable_012b42f8@@QAE@XZ`)
- 0x00C2B640 `CResourceSoundList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2B660 `CResourceKeyIndex::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2B680 `CResourceOwnerIndex::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2b680@T@@QAEPAXI@Z`)
- 0x00C2B810 `PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2b810@T@@QAEPAXI@Z`)
- 0x00C2B850 `PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2b850@T@@QAEPAXI@Z`)
- 0x00C2B890 `PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2b890@T@@QAEPAXI@Z`)
- 0x00C2B8D0 `PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2B8F0 `CGridCursorList::CGridCursorList` (at HEAD `??0CVtable_012b4460@@QAE@PAX@Z`)
- 0x00C2B940 `CGridCursorList::~CGridCursorList` (at HEAD `??1CVtable_012b4460@@QAE@XZ`)
- 0x00C2B990 `CResourceSoundList::CResourceSoundList` (at HEAD `??0CVtable_012b4268@@QAE@PAX@Z`)
- 0x00C2B9E0 `CResourceKeyIndex::CResourceKeyIndex` (at HEAD `??0CVtable_012b42b0@@QAE@PAX@Z`)
- 0x00C2BA30 `CResourceOwnerIndex::CResourceOwnerIndex` (at HEAD `??0CVtable_012b42f8@@QAE@PAX@Z`)
- 0x00C2BA80 `CGridCursorList::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2ba80@T@@QAEPAXI@Z`)
- 0x00C2BAF0 `CInstanceRegistry::DestroyInstance` (at HEAD `?DestroyInstance@CInstanceRegistry@@QAEXPAUCInstance@@@Z`)
- 0x00C2BD90 `CInstanceRegistry::CInstanceRegistry` (at HEAD `??0CTCDiceGame_00c2bd90@@QAE@PAX@Z`)
- 0x00C2BE10 `CInstanceRegistry::~CInstanceRegistry` (at HEAD `??1CLineCountedMemoryDataOutputStream_00c2be10@@QAE@XZ`)
- 0x00C2BFA0 `PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2C0C0 `PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::~PKCTRMultiKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2C170 `CEmitterKeyIndex::~CEmitterKeyIndex` (at HEAD `??1CVtable_012b4510@@QAE@XZ`)
- 0x00C2C2D0 `CEmitterKeyIndex::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2c2d0@T@@QAEPAXI@Z`)
- 0x00C2C420 `PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2c420@T@@QAEPAXI@Z`)
- 0x00C2C460 `PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2C480 `CEmitterSourceIndex::CEmitterSourceIndex` (at HEAD `??0CVtable_012b45e8@@QAE@PAX@Z`)
- 0x00C2C4D0 `CEmitterSourceIndex::~CEmitterSourceIndex` (at HEAD `??1CVtable_012b45e8@@QAE@XZ`)
- 0x00C2C520 `CEmitterKeyIndex::CEmitterKeyIndex` (at HEAD `??0CVtable_012b4510@@QAE@PAX@Z`)
- 0x00C2C570 `CEmitterSourceIndex::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2F970 `PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2FFF0 `PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2fff0@T@@QAEPAXI@Z`)
- 0x00C302B0 `CSampleHeaderList::~CSampleHeaderList` (at HEAD `??1CVtable_012b4b48@@QAE@XZ`)
- 0x00C303A0 `CSampleHeaderList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C30400 `CSampleHeaderList::CSampleHeaderList` (at HEAD `??0CVtable_012b4b48@@QAE@PAX@Z`)
- 0x00C304F0 `CRecordList<SSampleHeader>::CRecordList` (at HEAD `??0CTypedContainer_00c304f0@@QAE@XZ`)
- 0x00C30550 `CRecordList<SSampleHeader>::~CRecordList` (at HEAD `??1CTypedContainer_00c30550@@QAE@XZ`)
- 0x00C308F0 `CLoadLog::CLoadLog` (at HEAD `??0CThingGraphicByPassFlagState@@QAE@XZ`)
- 0x00C30940 `CLoadLog::~CLoadLog` (at HEAD `??1CTypedContainer_00c30940@@QAE@XZ`)
- 0x00C30BD0 `PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::~PKCTRMultiKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C30DB0 `PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C30DD0 `CLoadMessageList::CLoadMessageList` (at HEAD `??0CVtable_012b4cc0@@QAE@PAX@Z`)
- 0x00C30E20 `CLoadMessageList::~CLoadMessageList` (at HEAD `??1CVtable_012b4cc0@@QAE@XZ`)
- 0x00C30E70 `CLoadMessageList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C364A0 `CResourceWorld::CResourceWorld` (at HEAD `??0CResourceMapOwner_00c364a0@@QAE@PAUCOwner_00c364a0@@JJJMJJ@Z`)
- 0x00C36590 `CResourceWorld::~CResourceWorld` (at HEAD `??1CResourceMapOwner_00c36590@@QAE@XZ`)
- 0x00C368B0 `PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C36A90 `PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C36AB0 `CAllocationRegistry::CAllocationRegistry` (at HEAD `??0CVtable_012b5180@@QAE@PAX@Z`)
- 0x00C36B00 `CAllocationRegistry::~CAllocationRegistry` (at HEAD `??1CVtable_012b5180@@QAE@XZ`)
- 0x00C36B50 `CAllocationRegistry::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C37130 `CGridCursor::~CGridCursor` (at HEAD `??1CResourceMap_00c37130@@QAE@XZ`)
- 0x00C372C0 `CGridCursor::CGridCursor` (at HEAD `??0CResourceMap_00c372c0@@QAE@PAUCOwner_00c372c0@@PAX@Z`)
- 0x00C37460 `PKCTRUnkeyedList<CResourceWorld>::~PKCTRUnkeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C37470 `CResourceWorldList::~CResourceWorldList` (at HEAD `??1CVtable_012b51f0@@QAE@XZ`)
- 0x00C376C0 `CResourceWorldList::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c376c0@T@@QAEPAXI@Z`)
- 0x00C37700 `PKCTRUnkeyedList<CResourceWorld>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C37720 `CResourceWorldList::CResourceWorldList` (at HEAD `??0CVtable_012b51f0@@QAE@PAX@Z`)
- 0x00C37980 `CSoundEmitter::GetPositionFlag` (at HEAD `?Get@T@@QAEDH@Z`)
- 0x00C37990 `CSoundEmitter::CreateEntry` (at HEAD `?CreateEntry@CEntryHost_00c37990@@QAEXPAX@Z`)
- 0x00C379F0 `CCreateEntryVisitor::Visit` (at HEAD `?ForwardToMember_00c379f0@T@@QAEXXZ`)
- 0x00C37A00 `CSoundEmitter::EventStop` (at HEAD `?ReleaseA@CSoundEmitter@@UAEXJ@Z`)
- 0x00C37A10 `CSoundEmitter::SetUserGain` (at HEAD `?SetScalar@CSoundEmitter@@UAEXJM@Z`)
- 0x00C37A20 `CSoundEmitter::SetUserPitch` (at HEAD `?DoNothing_00c37a20@T@@QAEXHH@Z`)
- 0x00C37A30 `CSoundEmitter::EventRelease` (at HEAD `?ReleaseB@CSoundEmitter@@UAEXJ@Z`)
- 0x00C37A40 `CSoundEmitter::Set3DPosition` (at HEAD `?SetPosition@CSoundEmitter@@UAEXJABUSEmitterPosition@@@Z`)
- 0x00C37A70 `CSoundEmitter::SetPositionParameters` (at HEAD `?Hook@T@@QAEXHHH@Z`)
- 0x00C37A80 `CSoundEmitter::ApplyPan` (at HEAD `?DoNothing_00c37a80@T@@QAEXHH@Z`)
- 0x00C37A90 `CSoundEmitter::GetPosition` (at HEAD `?GetDefaultResponse@CSoundEmitter@@UAEMPAXPAH@Z`)
- 0x00C37AB0 `CSoundEmitter::QueryPlaying` (at HEAD `?ReturnTrue_00c37ab0@T@@QAE_NH@Z`)
- 0x00C37AC0 `CSoundEmitter::GetPlaybackKind` (at HEAD `?ReturnConstant_00c37ac0@T@@QAEHH@Z`)
- 0x00C37BD0 `CCreateEntryVisitor::CCreateEntryVisitor` (at HEAD `??0CVtable_012b528c@@QAE@PAX@Z`)
- 0x00C37C40 `CSoundEmitter::CreateEntriesForSource` (at HEAD `?CreateEntriesForSource@CSoundEmitter_00c37c40@@QAEXXZ`)
- 0x00C37C90 `CSoundEmitter::CSoundEmitter` (at HEAD `??0COpinionState_00c37c90@@QAE@PAUCOwner_00c37c90@@PAX111PBUSBounds_00c37c90@@_N3@Z`)
- 0x00C37DA0 `CSoundEmitter::~CSoundEmitter` (at HEAD `??1CTCActivationTrigger_00c37da0@@QAE@XZ`)
- 0x00C37F10 `CCreateEntryVisitor::~CCreateEntryVisitor` (at HEAD `??1T@@QAE@XZ`)
- 0x00C37F20 `CCreateEntryVisitor::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C38060 `PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C38240 `PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C38260 `CAmbientSourceList::CAmbientSourceList` (at HEAD `??0CVtable_012b5328@@QAE@PAX@Z`)
- 0x00C382B0 `CAmbientSourceList::~CAmbientSourceList` (at HEAD `??1CVtable_012b5328@@QAE@XZ`)
- 0x00C38300 `CAmbientSourceList::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c38300@T@@QAEPAXI@Z`)
- 0x00C38320 `CSoundEmitter::GetIndexSlot` (at HEAD `?GetMemberAddress_00c38320@T@@QAEPAUSub@@XZ`)
- 0x00C38330 `CEmitterKey::CEmitterKey` (at HEAD `?StoreMembersReturnThis_00c38330@T@@QAEPAU1@HH@Z`)
- 0x00C38350 `CEmitterKey::~CEmitterKey` (at HEAD `?M@C00c38350@@QAEXXZ`)
- 0x00C3ABF0 `CDriverIndexMap::CDriverIndexMap` (at HEAD `??0CSubPrimitiveList_00c3abf0@@QAE@XZ`)
- 0x00C3AC40 `CDriverIndexMap::~CDriverIndexMap` (at HEAD `??1CTypedContainer_00c3ac40@@QAE@XZ`)
- 0x00C3ADE0 `PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C3AFD0 `PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C3AFF0 `CDriverIndexList::CDriverIndexList` (at HEAD `??0CVtable_012b5578@@QAE@PAX@Z`)
- 0x00C3B040 `CDriverIndexList::~CDriverIndexList` (at HEAD `??1CVtable_012b5578@@QAE@XZ`)
- 0x00C3B090 `CDriverIndexList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C452C0 `PKCTRUnkeyedList<CSoundResource>::~PKCTRUnkeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C45640 `PKCTRUnkeyedList<CSoundResource>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C45700 `CAmbientSoundList::CAmbientSoundList` (at HEAD `??0CVtable_012b7ce8@@QAE@PAX@Z`)
- 0x00C45750 `CAmbientSoundList::~CAmbientSoundList` (at HEAD `??1CVtable_012b7ce8@@QAE@XZ`)
- 0x00C457C0 `CAmbientSoundList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C478D0 `PKCTRUnkeyedList<CAmbientChannel>::~PKCTRUnkeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C47CF0 `PKCTRUnkeyedList<CAmbientChannel>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C47DB0 `CAmbientChannelList::CAmbientChannelList` (at HEAD `??0CVtable_012b7fd0@@QAE@PAX@Z`)
- 0x00C47E00 `CAmbientChannelList::~CAmbientChannelList` (at HEAD `??1CVtable_012b7fd0@@QAE@XZ`)
- 0x00C47E70 `CAmbientChannelList::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c47e70@T@@QAEPAXI@Z`)

## Headers

New: libpk/CLoadLog.h and libpk/CResourceRegistry.h. libpk/CAmbientSource.h gets one opt-in, FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME, off by default: the constructor, the destructor and the two lists of an ambient source. 0x00C37990, which builds one, had local classes for it and for the emitter; it stands on the shared headers now. The constructor 0x00C47340 gets this name as a function in C_PKLISTS_3, which was to bring the switch and uses it from here. The kit uses the headers of C_PKLISTS_1 and C_PKLISTS_2; both have landed.

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Compiler flags

46 rows get new flags in the catalog (CATALOG_EDITS.tsv; before: no /EHsc): 0x00C2ACD0, 0x00C2ACE0, 0x00C2ACF0, 0x00C2B170, 0x00C2B640, 0x00C2B660, 0x00C2B680, 0x00C2B810, 0x00C2B850, 0x00C2B890, 0x00C2B8D0, 0x00C2BA80, 0x00C2BFA0, 0x00C2C0C0, 0x00C2C2D0, 0x00C2C420, 0x00C2C460, 0x00C2C570, 0x00C2F970, 0x00C2FFF0, 0x00C303A0, 0x00C30BD0, 0x00C30DB0, 0x00C30E70, 0x00C368B0, 0x00C36A90, 0x00C36B50, 0x00C37460, 0x00C376C0, 0x00C37700, 0x00C379F0, 0x00C37BD0, 0x00C37F10, 0x00C37F20, 0x00C38060, 0x00C38240, 0x00C38300, 0x00C3ADE0, 0x00C3AFD0, 0x00C3B090, 0x00C452C0, 0x00C45640, 0x00C457C0, 0x00C478D0, 0x00C47CF0, 0x00C47E70.

All of them are thin rows of a file that has the flag at HEAD, and they get the flags of that file.

- Fourteen destructors of the base templates and `~CCreateEntryVisitor` 0x00C37F10 are called by the unwind code of their file, and 0x00C379F0 and 0x00C37BD0 belong to the visitor (see above).
- The deleting destructors of the list classes stand in slot 4 of the table that the file stores, 0x00C37F20 in slot 1 of 0x012B528C.
- Fourteen deleting destructors belong to the base templates: 0x00C2B810 0x00C2B850 0x00C2B890 0x00C2B8D0 0x00C2C420 0x00C2C460 0x00C2FFF0 0x00C30DB0 0x00C36A90 0x00C37700 0x00C38240 0x00C3AFD0 0x00C45640 0x00C47CF0. No function of these files stores the tables of the base templates in Fable.exe. This is the weakest tie, and it is enough because no byte changes: the object of the file writes each of the fourteen by itself, and each is equal to Fable.exe.

0x00C452C0, 0x00C45640 and 0x00C457C0 stood on the list of an editor of account A (ED1); A gave them to account C.

The own function of each of these rows is byte-equal to Fable.exe with the flag, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

OPEN_CALLERS.tsv names the landed callers that bind another name for a function of this kit. All of them bound that name at HEAD. They are rows of C_EVENT_LISTS_1, C_ATMOS_1, C_BANK_CLASS_1 and C_PKLISTS_3, or unwind rows of them, and those kits rebuild them. Two callers bound the name that a function had at HEAD, 0x00C2BAB0 and 0x00C2BC10; they are rows of this kit and call the new names.

- 0x00C14E40 (C_ATMOS_1): 0x00C2A8C0, 0x00C2BD90
- 0x00C14F90 (C_ATMOS_1): 0x00C2A9B0, 0x00C2BE10
- 0x00C2A5C0 (C_ATMOS_1): 0x00C36590, 0x00C37130
- 0x00C2AA70 (C_ATMOS_1): 0x00C36590
- 0x00C2AA90 (C_ATMOS_1): 0x00C37130
- 0x00C2BEA0 (C_ATMOS_1): 0x00C37DA0
- 0x00C172F0 (C_BANK_CLASS_1): 0x00C30940
- 0x00C17640 (C_BANK_CLASS_1): 0x00C30940
- 0x01211E30 (C_BANK_CLASS_1): 0x00C30940
- 0x01211E82 (C_BANK_CLASS_1): 0x00C30940
- 0x00C2A490 (C_EVENT_LISTS_1): 0x00C364A0, 0x00C372C0
- 0x00C2BB10 (C_EVENT_LISTS_1): 0x00C2BAF0, 0x00C37C90, 0x00C38330, 0x00C38350
- 0x012137D0 (C_EVENT_LISTS_1): 0x00C38350
- 0x0121537F (C_PKLISTS_3): 0x00C452C0
- 0x01215387 (C_PKLISTS_3): 0x00C45750
- 0x012153C0 (C_PKLISTS_3): 0x00C45750
- 0x012153D9 (C_PKLISTS_3): 0x00C452C0
- 0x01215683 (C_PKLISTS_3): 0x00C478D0
- 0x0121568B (C_PKLISTS_3): 0x00C47E00
- 0x012156AB (C_PKLISTS_3): 0x00C47E00
- 0x012156B6 (C_PKLISTS_3): 0x00C478D0

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C2B170, 0x00C2B810, 0x00C2B940, 0x00C2BA80 of 0x00C2B8F0
- 0x00C2ACD0, 0x00C2B220, 0x00C2B640, 0x00C2B850 of 0x00C2B990
- 0x00C2ACE0, 0x00C2B380, 0x00C2B660, 0x00C2B890 of 0x00C2B9E0
- 0x00C2ACF0, 0x00C2B4E0, 0x00C2B680, 0x00C2B8D0 of 0x00C2BA30
- 0x00C2C0C0, 0x00C2C420, 0x00C2C4D0, 0x00C2C570 of 0x00C2C480
- 0x00C2BFA0, 0x00C2C170, 0x00C2C2D0, 0x00C2C460 of 0x00C2C520
- 0x00C2F970, 0x00C2FFF0, 0x00C302B0, 0x00C303A0 of 0x00C30400
- 0x00C30BD0, 0x00C30DB0, 0x00C30E20, 0x00C30E70 of 0x00C30DD0
- 0x00C368B0, 0x00C36A90, 0x00C36B00, 0x00C36B50 of 0x00C36AB0
- 0x00C37460, 0x00C37470, 0x00C376C0, 0x00C37700 of 0x00C37720
- 0x00C379F0, 0x00C37BD0, 0x00C37F10, 0x00C37F20 of 0x00C37C40
- 0x00C38060, 0x00C38240, 0x00C382B0, 0x00C38300 of 0x00C38260
- 0x00C3ADE0, 0x00C3AFD0, 0x00C3B040, 0x00C3B090 of 0x00C3AFF0
- 0x00C452C0, 0x00C45640, 0x00C45750, 0x00C457C0 of 0x00C45700
- 0x00C478D0, 0x00C47CF0, 0x00C47E00, 0x00C47E70 of 0x00C47DB0

## Unwind code: LEAFEQ_SITE.tsv

LEAFEQ_SITE.tsv has 50 lines for 22 unwind rows of 6 functions. At HEAD each of these functions calls several different destructors in its unwind code by one made-up name. Fable.exe calls a different one at each place. A rename has one new name per old name, so the file names each place, and the gate (leafeq_site.py) reads the target of each one in Fable.exe. The unwind rows of one function all hold its whole unwind block, therefore the same places come once per row: the 50 lines are 14 places. The lines were written by a script from the jump targets in Fable.exe. The tables below show the unwind code of each function in the order of Fable.exe, with every jump of its unwind rows; the target can be read at the address of the jump. "No" in the last column: the rename itself gives the name there, or the function called has another old name.

**0x00C2A8C0, CResourceRegistry::CResourceRegistry.** Name at HEAD: `??1CRoot_00c2a8c0@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x012135D2 | 0x00C2B170 | `PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::~PKCTRKeyedList` | yes |
| 2 | 0x012135DD | 0x00C2B940 | `CGridCursorList::~CGridCursorList` | no |
| 3 | 0x012135E5 | 0x00C2ACD0 | `PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::~PKCTRKeyedList` | yes |
| 4 | 0x012135F0 | 0x00C2B220 | `CResourceSoundList::~CResourceSoundList` | no |
| 5 | 0x012135F8 | 0x00C2ACE0 | `PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::~PKCTRKeyedList` | yes |
| 6 | 0x01213603 | 0x00C2B380 | `CResourceKeyIndex::~CResourceKeyIndex` | no |
| 7 | 0x0121360B | 0x00C2ACF0 | `PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::~PKCTRMultiKeyedList` | yes |
| | the unwind rows, each with its number of lines | 0x012135CF: 3, 0x012135D7: 3, 0x012135E2: 3, 0x012135EA: 3, 0x012135F5: 3, 0x012135FD: 3, 0x01213608: 3 | | |

**0x00C2A9B0, CResourceRegistry::~CResourceRegistry.** Name at HEAD: `??1CRoot_00c2a9b0@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01213620 | 0x00C2B940 | `CGridCursorList::~CGridCursorList` | no |
| 2 | 0x0121362B | 0x00C2B220 | `CResourceSoundList::~CResourceSoundList` | no |
| 3 | 0x01213636 | 0x00C2B380 | `CResourceKeyIndex::~CResourceKeyIndex` | no |
| 4 | 0x0121363E | 0x00C2ACF0 | `PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::~PKCTRMultiKeyedList` | yes |
| 5 | 0x01213646 | 0x00C2ACE0 | `PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::~PKCTRKeyedList` | yes |
| 6 | 0x0121364E | 0x00C2ACD0 | `PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::~PKCTRKeyedList` | yes |
| 7 | 0x01213656 | 0x00C2B170 | `PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::~PKCTRKeyedList` | yes |
| | the unwind rows, each with its number of lines | 0x0121361A: 3, 0x01213625: 3, 0x01213630: 3, 0x0121363B: 3, 0x01213643: 3, 0x0121364B: 3, 0x01213653: 3 | | |

**0x00C2BD90, CInstanceRegistry::CInstanceRegistry.** Name at HEAD: `??1CRoot_00c2bd90@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01213826 | 0x00C2C0C0 | `PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::~PKCTRMultiKeyedList` | yes |
| 2 | 0x01213831 | 0x00C2C4D0 | `CEmitterSourceIndex::~CEmitterSourceIndex` | no |
| 3 | 0x01213839 | 0x00C2BFA0 | `PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::~PKCTRKeyedList` | yes |
| | the unwind rows, each with its number of lines | 0x01213823: 1, 0x0121382B: 1, 0x01213836: 1 | | |

**0x00C2BE10, CInstanceRegistry::~CInstanceRegistry.** Name at HEAD: `??1CContainerBase_00c2be10@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x0121384E | 0x00C2C4D0 | `CEmitterSourceIndex::~CEmitterSourceIndex` | no |
| 2 | 0x01213856 | 0x00C2BFA0 | `PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::~PKCTRKeyedList` | yes |
| 3 | 0x0121385E | 0x00C2C0C0 | `PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::~PKCTRMultiKeyedList` | yes |
| | the unwind rows, each with its number of lines | 0x01213848: 1, 0x01213853: 1, 0x0121385B: 1 | | |

**0x00C30940, CLoadLog::~CLoadLog.** Name at HEAD: `??1CContainerBase_00c30940@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01213FB7 | 0x00C30E20 | `CLoadMessageList::~CLoadMessageList` | no |
| 2 | 0x01213FBF | 0x00C30BD0 | `PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::~PKCTRMultiKeyedList` | yes |
| | the unwind rows, each with its number of lines | 0x01213FB4: 1 | | |

**0x00C3AC40, CDriverIndexMap::~CDriverIndexMap.** Name at HEAD: `??1CContainerBase_00c3ac40@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01214D85 | 0x00C3B040 | `CDriverIndexList::~CDriverIndexList` | no |
| 2 | 0x01214D8D | 0x00C3ADE0 | `PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::~PKCTRKeyedList` | yes |
| | the unwind rows, each with its number of lines | 0x01214D82: 1 | | |

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** 164 objects of the kit hold class tables. Every length and the function in every slot agree with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). 20 of the tables had no line in rebuild/oracles/reloc_bindings.tsv and libpk has no RTTI, so the gate cannot check them by itself: TABLE_CHANGES.tsv adds the 20 lines, and VT_ACCEPT.tsv has a record for each of the 127 rows that hold one of them, with every slot read (logs/vtnortti_*.txt). The only slot with another name is slot 4 of 0x012B4190 and 0x012B41D0, as said above. Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home. The objects that write the tables 0x012B4190 and 0x012B41D0 also hold a copy of the deleting destructor in slot 4 (30 bytes, as in Fable.exe). Its home has that name only after C_LISTDEL_1.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 75 homes, 0x00C15090, 0x00C150B0, 0x00C2ACD0, 0x00C2ACE0, 0x00C2ACF0, 0x00C2B170, 0x00C2B220, 0x00C2B380, 0x00C2B4E0, 0x00C2B640, 0x00C2B660, 0x00C2B680, 0x00C2B810, 0x00C2B850, 0x00C2B890, 0x00C2B8D0, 0x00C2B8F0, 0x00C2B940, 0x00C2B990, 0x00C2B9E0, 0x00C2BA30, 0x00C2BA80, 0x00C2BFA0, 0x00C2C0C0, 0x00C2C170, 0x00C2C2D0, 0x00C2C420, 0x00C2C460, 0x00C2C480, 0x00C2C4D0, 0x00C2C520, 0x00C2C570, 0x00C2F970, 0x00C2FFF0, 0x00C302B0, 0x00C303A0, 0x00C30400, 0x00C304F0, 0x00C30550, 0x00C30BD0, 0x00C30DB0, 0x00C30DD0, 0x00C30E20, 0x00C30E70, 0x00C368B0, 0x00C36A90, 0x00C36AB0, 0x00C36B00, 0x00C36B50, 0x00C37460, 0x00C37470, 0x00C376C0, 0x00C37700, 0x00C37720, 0x00C37F20, 0x00C38060, 0x00C38240, 0x00C38260, 0x00C382B0, 0x00C38300, 0x00C3ADE0, 0x00C3AFD0, 0x00C3AFF0, 0x00C3B040, 0x00C3B090, 0x00C452C0, 0x00C45640, 0x00C45700, 0x00C45750, 0x00C457C0, 0x00C478D0, 0x00C47CF0, 0x00C47DB0, 0x00C47E00, 0x00C47E70, go from strong to pick-any. 31 of them are deleting destructors (0x00C15090 0x00C150B0 0x00C2B640 0x00C2B660 0x00C2B680 0x00C2B810 0x00C2B850 0x00C2B890 0x00C2B8D0 0x00C2BA80 0x00C2C2D0 0x00C2C420 0x00C2C460 0x00C2C570 0x00C2FFF0 0x00C303A0 0x00C30DB0 0x00C30E70 0x00C36A90 0x00C36B50 0x00C376C0 0x00C37700 0x00C37F20 0x00C38240 0x00C38300 0x00C3AFD0 0x00C3B090 0x00C45640 0x00C457C0 0x00C47CF0 0x00C47E70), which VC7.1 always makes pick-any. 14 are members of class templates (0x00C2ACD0 0x00C2ACE0 0x00C2ACF0 0x00C2B170 0x00C2BFA0 0x00C2C0C0 0x00C2F970 0x00C30BD0 0x00C368B0 0x00C37460 0x00C38060 0x00C3ADE0 0x00C452C0 0x00C478D0): the language rule makes them pick-any. 30 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00C2B220 0x00C2B380 0x00C2B4E0 0x00C2B8F0 0x00C2B940 0x00C2B990 0x00C2B9E0 0x00C2BA30 0x00C2C170 0x00C2C480 0x00C2C4D0 0x00C2C520 0x00C302B0 0x00C30400 0x00C304F0 0x00C30550 0x00C30DD0 0x00C30E20 0x00C36AB0 0x00C36B00 0x00C37470 0x00C37720 0x00C38260 0x00C382B0 0x00C3AFF0 0x00C3B040 0x00C45700 0x00C45750 0x00C47DB0 0x00C47E00). The 32 unwind rows of such a home change with it: 0x012136D0 0x012136F0 0x01213710 0x01213730 0x01213750 0x01213770 0x01213790 0x012137B0 0x01213890 0x012138B0 0x012138D0 0x012138F0 0x01213DD0 0x01213E30 0x01213E90 0x01213E98 0x01213EB0 0x01213EB8 0x01213FF0 0x01214010 0x012144D0 0x012144F0 0x012145E0 0x01214640 0x01214710 0x01214730 0x01214D30 0x01214D50 0x012154A0 0x012154C0 0x01215790 0x012157B0. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** All 185 rows have their test and pass it with the text of the kit (kit_tests.log). The tests of 0x00C37A10 and 0x00C37A90 link the object of the row; the kit rewrites both on the shared class, with the same checks, and each now also checks that nothing else in the object is written. The other 183 are unchanged: they print a line or check a model of their own and do not link the row.
- **Rows that include the headers or a changed source (--headers).** 21 landed rows outside the changes include the one changed header. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 185 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 202 addresses that got a name: 105 end as agree_descriptive, 59 end as agree_unverified, 38 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): 54 lines, one cause. The two deleting destructors in slot 4 of 0x012B4190 and 0x012B41D0 call `~PKCTRList<CSoundResource>` (22 lines) and `~PKCTRList<CResourceWorld>` (32 lines). Their homes 0x00C2ACA0 and 0x00C2ACB0 have a stand-in name at HEAD; C_LISTDEL_1 gives them these names.

**Signature check** (pdb_sig_check.py): no difference.

**LEFT.tsv.** No line: all 185 rows proved.

**Open work.** 0x00C26670 keeps its landed name with the made-up class `T`. At HEAD 0x00C37980 had the same name; it gets its own here, so the name stands on one address now. The table job for the class name `T` renames 0x00C26670.

Three rows call a function by a name that its own row gets in a later kit; at HEAD they called it by another stand-in:

- 0x00C30550 calls 0x00C3B840 as `SSampleHeader::~SSampleHeader`; its row gets the name in C_BANKREC_1.
- 0x00C37990 calls 0x00C47340 as `CAmbientSource::CAmbientSource`; its row gets the name in C_PKLISTS_3.
- 0x00C37DA0 calls 0x00C37B90 as `CSoundEmitter::DestroyEntry`; its row gets the name in C_PKLISTS_3, together with its other caller 0x00C2BAD0 and with the destructor 0x00C473F0 that it calls. 0x00C37B90 and 0x00C473F0 have one name each at HEAD, which their callers use, so they change in one kit.

The test of 0x00C37990 is a model of the function, as at HEAD.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 35bcb62469; stage sha f9fb86da06a2c6470ef5c60b2c3bef6b938920d2.

## Landing

- Queue subject: land: the lists of the atmosphere system and the sound emitter write whole class tables, 185 rows
- Body: 185 rows, 111 of them edited. The typed lists of the atmosphere system, the load log and the sound emitter of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive, since the library has no PDB. 46 rows get the /EHsc flag of the file they stand in.
