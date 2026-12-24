# E2_LISTNAMES_1: three range inserts of std::list take the names their callers prove

Account A kit (editor ED2). 3 rows; no header, flag or test changes. Built with `respell_batch.py prep / build --hand --model` at 259151e122; every check below ran on that commit. It does not depend on E2_GETSUBDEF_2. E2_GETDEF_1 needs it: 0x00706B50 there holds these functions under their right names.

## 1. Names

| Address | Old | New |
|---|---|---|
| 0x00513B60 | `std::list<long>::_M_insert_dispatch<const_iterator>` | `std::list<CThingAICreature*>::_M_insert_dispatch<const_iterator>` |
| 0x005794C3 | `CList<CClass*>::_Insert` (stand-in) | `std::list<long>::_M_insert_dispatch<const_iterator>` |
| 0x00579786 | `CRetailList_00579786::Insert` (stand-in) | `std::list<long>::insert<const_iterator>` |

**Which list is which.** Both functions are the STLport 4.6 body of `_M_insert_dispatch`; only the callers tell the element type.
- 0x005794C3 serves `list<long>`: 0x00706C53 calls it for the list that `CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierListWithCoversBodyAreaFlags` returns, and that function's PDB name spells `std::list<long>`. Its other caller, 0x0057979B, is in `list<long>::insert` 0x00579786. It calls `list<long>::insert` 0x0042AB33.
- 0x00513B60 serves `list<CThingAICreature*>` in all five callers: 0x00514E18, 0x00515E83, 0x005175CC, 0x00517EDF, 0x0051C00D. The copy constructor 0x00515E50 already bound this spelling.
- Second source for 0x00513B60: account B reached the same symbol on its own (`agents/B/state/HANDOVER_2026-12-23/research/K1_10/00513b60.cpp`).
- 0x00579786 is called by the copy constructor of `list<long>` 0x00579A1C, which already bound the new spelling.

**Edit.** Each row is now one explicit instantiation of the shared text in `stlport/fable_containers.h`. The bytes are Fable.exe's in all three (66, 48 and 30 bytes, compared with the program itself).

## 2. Copies

Step 6b: 12 pairs, all equal, 0 clash. Eight copies in 0x005785B3, 0x005786B5, 0x00579F3E and 0x00579F5F were read at 0x00513B60 or under no right home before; with the new names they equal their homes 0x005794C3 and 0x00579786. Those rows are not edited.

## 3. Checks

- strict leaf + headers: 3 of 3; tests: 3 rows, 0 not PASS
- call targets: 3 references, 0 bad; class tables: none; orphans: 0
- PKGATE PASS; pre-check PASS

## 4. Not done, not checked

- The full gate and the whole link were not run by the editor.
- 0x00706B50 still calls 0x005794C3 under a local spelling; E2_GETDEF_1 puts that row on the shared list.
- The file names of the three rows keep their old text.

## Landing
- Queue subject: `land: three std::list range inserts take the element types their callers prove (E2_LISTNAMES_1)`
- Body: `0x005794C3 and 0x00579786 are list<long>::_M_insert_dispatch and list<long>::insert, not stand-ins of a CClass* list; 0x00513B60 is the same member of list<CThingAICreature*>, not of list<long>. The callers' element types show it, and account B found the same name for 0x00513B60. Bytes as in Fable.exe. Eight pick-any copies in four other rows now equal their homes. Built at 259151e122.`
