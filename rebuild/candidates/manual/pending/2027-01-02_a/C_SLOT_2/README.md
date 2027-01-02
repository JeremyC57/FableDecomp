# C_SLOT_2: five script classes have their own Init in slot 2 of their table

Fourteen rows of five entity script classes. Each class declares its own Init now, and nine rows no longer declare a destructor that has no address. The builder proves all fourteen on 82cc0db0e9. No row changes its name, and no header, flag or table changes.

## What was wrong

- The class tables in these objects led in slot 2 to CEntityScriptBase::Init 0x00CDEBB0. Fable.exe has the Init of the class itself there:

| Class | Class table | Slot 2 in Fable.exe | Destructor called by its deleting destructor |
|---|---|---|---|
| CQ_HobbeCaveScript::CJamesCommentMarker | 0x012D5A5C | 0x00D90780 | ~CEntityScriptBase 0x00F35B40, at 0x00D90793 |
| CQ_HobbeCaveScript::CJamesCommentMarkerAdv | 0x012D5A78 | 0x00D90B00 | ~CEntityScriptBase 0x00F35B40, at 0x00D90B13 |
| CQ_TraderEscortScript::CInfectedBalverine | 0x012DF55C | 0x00E02920 | ~CEntityScriptBase 0x00F35B40, at 0x00E02933 |
| CV_MazeResearchScript::CHistoryBookcase | 0x012EE4DC | 0x00EA7B10 | ~CEntityScriptBase 0x00F35B40, at 0x00EA7B23 |
| CPersonalScript_EmptyScript::CLeader | 0x012F6450 | 0x00EF3ED0 | ~CEntityScriptBase 0x00F35B40, at 0x00EF3EE3 |

- All six functions are a single `ret`, so the game behaved the same. Only the address in the table was wrong.
- Nine rows also declared `virtual ~Class()`. The deleting destructors in Fable.exe call the base destructor directly, so none of the five classes has a destructor of its own in its source. The declared name had no address, and no plain link could have found it.

## Local class v. shared header

The rows keep their local classes, as agreed; the switch to the shared headers comes with the later unit kits. For each class I compared the declared virtual functions with the class in the shared header (engine/CQ_HobbeCaveScript.h, CQ_TraderEscortScript.h, CV_MazeResearchScript.h, CPersonalScript_EmptyScript.h):

- Both have exactly Main (private), Init (private) and GetParentScript (public, const), all virtual, and no destructor.
- The lines stand in another order in the headers. That changes no slot: all three override functions of CEntityScriptBase, whose order fixes the slots (1, 2 and 3).

## Tests

- All fourteen tests are new and run the row's own object. Each also compares the class table in the object, slot for slot, with the functions that Fable.exe has there.
- All pass with the kit's objects (logs/tests_run.txt). With the head's objects none passes: nine do not link and five fail at the table (logs/tests_head.txt).
- One instruction changed at a time (logs/changes.txt):

| Row | Changes | Rejected |
|---|---|---|
| 0x00D906D0 | 20 | 20 |
| 0x00D90770 | 1 | 1 |
| 0x00D90790 | 4 | 4 |
| 0x00D90A50 | 20 | 20 |
| 0x00D90AF0 | 1 | 1 |
| 0x00D90B10 | 4 | 4 |
| 0x00E02870 | 20 | 20 |
| 0x00E02930 | 4 | 4 |
| 0x00EA7A60 | 20 | 20 |
| 0x00EA7B00 | 1 | 1 |
| 0x00EA7B20 | 4 | 4 |
| 0x00EF3E20 | 20 | 20 |
| 0x00EF3EC0 | 1 | 1 |
| 0x00EF3EE0 | 4 | 4 |

## Checks

```
build: 14 rows proven, 0 renames, 14 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0 ; orphan check: 0 symbols lose their last address
strong-definition pre-check: 14 row objects, 56 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_SLOT_2: 14 owner objects: new rc=145 LNK2005/LNK1169 lines=10; HEAD rc=145 LNK2005/LNK1169 lines=10; gained 0
CALLTARGETS C_SLOT_2: 40 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 14 / 14 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_SLOT_2 14 rows, 0 not PASS
PKGATE C_SLOT_2 PASS
KIT_C_SLOT_2_PRECHECK_PASS
```

- In the fourteen new objects every function with an address is equal to it (logs/copies.txt).
- Class tables in the fourteen objects: 28 tables, 196 slots; each slot leads to the address that Fable.exe has in it.
- home_change.py --report: 14 rows measured, 14 unchanged. The output is in logs/home_report.log.
- Stage hash 890fde378b5b9b5f88401d71f01f4270600a4d41 (28 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: five script classes have their own Init in slot 2 of their table, and no destructor without an address`
- Body: `The tables of CJamesCommentMarker, CJamesCommentMarkerAdv, CInfectedBalverine, CHistoryBookcase and CLeader led to the Init of the base class; Fable.exe has the one of the class. Nine rows declared a destructor that Fable.exe does not have.`
