# C_PKTABLES_2: the lists, the event pool and the memory stream of the audio library write whole class tables

Account C link-first kit, 239 rows. 97 are edited. 114 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. 28 of the rows (0x00C20720 0x00C20750 0x00C207A0 0x00C207C0 0x00C207F0 0x00C20810 0x00C20BE0 0x00C20CB0 0x00C20DF0 0x00C20EE0 0x00C20EF0 0x00C20F20 0x00C20F40 0x00C20F60 0x00C20FD0 0x00C20FE0 0x00C20FF0 0x00C21000 0x00C21010 0x00C212F0 0x00C21310 0x00C21330 0x00C21360 0x00C216D0 0x00C21700 0x00C21750 0x00C21A20 0x00C21A50) are not edited: they include a file that is.

## Why

The audio library (libpk) has a family of typed lists. Each list class derives from `PKCTRKeyedList`, `PKCTRMultiKeyedList` or `PKCTRUnkeyedList`, these from `PKCTRList`, and that from `CTypedListBase`. At HEAD the constructors and destructors of the list classes were landed on small local classes: the class table had one slot, or twelve, in place of 17 or 18, and the class and the table had made-up names such as `CVtable_012b3860`. C_PKLISTS_1 has landed the names of the functions in the slots and the shared headers of the list classes. This kit puts the constructors, destructors and deleting destructors on those classes, so VC7.1 writes the tables itself.

The root table 0x012B1AB0 (`CTypedListBase`) is stored by every list destructor: the store is what is left of the base destructors, which are inline and empty.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CTypedListBase` | 0x012B1AB0 | 5 | 1 | 5 | 0x00C22520 0x00C227D0 0x00C227E0 0x00C227F0 0x00C22EB0 0x00C22EC0 0x00C22ED0 0x00C22EE0 0x00C22EF0 0x00C23120 0x00C23280 0x00C24310 0x00C243C0 0x00C24470 0x00C24520 0x00C24680 0x00C247E0 0x00C249E0 0x00C25280 0x00C25320 0x00C253C0 0x00C2FBC0 0x00C2FE10 0x00C30300 0x00C30350 0x00C30640 0x00C30730 0x00C3B1D0 0x00C3B370 0x00C3B5D0 |
| `CIdleBufferList` | 0x012B3860 | 18 | 1 | 18 | 0x00C222D0 0x00C22520 0x00C22EF0 0x00C25550 |
| `CBusyBufferList` | 0x012B38A8 | 18 | 1 | 18 | 0x00C222D0 0x00C22520 0x00C23120 0x00C255A0 |
| `CLoadingBufferList` | 0x012B38F0 | 17 | 1 | 17 | 0x00C222D0 0x00C22520 0x00C23280 0x00C255F0 |
| `PKCFrallocStatic<CSoundEvent>` | 0x012B3A94 | 12 | not on the list | 12 | 0x00C239B0 0x00C23BA0 |
| `CEventPriorityList` | 0x012B3AC8 | 18 | 1 | 18 | 0x00C22520 0x00C24520 0x00C25410 |
| `CListeningEventList` | 0x012B3B10 | 18 | 1 | 18 | 0x00C22520 0x00C24680 0x00C25460 |
| `CPlaybackPriorityList` | 0x012B3B58 | 18 | 1 | 18 | 0x00C22520 0x00C247E0 0x00C254B0 |
| `CCachedBufferList` | 0x012B3BA8 | 18 | 1 | 18 | 0x00C222D0 0x00C22520 0x00C249E0 0x00C25500 |
| `CPooledResourceList` | 0x012B3EC8 | 18 | 1 | 18 | 0x00C222D0 0x00C22520 0x00C25230 0x00C25280 |
| `CSoundControlList` | 0x012B3F10 | 18 | 1 | 18 | 0x00C22520 0x00C252D0 0x00C25320 |
| `CEventSampleList` | 0x012B3F58 | 18 | 1 | 18 | 0x00C22520 0x00C25370 0x00C253C0 |
| `CDriverRecordList` | 0x012B4B90 | 18 | 12 | 18 | 0x00C30300 0x00C30450 0x00C305E0 0x00C30640 |
| `CEventRecordList` | 0x012B4BD8 | 18 | 12 | 18 | 0x00C30350 0x00C304A0 0x00C306D0 0x00C30730 |
| `IDataStream` | 0x012B4E00 | 2 | 1 | 2 | 0x00C31E80 0x00C31E90 |
| `CSampleIndexList` | 0x012B5650 | 18 | 12 | 18 | 0x00C3B180 0x00C3B1D0 0x00C3B580 0x00C3B5D0 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CTypedListBase` 0x012B1AB0: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00C09890
- `CIdleBufferList` 0x012B3860: 0 0x00C230A0, 1 0x00C230C0, 2 0x00C230E0, 3 0x00C23100, 4 0x00C234D0, 5 0x00C22F40, 6 0x00C22F50, 7 0x00C22F60, 8 0x00C22F80, 9 0x00C22FA0, 10 0x00C24B40, 11 0x00C22FC0, 12 0x00C22FD0, 13 0x00C22FE0, 14 0x00C22FF0, 15 0x00C23000, 16 0x00C23010, 17 0x00C23080
- `CBusyBufferList` 0x012B38A8: 0 0x00C23200, 1 0x00C23220, 2 0x00C23240, 3 0x00C23260, 4 0x00C234F0, 5 0x00C22F40, 6 0x00C22F50, 7 0x00C22F60, 8 0x00C22F80, 9 0x00C22FA0, 10 0x00C24B40, 11 0x00C22FC0, 12 0x00C22FD0, 13 0x00C22FE0, 14 0x00C22FF0, 15 0x00C23000, 16 0x00C23170, 17 0x00C231E0
- `CLoadingBufferList` 0x012B38F0: 0 0x00C23340, 1 0x00C23360, 2 0x00C23370, 3 0x00C23420, 4 0x00C23510, 5 0x00C22F40, 6 0x00C22F50, 7 0x00C22F60, 8 0x00C22F80, 9 0x00C22FA0, 10 0x00C24B40, 11 0x00C22FC0, 12 0x00C22FD0, 13 0x00C22FE0, 14 0x00C22FF0, 15 0x00C23000, 16 0x00C232D0
- `PKCFrallocStatic<CSoundEvent>` 0x012B3A94: 0 0x00C22840, 1 0x00C23BE0, 2 0x00C22A40, 3 0x00C24020, 4 0x00C22B40, 5 0x00C24280, 6 0x00C24380, 7 0x00C243A0, 8 0x00C24430, 9 0x00C24450, 10 0x00C244E0, 11 0x00C24500
- `CEventPriorityList` 0x012B3AC8: 0 0x00C24600, 1 0x00C24620, 2 0x00C24640, 3 0x00C24660, 4 0x00C24BE0, 5 0x00C23770, 6 0x00C23780, 7 0x00C23790, 8 0x00C237B0, 9 0x00C237D0, 10 0x00C24480, 11 0x00C237F0, 12 0x00C23800, 13 0x00C23810, 14 0x00C23820, 15 0x00C23830, 16 0x00C24570, 17 0x00C245E0
- `CListeningEventList` 0x012B3B10: 0 0x00C24760, 1 0x00C24780, 2 0x00C247A0, 3 0x00C247C0, 4 0x00C24C00, 5 0x00C23770, 6 0x00C23780, 7 0x00C23790, 8 0x00C237B0, 9 0x00C237D0, 10 0x00C24480, 11 0x00C237F0, 12 0x00C23800, 13 0x00C23810, 14 0x00C23820, 15 0x00C23830, 16 0x00C246D0, 17 0x00C24740
- `CPlaybackPriorityList` 0x012B3B58: 0 0x00C248C0, 1 0x00C248E0, 2 0x00C24900, 3 0x00C24920, 4 0x00C24C20, 5 0x00C23880, 6 0x00C23890, 7 0x00C238A0, 8 0x00C238C0, 9 0x00C238E0, 10 0x00C24940, 11 0x00C23900, 12 0x00C23910, 13 0x00C23920, 14 0x00C23930, 15 0x00C23940, 16 0x00C24830, 17 0x00C248A0
- `CCachedBufferList` 0x012B3BA8: 0 0x00C24AC0, 1 0x00C24AE0, 2 0x00C24B00, 3 0x00C24B20, 4 0x00C24C40, 5 0x00C22F40, 6 0x00C22F50, 7 0x00C22F60, 8 0x00C22F80, 9 0x00C22FA0, 10 0x00C24B40, 11 0x00C22FC0, 12 0x00C22FD0, 13 0x00C22FE0, 14 0x00C22FF0, 15 0x00C23000, 16 0x00C24A30, 17 0x00C24AA0
- `CPooledResourceList` 0x012B3EC8: 0 0x00C24D10, 1 0x00C24D40, 2 0x00C24D60, 3 0x00C24D80, 4 0x00C25640, 5 0x00C23550, 6 0x00C23560, 7 0x00C23570, 8 0x00C23590, 9 0x00C235B0, 10 0x00C24320, 11 0x00C235D0, 12 0x00C235E0, 13 0x00C235F0, 14 0x00C23600, 15 0x00C23610, 16 0x00C24C80, 17 0x00C24CF0
- `CSoundControlList` 0x012B3F10: 0 0x00C24E70, 1 0x00C24EA0, 2 0x00C24EC0, 3 0x00C24EE0, 4 0x00C25660, 5 0x00C23660, 6 0x00C23670, 7 0x00C23680, 8 0x00C236A0, 9 0x00C236C0, 10 0x00C243D0, 11 0x00C236E0, 12 0x00C236F0, 13 0x00C23700, 14 0x00C23710, 15 0x00C23720, 16 0x00C24DE0, 17 0x00C24E50
- `CEventSampleList` 0x012B3F58: 0 0x00C24FD0, 1 0x00C24FF0, 2 0x00C25010, 3 0x00C25030, 4 0x00C25680, 5 0x00C23770, 6 0x00C23780, 7 0x00C23790, 8 0x00C237B0, 9 0x00C237D0, 10 0x00C24480, 11 0x00C237F0, 12 0x00C23800, 13 0x00C23810, 14 0x00C23820, 15 0x00C23830, 16 0x00C24F40, 17 0x00C24FB0
- `CDriverRecordList` 0x012B4B90: 0 0x00C300C0, 1 0x00C300E0, 2 0x00C30100, 3 0x00C30120, 4 0x00C303C0, 5 0x00C2F5D0, 6 0x00C2F5E0, 7 0x00C2F5F0, 8 0x00C2F610, 9 0x00C2F630, 10 0x00C2FBD0, 11 0x00C2F650, 12 0x00C2F660, 13 0x00C2F670, 14 0x00C2F680, 15 0x00C2F690, 16 0x00C30030, 17 0x00C300A0
- `CEventRecordList` 0x012B4BD8: 0 0x00C30210, 1 0x00C30230, 2 0x00C30250, 3 0x00C30270, 4 0x00C303E0, 5 0x00C2F6E0, 6 0x00C2F6F0, 7 0x00C2F700, 8 0x00C2F720, 9 0x00C2F740, 10 0x00C2FE20, 11 0x00C2F760, 12 0x00C2F770, 13 0x00C2F780, 14 0x00C2F790, 15 0x00C2F7A0, 16 0x00C30180, 17 0x00C301F0
- `IDataStream` 0x012B4E00: 0 0x00BFEA08, 1 0x00C31E90
- `CSampleIndexList` 0x012B5650: 0 0x00C3B4D0, 1 0x00C3B500, 2 0x00C3B520, 3 0x00C3B540, 4 0x00C3B620, 5 0x00C3B280, 6 0x00C3B290, 7 0x00C3B2A0, 8 0x00C3B2C0, 9 0x00C3B2E0, 10 0x00C3B380, 11 0x00C3B300, 12 0x00C3B310, 13 0x00C3B320, 14 0x00C3B330, 15 0x00C3B340, 16 0x00C3B440, 17 0x00C3B4B0

