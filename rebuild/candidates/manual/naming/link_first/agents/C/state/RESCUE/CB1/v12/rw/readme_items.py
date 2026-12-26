TITLE='two slots of the list tables over CResourceWorld get their right class name'
WHY='''The audio library (libpk) keeps its sound worlds, `CResourceWorld`, in three lists: `CResourceKeyIndex` (table 0x012B42B0), `CResourceOwnerIndex` (0x012B42F8) and `CResourceWorldList` (0x012B51F0). All three share the functions of `PKCTRList<CResourceWorld>` (table 0x012B41D0). Two of these functions, slot 8 `Remove` 0x00C2AE70 and slot 10 `ForEach` 0x00C2B0D0, were landed for another item type, `CResourceEntry`, before the class of the item was known. The three functions of the small adapter that `ForEach` builds on the stack (table 0x012B4258) took that name over.

There is one item type. C_PKLISTS_2 landed the other functions of the same tables, 0x00C2B3D0 and 0x00C2B530 among them, with `CResourceWorld` of libpk/CResourceLists.h. This kit gives the five functions the same item type.'''
ITEMS=['''## Before and after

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

C_PKTABLES_3, which lands after this kit, writes these tables whole; with this kit their slots 8 and 10 have the right name. Slot 4 of 0x012B41D0 gets its name in C_LISTDEL_1.''']
OUTTEXT=''
NAMETEXT='''libpk has no PDB record and no RTTI, so the names of its classes are descriptive. rebuild/oracles/descriptive_names.tsv has a line for each of the five functions; the old spelling goes, and the basis of the new one is the lists that C_PKLISTS_2 landed. No address has two names, and no name stands on two addresses.'''
HDRTEXT='''No header changes.'''
FLAGTEXT='''No flags change.'''
CALLERS='''No landed row outside the kit calls one of the five functions by name.'''
OPEN='''Other sources that still say `CResourceEntry`; the names of their own functions do not change here:

- 0x00C2A300 and 0x00C2A320 (`CResourceRegistry::SetEntryValue`, `HasEntry`) have a local struct of that name. 0x00C2A300 is a row of C_ATMOS_1 and takes the shared class there; 0x00C2A320 stays for a later kit.
- 0x00C2A5C0 and 0x00C2A640 (`CResourceRegistry::ReleaseEntry`, `ReleaseOwnerEntries`) are rows of C_ATMOS_1. It is the same class, and they get `CResourceWorld` there, 0x00C2A5C0 in its name too.
- 0x00C376C0 has the old name in a comment; it is a row of C_PKTABLES_3, which rewrites it.'''
SUBJECT='two slots of the list tables over CResourceWorld get their right class name'
BODY='Remove and ForEach of the list of sound worlds and the three functions of the adapter that ForEach builds were landed for an item type CResourceEntry. The lists hold CResourceWorld, as the other landed functions of the same tables say. Five names, one unwind row; no byte changes. Lands before C_PKTABLES_3.'
MORE=[('012b4258','??_7?$PKCTRItemAdapter@UCResourceWorld@@@@6B@','00c2b0d0 00c2b120 00c2b150')]
TN={'??_7?$PKCTRItemAdapter@UCResourceWorld@@@@6B@':'PKCTRItemAdapter<CResourceWorld>'}
LEN={'012b4258':2}
