# C_RESWORLD_1: two slots of the list tables over CResourceWorld get their right class name

Account C link-first kit, 6 rows. 5 are edited. One, 0x01213690, is the unwind row of 0x00C2B0D0 and includes its file; only its comment lines change, they name the parent by its present name. 

## Why

The audio library (libpk) keeps its sound worlds, `CResourceWorld`, in three lists: `CResourceKeyIndex` (table 0x012B42B0), `CResourceOwnerIndex` (0x012B42F8) and `CResourceWorldList` (0x012B51F0). All three share the functions of `PKCTRList<CResourceWorld>` (table 0x012B41D0). Two of these functions, slot 8 `Remove` 0x00C2AE70 and slot 10 `ForEach` 0x00C2B0D0, were landed for another item type, `CResourceEntry`, before the class of the item was known. The three functions of the small adapter that `ForEach` builds on the stack (table 0x012B4258) took that name over.

There is one item type. C_PKLISTS_2 landed the other functions of the same tables, 0x00C2B3D0 and 0x00C2B530 among them, with `CResourceWorld` of libpk/CResourceLists.h. This kit gives the five functions the same item type.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `PKCTRItemAdapter<CResourceWorld>` | 0x012B4258 | 2 | 2 | 2 | 0x00C2B0D0 0x00C2B120 0x00C2B150 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `PKCTRItemAdapter<CResourceWorld>` 0x012B4258: 0 0x00C2B130, 1 0x00C2B150

**Rows outside the kit that hold one of these tables and are still wrong:**

None.



## Before and after

| Row | Slot | At HEAD | Now |
|---|---|---|---|
| 0x00C2AE70 | 8 of the seven tables below | `PKCTRList<CResourceEntry>::Remove` | `PKCTRList<CResourceWorld>::Remove` |
| 0x00C2B0D0 | 10 of the seven tables below | `PKCTRList<CResourceEntry>::ForEach` | `PKCTRList<CResourceWorld>::ForEach` |
| 0x00C2B120 | called by 0x00C2B150 and by the unwind row 0x01213690 | `PKCTRItemAdapter<CResourceEntry>::~PKCTRItemAdapter` | `PKCTRItemAdapter<CResourceWorld>::~PKCTRItemAdapter` |
| 0x00C2B130 | 0 of 0x012B4258 | `PKCTRItemAdapter<CResourceEntry>::Visit` | `PKCTRItemAdapter<CResourceWorld>::Visit` |
| 0x00C2B150 | 1 of 0x012B4258 | the deleting destructor of `PKCTRItemAdapter<CResourceEntry>` | that of `PKCTRItemAdapter<CResourceWorld>` |

**The seven tables that hold both functions.** The item type of each is read from its other slots, which landed with C_PKLISTS_2:

| Table | Class | Item type, from slots 0 to 3 |
|---|---|---|
| 0x012B41D0 | `PKCTRList<CResourceWorld>` | the base of the six others |
| 0x012B42B0 | `CResourceKeyIndex` | the slots of 0x012B43D0 |
| 0x012B42F8 | `CResourceOwnerIndex` | the slots of 0x012B4418 |
| 0x012B43D0 | `PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>` | 0x00C2B460 0x00C2B480 0x00C2B4A0 0x00C2B4C0: `CResourceWorld` |
| 0x012B4418 | `PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>` | 0x00C2B5C0 0x00C2B5E0 0x00C2B600 0x00C2B620: `CResourceWorld` |
| 0x012B51F0 | `CResourceWorldList` | the slots of 0x012B5238 |
| 0x012B5238 | `PKCTRUnkeyedList<CResourceWorld>` | 0x00C37530 0x00C37550 0x00C37560 0x00C37610: `CResourceWorld` |

C_PKTABLES_3, which lands after this kit, writes these tables whole; with this kit their slots 8 and 10 have the right name. Slot 4 of 0x012B41D0 gets its name in C_LISTDEL_1.

## Names

libpk has no PDB record and no RTTI, so the names of its classes are descriptive. rebuild/oracles/descriptive_names.tsv has a line for each of the five functions; the old spelling goes, and the basis of the new one is the lists that C_PKLISTS_2 landed. No address has two names, and no name stands on two addresses.

Renamed functions of the kit:

- 0x00C2AE70 `PKCTRList<CResourceWorld>::Remove` (at HEAD `?Remove@?$PKCTRList@UCResourceEntry@@@@UAEXPAUCResourceEntry@@@Z`)
- 0x00C2B0D0 `PKCTRList<CResourceWorld>::ForEach` (at HEAD `?ForEach@?$PKCTRList@UCResourceEntry@@@@UAEXPAX@Z`)
- 0x00C2B120 `PKCTRItemAdapter<CResourceWorld>::~PKCTRItemAdapter` (at HEAD `??1?$PKCTRItemAdapter@UCResourceEntry@@@@UAE@XZ`)
- 0x00C2B130 `PKCTRItemAdapter<CResourceWorld>::Visit` (at HEAD `?Visit@?$PKCTRItemAdapter@UCResourceEntry@@@@UAEXPAX@Z`)
- 0x00C2B150 `PKCTRItemAdapter<CResourceWorld>::`scalar_deleting_destructor'` (at HEAD `??_G?$PKCTRItemAdapter@UCResourceEntry@@@@UAEPAXI@Z`)

## Headers

No header changes.

## Compiler flags

No flags change.

## Callers

No landed row outside the kit calls one of the five functions by name.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

None.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** 4 objects of the kit hold class tables. Both slots of 0x012B4258 and the slots of the adapter base agree with Fable.exe (vtgate2.py, vtown.py). The name of the table changes with the item type; VT_GONE.tsv has a line for each row.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** No home changes its selection. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** All 6 rows have their test and pass it with the text of the kit (kit_tests.log). In the tests of 0x00C2B120, 0x00C2B130 and 0x00C2B150 one comment line changes, the class name.
- **Rows that include the headers or a changed source (--headers).** No header changes. The only landed row that includes a changed source is the unwind row 0x01213690, which is in the kit.
- **Local models.** local_models.py: 6 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv is empty.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): no difference.

**LEFT.tsv.** No line: all 6 rows proved.

**Open work.** Other sources that still say `CResourceEntry`; the names of their own functions do not change here:

- 0x00C2A300 and 0x00C2A320 (`CResourceRegistry::SetEntryValue`, `HasEntry`) have a local struct of that name. 0x00C2A300 is a row of C_ATMOS_1 and takes the shared class there; 0x00C2A320 stays for a later kit.
- 0x00C2A5C0 and 0x00C2A640 (`CResourceRegistry::ReleaseEntry`, `ReleaseOwnerEntries`) are rows of C_ATMOS_1. It is the same class, and they get `CResourceWorld` there, 0x00C2A5C0 in its name too.
- 0x00C376C0 has the old name in a comment; it is a row of C_PKTABLES_3, which rewrites it.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 546ba8d664; stage sha 20aad1511746bf507d7cef34a606635985040a90.

## Landing

- Queue subject: land: two slots of the list tables over CResourceWorld get their right class name, 6 rows
- Body: 6 rows, 5 of them edited. Remove and ForEach of the list of sound worlds and the three functions of the adapter that ForEach builds were landed for an item type CResourceEntry. The lists hold CResourceWorld, as the other landed functions of the same tables say. Five names, one unwind row; no byte changes. Lands before C_PKTABLES_3.