**Rows outside the kit that hold one of these tables and are still wrong:**

- 0x012B1AB0: 0x00C473F0

Rows of the audio library outside this kit still write 0x012B1AB0 with one slot. They are rows of C_PKTABLES_3, C_LISTDEL_1, C_PKTABLES_4, C_BANK_CLASS_1 and C_ATMOS_1: 0x00C09380 0x00C098D0 0x00C0A160 0x00C14F90 0x00C2A9B0 0x00C2BE10 0x00C2CC60 0x00C2DBE0 0x00C30550 0x00C30940 0x00C36590 0x00C37130 0x00C37DA0 0x00C3AC40 0x00C44F80 0x00C46860 0x00C473F0, and the destructors 0x00C227B0 0x00C227C0 0x00C22E80 0x00C22E90 0x00C22EA0 0x00C2ACA0 0x00C2ACB0 of seven `PKCTRList<T>` classes.

## What changes in the code

- **The list classes** (0x00C25230 to 0x00C255F0, 0x00C30450, 0x00C304A0, 0x00C3B580 and their destructors) are the classes of libpk/CSoundEventLists.h, libpk/CBankRecordLists.h and libpk/CIndexNodeLists.h.
- **The destructors of the base templates** (0x00C227D0 and twelve more) store the root table and return. At HEAD they were free functions or methods of a one-slot class. The compiler writes them in the file of the constructor of the list, where the unwind code needs them.
- **`CSoundEventSet`** (0x00C222D0, 0x00C22520) has the list classes as members, in the order of libpk/CSoundEventSet.h.
- **The pool of the events** is `PKCFrallocStatic<CSoundEvent>` with `CSoundEvent` as a struct, as the landed list functions `PKCTRList<CSoundEvent>` have it.
- **The memory stream**: `CMemoryStream` stands on libpk/IDataStream.h (new). 0x00C31E80 and 0x00C31E90 are the destructor and the deleting destructor of the interface `IDataStream` (0x012B4E00); at HEAD they had names of other classes.
- **`StreamReader::Open`** (0x00C426C0) is slot 1 of 0x012B4F9C. At HEAD it was `CCompressorZlib::SetStreamInput`; the class is that of libpk/CPKRiffReader.h.
- **`CBankProcessor`** (0x00C2E0C0, 0x00C2E140) has the maps `CDriverIndexMap` and `CSampleIndexMap` of libpk/CIndexNodeLists.h as members. `CBankData` is a struct in the name of the constructor, as in the shared header and in its caller 0x00C16CE0.

## The constructors and destructors of the list classes

13 constructors and 13 destructors of the list classes go from strong to pick-any (HOME_CHANGE.tsv; on the MAY list by A's answer of 2026-12-25 18:41 UTC). They are inline functions of the shared headers. Fable.exe has them expanded in the constructor or destructor of the object that owns the list:

| Constructor | Class | Table | In Fable.exe |
|---|---|---|---|
| 0x00C25230 | CPooledResourceList | 0x012B3EC8 | expanded in 0x00C222D0; no caller |
| 0x00C252D0 | CSoundControlList | 0x012B3F10 | called by 0x00C222D0 only |
| 0x00C25370 | CEventSampleList | 0x012B3F58 | called by 0x00C222D0 only |
| 0x00C25410 | CEventPriorityList | 0x012B3AC8 | called by 0x00C222D0 only |
| 0x00C25460 | CListeningEventList | 0x012B3B10 | called by 0x00C222D0 only |
| 0x00C254B0 | CPlaybackPriorityList | 0x012B3B58 | called by 0x00C222D0 only |
| 0x00C25500 | CCachedBufferList | 0x012B3BA8 | expanded in 0x00C222D0; no caller |
| 0x00C25550 | CIdleBufferList | 0x012B3860 | expanded in 0x00C222D0; no caller |
| 0x00C255A0 | CBusyBufferList | 0x012B38A8 | expanded in 0x00C222D0; no caller |
| 0x00C255F0 | CLoadingBufferList | 0x012B38F0 | expanded in 0x00C222D0; no caller |
| 0x00C30450 | CDriverRecordList | 0x012B4B90 | expanded in 0x00C305E0; no caller |
| 0x00C304A0 | CEventRecordList | 0x012B4BD8 | expanded in 0x00C306D0; no caller |
| 0x00C3B580 | CSampleIndexList | 0x012B5650 | expanded in 0x00C3B180; no caller |

| Destructor | Class | Table | Expanded in | Callers in Fable.exe (address of the call or jump) |
|---|---|---|---|---|
| 0x00C22EF0 | CIdleBufferList | 0x012B3860 | 0x00C22520 | the deleting destructor (0x00C234D3); unwind code 0x01212C55, 0x01212D9F |
| 0x00C23120 | CBusyBufferList | 0x012B38A8 | 0x00C22520 | the deleting destructor (0x00C234F3); unwind code 0x01212C6B, 0x01212DAD |
| 0x00C23280 | CLoadingBufferList | 0x012B38F0 | 0x00C22520 | the deleting destructor (0x00C23513); unwind code 0x01212C81, 0x01212DBB |
| 0x00C24520 | CEventPriorityList | 0x012B3AC8 | 0x00C22520 | the deleting destructor (0x00C24BE3); unwind code 0x01212BD5, 0x01212BE3, 0x01212BF1, 0x01212D2F, 0x01212D3D, 0x01212D4B |
| 0x00C24680 | CListeningEventList | 0x012B3B10 | 0x00C22520 | the deleting destructor (0x00C24C03); unwind code 0x01212BFF, 0x01212D59 |
| 0x00C247E0 | CPlaybackPriorityList | 0x012B3B58 | 0x00C22520 | the deleting destructor (0x00C24C23); unwind code 0x01212C29, 0x01212D83 |
| 0x00C249E0 | CCachedBufferList | 0x012B3BA8 | 0x00C22520 | the deleting destructor (0x00C24C43); unwind code 0x01212C3F, 0x01212D91 |
| 0x00C25280 | CPooledResourceList | 0x012B3EC8 | 0x00C22520 | the deleting destructor (0x00C25643); unwind code 0x01212B55, 0x01212CAF |
| 0x00C25320 | CSoundControlList | 0x012B3F10 | 0x00C22520 | the deleting destructor (0x00C25663); unwind code 0x01212BB9, 0x01212D13 |
| 0x00C253C0 | CEventSampleList | 0x012B3F58 | 0x00C22520 | the deleting destructor (0x00C25683); unwind code 0x01212BC7, 0x01212D21 |
| 0x00C30300 | CDriverRecordList | 0x012B4B90 | 0x00C30640 | the deleting destructor (0x00C303C3); unwind code 0x01213EDB, 0x01213EF3 |
| 0x00C30350 | CEventRecordList | 0x012B4BD8 | 0x00C30730 | the deleting destructor (0x00C303E3); unwind code 0x01213F1B, 0x01213F33 |
| 0x00C3B5D0 | CSampleIndexList | 0x012B5650 | 0x00C3B1D0 | the deleting destructor (0x00C3B623); unwind code 0x01214E15 |

That they are inline functions, and not functions of one source file, shows in their order. 0x00C222D0 (`CSoundEventSet`) uses ten list constructors, and the ten stand in Fable.exe in exactly the order in which it uses them, expanded or called alike: 0x00C25230, 0x00C252D0, 0x00C25370, 0x00C25410, 0x00C25460, 0x00C254B0, 0x00C25500, 0x00C25550, 0x00C255A0, 0x00C255F0. The constructors that 0x00C2A8C0 (four) and 0x00C2BD90 (two) use stand in the order of use as well. The destructors of seven of the ten classes stand 0xB20 bytes and more before their constructors. A source file that defines both one after the other does not give that: the compiler wrote them on demand, from inline bodies. The class names are descriptive, each with its line in rebuild/oracles/descriptive_names.tsv.


## The constructors and destructors of `CRecordList<T>`

4 homes, 0x00C305E0, 0x00C30640, 0x00C306D0, 0x00C30730, go from strong to pick-any as well. `CRecordList<T>` is a class template with three item types. In Fable.exe the constructor of `CBankData` (0x00C2EED0) calls the three constructors 0x00C304F0, 0x00C305E0 and 0x00C306D0 one after the other (at 0x00C2EEED, 0x00C2EEFD, 0x00C2EF0A), and they stand in that order, each with its destructor directly behind it (0x00C30550, 0x00C30640, 0x00C30730). As members of a class template they are pick-any. The check of an unwind row takes the change of its parent only from HOME_CHANGE.tsv, so they have lines there; all six are on the MAY list (A, 2026-12-25). The other two are rows of C_PKTABLES_3.

## Tables of the base templates: slot 4 of five of them is open

The new objects also write the tables of the base templates, 18 in all, which no landed row binds: 13 of the keyed, multi-keyed and unkeyed lists and five of `PKCTRList<T>`. Each stands in Fable.exe and was found by a landed or new function in it: the 13 by the deleting destructor in slot 4, the five by `PKCTRList<T>::MorphToArray` in slot 5. TABLE_CHANGES.tsv binds them. VT_ACCEPT.tsv has a record for each row whose object writes one: no landed row binds the address, the library has no type descriptor, every slot was read.

In the five `PKCTRList<T>` tables slot 4 holds the right function, landed under a stand-in name. **Slot 4 of these tables gets its name in C_LISTDEL_1**, the kit after C_PKTABLES_3, and until then the five do not count as finished. All other slots agree. Account A agreed to the bindings with these records, one line per table (log, 2026-12-26 00:05 UTC).

| Table | Class | Slot 4 |
|---|---|---|
| 0x012B3938 | PKCTRList<CPooledResource> | 0x00C23620 |
| 0x012B3978 | PKCTRList<CSoundControl> | 0x00C23730 |
| 0x012B39B8 | PKCTRList<CSoundEvent> | 0x00C23840 |
| 0x012B39F8 | PKCTRList<CCodaPlayback> | 0x00C23950 |
| 0x012B3A38 | PKCTRList<CStreamBuffer> | 0x00C23990 |

## Tests that change

30 tests get one line, `#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG`: 0x00C213C0, 0x00C21620 and the 28 thin rows of the file of 0x00C213C0 (0x00C20720 0x00C20750 0x00C207A0 0x00C207C0 0x00C207F0 0x00C20810 0x00C20BE0 0x00C20CB0 0x00C20DF0 0x00C20EE0 0x00C20EF0 0x00C20F20 0x00C20F40 0x00C20F60 0x00C20FD0 0x00C20FE0 0x00C20FF0 0x00C21000 0x00C21010 0x00C212F0 0x00C21310 0x00C21330 0x00C21360 0x00C216D0 0x00C21700 0x00C21750 0x00C21A20 0x00C21A50). The tests define functions that the row calls. `CSoundEvent` is a struct in the kit, so the names of these functions change, and without the line the tests do not link. They check what they checked before.

Two more tests change. That of 0x00C22840 is a host model and gets the same tag, `struct CSoundEvent`, in its own text. That of 0x00C426C0 was a model of `CCompressorZlib`; it includes the row's file now and checks the same on `StreamReader`: buffer, size, position 0 and the answer true.

## Names

libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The template names come from C_PKLISTS_1, whose README says what they rest on. No address has two names, and no name stands on two addresses.

Renamed functions of the kit:

- 0x00C21EE0 `CSoundEventSet::FindWaitingForData` (at HEAD `?FindWaitingForData@CSoundEventSet@@QAEPAVCSoundEvent@@PAUCSample@@@Z`)
- 0x00C21F30 `CSoundEventSet::ReturnEvent` (at HEAD `?ReturnEvent@CSoundEventSet@@QAEXPAVCSoundEvent@@@Z`)
- 0x00C227D0 `PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C227E0 `PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::~PKCTRMultiKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C227F0 `PKCTRUnkeyedList<CStreamBuffer>::~PKCTRUnkeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C22820 `PKCFrallocStatic<CSoundEvent>::Free` (at HEAD `?Free@?$PKCFrallocStatic@VCSoundEvent@@@@QAEXAAPAVCSoundEvent@@@Z`)
- 0x00C22840 `PKCFrallocStatic<CSoundEvent>::Return` (at HEAD `?Return@?$PKCFrallocStatic@VCSoundEvent@@@@UAEXPAVCSoundEvent@@@Z`)
- 0x00C22EB0 `PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>::~PKCTRMultiKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C22EC0 `PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C22ED0 `PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::~PKCTRMultiKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C22EE0 `PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C22EF0 `CIdleBufferList::~CIdleBufferList` (at HEAD `??1CVtable_012b3860@@QAE@XZ`)
- 0x00C23120 `CBusyBufferList::~CBusyBufferList` (at HEAD `??1CVtable_012b38a8@@QAE@XZ`)
- 0x00C23280 `CLoadingBufferList::~CLoadingBufferList` (at HEAD `??1CVtable_012b38f0@@QAE@XZ`)
- 0x00C234D0 `CIdleBufferList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C234F0 `CBusyBufferList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C23510 `CLoadingBufferList::`scalar_deleting_destructor'` (at HEAD `?VecDel@T@@QAEPAXI@Z`)
- 0x00C239B0 `PKCFrallocStatic<CSoundEvent>::PKCFrallocStatic` (at HEAD `??0?$PKCFrallocStatic@VCSoundEvent@@@@QAE@K@Z`)
- 0x00C23BA0 `PKCFrallocStatic<CSoundEvent>::~PKCFrallocStatic` (at HEAD `??1?$PKCFrallocStatic@VCSoundEvent@@@@QAE@XZ`)
- 0x00C23BE0 `PKCFrallocStatic<CSoundEvent>::Take` (at HEAD `?Take@?$PKCFrallocStatic@VCSoundEvent@@@@UAEPAVCSoundEvent@@XZ`)
- 0x00C23C00 `PKCFrallocStatic<CSoundEvent>::GetReadIndex` (at HEAD `?GetReadIndex@?$PKCFrallocStatic@VCSoundEvent@@@@QBEJXZ`)
- 0x00C24310 `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C243C0 `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C24470 `PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::~PKCTRMultiKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C24520 `CEventPriorityList::~CEventPriorityList` (at HEAD `??1CVtable_012b3ac8@@QAE@XZ`)
- 0x00C24680 `CListeningEventList::~CListeningEventList` (at HEAD `??1CVtable_012b3b10@@QAE@XZ`)
- 0x00C247E0 `CPlaybackPriorityList::~CPlaybackPriorityList` (at HEAD `??1CVtable_012b3b58@@QAE@XZ`)
- 0x00C249E0 `CCachedBufferList::~CCachedBufferList` (at HEAD `??1CVtable_012b3ba8@@QAE@XZ`)
- 0x00C24BE0 `CEventPriorityList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C24C00 `CListeningEventList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C24C20 `CPlaybackPriorityList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C24C40 `CCachedBufferList::`scalar_deleting_destructor'` (at HEAD `?VecDel@T@@QAEPAXI@Z`)
- 0x00C24DA0 `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c24da0@T@@QAEPAXI@Z`)
- 0x00C24F00 `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c24f00@T@@QAEPAXI@Z`)
- 0x00C25050 `PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c25050@T@@QAEPAXI@Z`)
- 0x00C25090 `PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c25090@T@@QAEPAXI@Z`)
- 0x00C250D0 `PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c250d0@T@@QAEPAXI@Z`)
- 0x00C25110 `PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c25110@T@@QAEPAXI@Z`)
- 0x00C25150 `PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c25150@T@@QAEPAXI@Z`)
- 0x00C25190 `PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c25190@T@@QAEPAXI@Z`)
- 0x00C251D0 `PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c251d0@T@@QAEPAXI@Z`)
- 0x00C25210 `PKCTRUnkeyedList<CStreamBuffer>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c25210@T@@QAEPAXI@Z`)
- 0x00C25230 `CPooledResourceList::CPooledResourceList` (at HEAD `??0CVtable_012b3ec8@@QAE@PAX@Z`)
- 0x00C25280 `CPooledResourceList::~CPooledResourceList` (at HEAD `??1CVtable_012b3ec8@@QAE@XZ`)
- 0x00C252D0 `CSoundControlList::CSoundControlList` (at HEAD `??0CVtable_012b3f10@@QAE@PAX@Z`)
- 0x00C25320 `CSoundControlList::~CSoundControlList` (at HEAD `??1CVtable_012b3f10@@QAE@XZ`)
- 0x00C25370 `CEventSampleList::CEventSampleList` (at HEAD `??0CVtable_012b3f58@@QAE@PAX@Z`)
- 0x00C253C0 `CEventSampleList::~CEventSampleList` (at HEAD `??1CVtable_012b3f58@@QAE@XZ`)
- 0x00C25410 `CEventPriorityList::CEventPriorityList` (at HEAD `??0CVtable_012b3ac8@@QAE@PAX@Z`)
- 0x00C25460 `CListeningEventList::CListeningEventList` (at HEAD `??0CVtable_012b3b10@@QAE@PAX@Z`)
- 0x00C254B0 `CPlaybackPriorityList::CPlaybackPriorityList` (at HEAD `??0CVtable_012b3b58@@QAE@PAX@Z`)
- 0x00C25500 `CCachedBufferList::CCachedBufferList` (at HEAD `??0CVtable_012b3ba8@@QAE@PAX@Z`)
- 0x00C25550 `CIdleBufferList::CIdleBufferList` (at HEAD `??0CVtable_012b3860@@QAE@PAX@Z`)
- 0x00C255A0 `CBusyBufferList::CBusyBufferList` (at HEAD `??0CVtable_012b38a8@@QAE@PAX@Z`)
- 0x00C255F0 `CLoadingBufferList::CLoadingBufferList` (at HEAD `??0CVtable_012b38f0@@QAE@PAX@Z`)
- 0x00C25640 `CPooledResourceList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C25660 `CSoundControlList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C25680 `CEventSampleList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C29EE0 `CSoundEventGroup::RemoveEvent` (at HEAD `?RemoveEvent@CSoundEventGroup@@QAEXPAUCSoundEventManager@@PAVCSoundEvent@@@Z`)
- 0x00C2E0C0 `CBankProcessor::CBankProcessor` (at HEAD `??0CBankProcessor@@QAE@PAVCBankData@@PAVCScriptHost@@PAVCLoadLog@@@Z`)
- 0x00C2FBC0 `PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2FE10 `PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C30140 `PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c30140@T@@QAEPAXI@Z`)
- 0x00C30290 `PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C30300 `CDriverRecordList::~CDriverRecordList` (at HEAD `??1CVtable_012b4b90@@QAE@XZ`)
- 0x00C30350 `CEventRecordList::~CEventRecordList` (at HEAD `??1CVtable_012b4bd8@@QAE@XZ`)
- 0x00C303C0 `CDriverRecordList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C303E0 `CEventRecordList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C30450 `CDriverRecordList::CDriverRecordList` (at HEAD `??0CVtable_012b4b90@@QAE@PAX@Z`)
- 0x00C304A0 `CEventRecordList::CEventRecordList` (at HEAD `??0CVtable_012b4bd8@@QAE@PAX@Z`)
- 0x00C305E0 `CRecordList<SDriverRecord>::CRecordList` (at HEAD `??0CTypedContainer_00c305e0@@QAE@XZ`)
- 0x00C30640 `CRecordList<SDriverRecord>::~CRecordList` (at HEAD `??1CTypedContainer_00c30640@@QAE@XZ`)
- 0x00C306D0 `CRecordList<CEventRecord>::CRecordList` (at HEAD `??0CTypedContainer_00c306d0@@QAE@XZ`)
- 0x00C30730 `CRecordList<CEventRecord>::~CRecordList` (at HEAD `??1CTypedContainer_00c30730@@QAE@XZ`)
- 0x00C31E80 `IDataStream::~IDataStream` (at HEAD `??1T@@QAE@XZ`)
- 0x00C31E90 `IDataStream::`scalar_deleting_destructor'` (at HEAD `??_GCVtable_012b4e00@@UAEPAXI@Z`)
- 0x00C31EB0 `CMemoryStream::Read` (at HEAD `?Read@CVtable_012b4e08@@UAE_NPAXK@Z`)
- 0x00C32040 `CMemoryStream::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_scalar_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C3B180 `CSampleIndexMap::CSampleIndexMap` (at HEAD `??0CSubPrimitiveList_00c3b180@@QAE@XZ`)
- 0x00C3B1D0 `CSampleIndexMap::~CSampleIndexMap` (at HEAD `??1CTypedContainer_00c3b1d0@@QAE@XZ`)
- 0x00C3B370 `PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C3B560 `PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C3B580 `CSampleIndexList::CSampleIndexList` (at HEAD `??0CVtable_012b5650@@QAE@PAX@Z`)
- 0x00C3B5D0 `CSampleIndexList::~CSampleIndexList` (at HEAD `??1CVtable_012b5650@@QAE@XZ`)
- 0x00C3B620 `CSampleIndexList::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c3b620@T@@QAEPAXI@Z`)
- 0x00C426C0 `StreamReader::Open` (at HEAD `?SetStreamInput@CCompressorZlib@@QAE_NPAXK@Z`)

## Headers

New: libpk/IDataStream.h (the interface and `CMemoryStream`). No landed header changes. The kit uses the new headers of C_PKLISTS_1 (libpk/CSoundEventLists.h, libpk/CBankRecordLists.h, libpk/CIndexNodeLists.h) and libpk/CPKRiffReader.h of C_PKTABLES_1; both kits land before it.

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Compiler flags

42 rows get new flags in the catalog (CATALOG_EDITS.tsv; before: no /EHsc): 0x00C227D0, 0x00C227E0, 0x00C227F0, 0x00C22EB0, 0x00C22EC0, 0x00C22ED0, 0x00C22EE0, 0x00C234D0, 0x00C234F0, 0x00C23510, 0x00C24310, 0x00C243C0, 0x00C24470, 0x00C24BE0, 0x00C24C00, 0x00C24C20, 0x00C24C40, 0x00C24DA0, 0x00C24F00, 0x00C25050, 0x00C25090, 0x00C250D0, 0x00C25110, 0x00C25150, 0x00C25190, 0x00C251D0, 0x00C25210, 0x00C25640, 0x00C25660, 0x00C25680, 0x00C2FBC0, 0x00C2FE10, 0x00C30140, 0x00C30290, 0x00C303C0, 0x00C303E0, 0x00C31E80, 0x00C31E90, 0x00C32040, 0x00C3B370, 0x00C3B560, 0x00C3B620.

All of them are thin rows of a file that has the flag at HEAD, and they get the flags of that file.

- 14 rows are targets of their file's own unwind code: the 13 destructors of the base templates (0x00C227D0 0x00C227E0 0x00C227F0 0x00C22EB0 0x00C22EC0 0x00C22ED0 0x00C22EE0 0x00C24310 0x00C243C0 0x00C24470 0x00C2FBC0 0x00C2FE10 0x00C3B370) and `~IDataStream` 0x00C31E80.
- 14 deleting destructors stand in the class table that the file stores: slot 4 of the list tables for 0x00C234D0 0x00C234F0 0x00C23510 0x00C24BE0 0x00C24C00 0x00C24C20 0x00C24C40 0x00C25640 0x00C25660 0x00C25680 0x00C303C0 0x00C303E0 0x00C3B620, and slot 1 of 0x012B4E08 for 0x00C32040.
- 0x00C31E90 is slot 1 of 0x012B4E00, which `~IDataStream` stores.
- 13 deleting destructors belong to the base templates: 0x00C24DA0 0x00C24F00 0x00C25050 0x00C25090 0x00C250D0 0x00C25110 0x00C25150 0x00C25190 0x00C251D0 0x00C25210 0x00C30140 0x00C30290 0x00C3B560. No function of the 14 files stores the tables of the base templates in Fable.exe. This is the weakest tie, and it is enough because no byte changes: the object of the file writes each of the 13 by itself, and each is equal to Fable.exe.

The own function of each of these rows is byte-equal to Fable.exe with the flag, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

OPEN_CALLERS.tsv names one landed caller that binds another name for a function of this kit: 0x00C11D00, the constructor of `CSoundEventManager`, calls 0x00C222D0 as `CSoundEventSet::CSoundEventSet(float, float, float)`. It bound that name at HEAD; C_PKTABLES_4 rebuilds the row. All other callers are rows of the kit or unwind rows of its files.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C21620 of 0x00C213C0
- 0x00C24310, 0x00C24DA0, 0x00C25280, 0x00C25640 of 0x00C25230
- 0x00C243C0, 0x00C24F00, 0x00C25320, 0x00C25660 of 0x00C252D0
- 0x00C24470, 0x00C25050, 0x00C253C0, 0x00C25680 of 0x00C25370
- 0x00C22EB0, 0x00C24520, 0x00C24BE0, 0x00C25090 of 0x00C25410
- 0x00C22EC0, 0x00C24680, 0x00C24C00, 0x00C250D0 of 0x00C25460
- 0x00C22ED0, 0x00C247E0, 0x00C24C20, 0x00C25110 of 0x00C254B0
- 0x00C22EE0, 0x00C249E0, 0x00C24C40, 0x00C25150 of 0x00C25500
- 0x00C227D0, 0x00C22EF0, 0x00C234D0, 0x00C25190 of 0x00C25550
- 0x00C227E0, 0x00C23120, 0x00C234F0, 0x00C251D0 of 0x00C255A0
- 0x00C227F0, 0x00C23280, 0x00C23510, 0x00C25210 of 0x00C255F0
- 0x00C2FBC0, 0x00C30140, 0x00C30300, 0x00C303C0 of 0x00C30450
- 0x00C2FE10, 0x00C30290, 0x00C30350, 0x00C303E0 of 0x00C304A0
- 0x00C31E80, 0x00C31E90, 0x00C31F00, 0x00C32040 of 0x00C31F60
- 0x00C3B370, 0x00C3B560, 0x00C3B5D0, 0x00C3B620 of 0x00C3B580

## Unwind code: LEAFEQ_SITE.tsv

LEAFEQ_SITE.tsv has 481 lines for 63 unwind rows of 3 functions. At HEAD each of these functions calls several different destructors in its unwind code by one made-up name. Fable.exe calls a different one at each place. A rename has one new name per old name, so the file names each place, and the gate (leafeq_site.py) reads the target of each one in Fable.exe. The unwind rows of one function all hold its whole unwind block, therefore the same places come once per row: the 481 lines are 18 places. The lines were written by a script from the jump targets in Fable.exe. The tables below show the unwind code of each function in the order of Fable.exe, with every jump of its unwind rows; the target can be read at the address of the jump. "No" in the last column: the rename itself gives the name there, or the function called has another old name.

**0x00C222D0, CSoundEventSet::CSoundEventSet.** Name at HEAD: `??1CKeyedTreeBase@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01212B4D | 0x00C24310 | `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::~PKCTRKeyedList` | yes |
| 2 | 0x01212B55 | 0x00C25280 | `CPooledResourceList::~CPooledResourceList` | no |
| 3 | 0x01212B60 | 0x00C23BA0 | `PKCFrallocStatic<CSoundEvent>::~PKCFrallocStatic` | no |
| 4 | 0x01212B6B | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 5 | 0x01212B76 | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 6 | 0x01212B81 | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 7 | 0x01212B8F | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 8 | 0x01212B9D | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 9 | 0x01212BAB | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 10 | 0x01212BB9 | 0x00C25320 | `CSoundControlList::~CSoundControlList` | no |
| 11 | 0x01212BC7 | 0x00C253C0 | `CEventSampleList::~CEventSampleList` | no |
| 12 | 0x01212BD5 | 0x00C24520 | `CEventPriorityList::~CEventPriorityList` | no |
| 13 | 0x01212BE3 | 0x00C24520 | `CEventPriorityList::~CEventPriorityList` | no |
| 14 | 0x01212BF1 | 0x00C24520 | `CEventPriorityList::~CEventPriorityList` | no |
| 15 | 0x01212BFF | 0x00C24680 | `CListeningEventList::~CListeningEventList` | no |
| 16 | 0x01212C0D | 0x00C23FE0 | `PKCFrallocStatic<CCodaPlayback>::~PKCFrallocStatic` | no |
| 17 | 0x01212C1B | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 18 | 0x01212C29 | 0x00C247E0 | `CPlaybackPriorityList::~CPlaybackPriorityList` | no |
| 19 | 0x01212C31 | 0x00C22EE0 | `PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::~PKCTRKeyedList` | yes |
| 20 | 0x01212C3F | 0x00C249E0 | `CCachedBufferList::~CCachedBufferList` | no |
| 21 | 0x01212C47 | 0x00C227D0 | `PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::~PKCTRKeyedList` | yes |
| 22 | 0x01212C55 | 0x00C22EF0 | `CIdleBufferList::~CIdleBufferList` | no |
| 23 | 0x01212C5D | 0x00C227E0 | `PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::~PKCTRMultiKeyedList` | yes |
| 24 | 0x01212C6B | 0x00C23120 | `CBusyBufferList::~CBusyBufferList` | no |
| 25 | 0x01212C73 | 0x00C227F0 | `PKCTRUnkeyedList<CStreamBuffer>::~PKCTRUnkeyedList` | yes |
| 26 | 0x01212C81 | 0x00C23280 | `CLoadingBufferList::~CLoadingBufferList` | no |
| 27 | 0x01212C8F | 0x00C24240 | `PKCFrallocStatic<CSoundEventGroup>::~PKCFrallocStatic` | no |
| 28 | 0x01212C9D | 0x00C287E0 | `PKCHandleBasedMemoryPool::~PKCHandleBasedMemoryPool` | no |
| | the unwind rows, each with its number of lines | 0x01212B4A: 4, 0x01212B52: 4, 0x01212B5A: 4, 0x01212B65: 4, 0x01212B70: 4, 0x01212B7B: 4, 0x01212B86: 4, 0x01212B94: 4, 0x01212BA2: 4, 0x01212BB0: 4, 0x01212BBE: 4, 0x01212BCC: 4, 0x01212BDA: 4, 0x01212BE8: 4, 0x01212BF6: 4, 0x01212C04: 4, 0x01212C12: 4, 0x01212C20: 4, 0x01212C2E: 4, 0x01212C36: 4, 0x01212C44: 4, 0x01212C4C: 4, 0x01212C5A: 4, 0x01212C62: 4, 0x01212C70: 4, 0x01212C78: 4, 0x01212C86: 4, 0x01212C94: 4 | | |

**0x00C22520, CSoundEventSet::~CSoundEventSet.** Name at HEAD: `??1CVSConstantBase@@UAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01212CAF | 0x00C25280 | `CPooledResourceList::~CPooledResourceList` | no |
| 2 | 0x01212CBA | 0x00C23BA0 | `PKCFrallocStatic<CSoundEvent>::~PKCFrallocStatic` | no |
| 3 | 0x01212CC5 | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 4 | 0x01212CD0 | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 5 | 0x01212CDB | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 6 | 0x01212CE9 | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 7 | 0x01212CF7 | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 8 | 0x01212D05 | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 9 | 0x01212D13 | 0x00C25320 | `CSoundControlList::~CSoundControlList` | no |
| 10 | 0x01212D21 | 0x00C253C0 | `CEventSampleList::~CEventSampleList` | no |
| 11 | 0x01212D2F | 0x00C24520 | `CEventPriorityList::~CEventPriorityList` | no |
| 12 | 0x01212D3D | 0x00C24520 | `CEventPriorityList::~CEventPriorityList` | no |
| 13 | 0x01212D4B | 0x00C24520 | `CEventPriorityList::~CEventPriorityList` | no |
| 14 | 0x01212D59 | 0x00C24680 | `CListeningEventList::~CListeningEventList` | no |
| 15 | 0x01212D67 | 0x00C23FE0 | `PKCFrallocStatic<CCodaPlayback>::~PKCFrallocStatic` | no |
| 16 | 0x01212D75 | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 17 | 0x01212D83 | 0x00C247E0 | `CPlaybackPriorityList::~CPlaybackPriorityList` | no |
| 18 | 0x01212D91 | 0x00C249E0 | `CCachedBufferList::~CCachedBufferList` | no |
| 19 | 0x01212D9F | 0x00C22EF0 | `CIdleBufferList::~CIdleBufferList` | no |
| 20 | 0x01212DAD | 0x00C23120 | `CBusyBufferList::~CBusyBufferList` | no |
| 21 | 0x01212DBB | 0x00C23280 | `CLoadingBufferList::~CLoadingBufferList` | no |
| 22 | 0x01212DC9 | 0x00C24240 | `PKCFrallocStatic<CSoundEventGroup>::~PKCFrallocStatic` | no |
| 23 | 0x01212DD1 | 0x00C227F0 | `PKCTRUnkeyedList<CStreamBuffer>::~PKCTRUnkeyedList` | yes |
| 24 | 0x01212DD9 | 0x00C227E0 | `PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::~PKCTRMultiKeyedList` | yes |
| 25 | 0x01212DE1 | 0x00C227D0 | `PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::~PKCTRKeyedList` | yes |
| 26 | 0x01212DE9 | 0x00C22EE0 | `PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::~PKCTRKeyedList` | yes |
| 27 | 0x01212DF1 | 0x00C22ED0 | `PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::~PKCTRMultiKeyedList` | yes |
| 28 | 0x01212DF9 | 0x00C22EC0 | `PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::~PKCTRKeyedList` | yes |
| 29 | 0x01212E01 | 0x00C22EB0 | `PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>::~PKCTRMultiKeyedList` | yes |
| 30 | 0x01212E09 | 0x00C22EB0 | `PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>::~PKCTRMultiKeyedList` | yes |
| 31 | 0x01212E11 | 0x00C22EB0 | `PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>::~PKCTRMultiKeyedList` | yes |
| 32 | 0x01212E19 | 0x00C24470 | `PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::~PKCTRMultiKeyedList` | yes |
| 33 | 0x01212E21 | 0x00C243C0 | `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::~PKCTRKeyedList` | yes |
| 34 | 0x01212E29 | 0x00C24310 | `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::~PKCTRKeyedList` | yes |
| | the unwind rows, each with its number of lines | 0x01212CAC: 11, 0x01212CB4: 11, 0x01212CBF: 11, 0x01212CCA: 11, 0x01212CD5: 11, 0x01212CE0: 11, 0x01212CEE: 11, 0x01212CFC: 11, 0x01212D0A: 11, 0x01212D18: 11, 0x01212D26: 11, 0x01212D34: 11, 0x01212D42: 11, 0x01212D50: 11, 0x01212D5E: 11, 0x01212D6C: 11, 0x01212D7A: 11, 0x01212D88: 11, 0x01212D96: 11, 0x01212DA4: 11, 0x01212DB2: 11, 0x01212DC0: 11, 0x01212DCE: 11, 0x01212DD6: 11, 0x01212DDE: 11, 0x01212DE6: 11, 0x01212DEE: 11, 0x01212DF6: 11, 0x01212DFE: 9, 0x01212E06: 9, 0x01212E0E: 9, 0x01212E16: 11, 0x01212E1E: 11, 0x01212E26: 11 | | |

**0x00C3B1D0, CSampleIndexMap::~CSampleIndexMap.** Name at HEAD: `??1CContainerBase_00c3b1d0@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01214E15 | 0x00C3B5D0 | `CSampleIndexList::~CSampleIndexList` | no |
| 2 | 0x01214E1D | 0x00C3B370 | `PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::~PKCTRKeyedList` | yes |
| | the unwind rows, each with its number of lines | 0x01214E12: 1 | | |

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** 214 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), except the name in slot 4 of the five `PKCTRList<T>` tables (128 VT_ACCEPT.tsv records, see above), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home. The objects that write the five tables of `PKCTRList<T>` also hold a copy of the deleting destructor in slot 4 (`CPooledResource`, `CSoundControl`, `CSoundEvent`, `CCodaPlayback`, `CStreamBuffer`; 30 bytes each, as in Fable.exe). Its home has that name only after C_LISTDEL_1, see above.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 70 homes, 0x00C227D0, 0x00C227E0, 0x00C227F0, 0x00C22EB0, 0x00C22EC0, 0x00C22ED0, 0x00C22EE0, 0x00C22EF0, 0x00C23120, 0x00C23280, 0x00C234D0, 0x00C234F0, 0x00C23510, 0x00C24310, 0x00C243C0, 0x00C24470, 0x00C24520, 0x00C24680, 0x00C247E0, 0x00C249E0, 0x00C24BE0, 0x00C24C00, 0x00C24C20, 0x00C24C40, 0x00C24DA0, 0x00C24F00, 0x00C25050, 0x00C25090, 0x00C250D0, 0x00C25110, 0x00C25150, 0x00C25190, 0x00C251D0, 0x00C25210, 0x00C25230, 0x00C25280, 0x00C252D0, 0x00C25320, 0x00C25370, 0x00C253C0, 0x00C25410, 0x00C25460, 0x00C254B0, 0x00C25500, 0x00C25550, 0x00C255A0, 0x00C255F0, 0x00C25640, 0x00C25660, 0x00C25680, 0x00C2FBC0, 0x00C2FE10, 0x00C30140, 0x00C30290, 0x00C30300, 0x00C30350, 0x00C303C0, 0x00C303E0, 0x00C30450, 0x00C304A0, 0x00C305E0, 0x00C30640, 0x00C306D0, 0x00C30730, 0x00C32040, 0x00C3B370, 0x00C3B560, 0x00C3B580, 0x00C3B5D0, 0x00C3B620, go from strong to pick-any. 27 of them are deleting destructors (0x00C234D0 0x00C234F0 0x00C23510 0x00C24BE0 0x00C24C00 0x00C24C20 0x00C24C40 0x00C24DA0 0x00C24F00 0x00C25050 0x00C25090 0x00C250D0 0x00C25110 0x00C25150 0x00C25190 0x00C251D0 0x00C25210 0x00C25640 0x00C25660 0x00C25680 0x00C30140 0x00C30290 0x00C303C0 0x00C303E0 0x00C32040 0x00C3B560 0x00C3B620), which VC7.1 always makes pick-any. 13 are members of class templates (0x00C227D0 0x00C227E0 0x00C227F0 0x00C22EB0 0x00C22EC0 0x00C22ED0 0x00C22EE0 0x00C24310 0x00C243C0 0x00C24470 0x00C2FBC0 0x00C2FE10 0x00C3B370): the language rule makes them pick-any. 30 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00C22EF0 0x00C23120 0x00C23280 0x00C24520 0x00C24680 0x00C247E0 0x00C249E0 0x00C25230 0x00C25280 0x00C252D0 0x00C25320 0x00C25370 0x00C253C0 0x00C25410 0x00C25460 0x00C254B0 0x00C25500 0x00C25550 0x00C255A0 0x00C255F0 0x00C30300 0x00C30350 0x00C30450 0x00C304A0 0x00C305E0 0x00C30640 0x00C306D0 0x00C30730 0x00C3B580 0x00C3B5D0). The 34 unwind rows of such a home change with it: 0x01212E40 0x01212E60 0x01212E80 0x01212FF0 0x01213010 0x01213030 0x01213070 0x012130B0 0x012130D0 0x012130F0 0x01213110 0x01213130 0x01213150 0x01213170 0x01213190 0x012131B0 0x012131D0 0x012131F0 0x01213210 0x01213230 0x01213DF0 0x01213E10 0x01213E50 0x01213E70 0x01213ED0 0x01213ED8 0x01213EF0 0x01213EF8 0x01213F10 0x01213F18 0x01213F30 0x01213F38 0x01214DC0 0x01214DE0. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Copies that become strong.** The file of 0x00C31F60 defines `~IDataStream` (home 0x00C31E80), which is strong at HEAD and stays strong. No own function of the kit goes from pick-any to strong. Four other objects hold the function too, pick-any at HEAD and strong now: 0x00C31F60 is the file itself; 0x00C31F00 and 0x01214190, 0x012141A2 are thin or unwind rows that include it, as 0x00C31E80 does. The linker takes the one file; step 7b shows no double definition.
- **Tests.** All 239 rows have their test and pass it with the text of the kit (kit_tests.log). The tests of 0x00C213C0, 0x00C21620 and of the 28 thin rows of 0x00C213C0 link the object of the row's file; those of 0x00C21F30, 0x00C22820 and 0x00C426C0 include the row's file. The other 206 are host models, as at HEAD: they check the behaviour on a class of their own and do not link the row.
- **Rows that include the headers or a changed source (--headers).** No landed header changes; the one header of the kit, libpk/IDataStream.h, is new. The 28 landed rows that include the file of 0x00C213C0 are in the kit.
- **Local models.** local_models.py: 210 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 152 addresses that got a name: 93 end as agree_descriptive, 39 end as agree_std, 19 end as agree_unverified, 1 end as split_unknown.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): no difference.

**LEFT.tsv.** No line: all 239 rows proved.

**Open work.** The type records that 0x00C30F60 and 0x00C31230 use for their records differ from each other, as at HEAD. The destructor of `CBankProcessor` (0x00C2E140) and its unwind code destroy the driver index with 0x00C3AC40, which they now call by its proper name `CDriverIndexMap::~CDriverIndexMap`; the landed row 0x00C3AC40 still has a made-up name and gets this one in C_PKTABLES_3, the next kit.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 0ecae4c252; stage sha 319218911ca6696f51d3a5f8f4e92b7db1aae175.

## Landing

- Queue subject: land: the lists and the memory stream of the audio library write whole class tables, 239 rows
- Body: 239 rows, 97 of them edited. The typed lists of the sound events, buffers and bank records, the pool of the sound events and the memory stream of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive, since the library has no PDB. 42 rows get the /EHsc flag of the file they stand in.
