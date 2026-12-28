TITLE='the undead fellow of the empty personal script on the shared classes, 1 row'
SUBJECT='the undead fellow of the empty personal script stands on the real script classes (1 row)'
BODY='CPersonalScript_EmptyScript::CUndeadFellow::Main had script, thing and predicate classes of its own, so that four class tables were short or had wrong slots. It stands on the shared headers now, with the budget inliner that other landed script functions use, and the deleting destructor of the spawned function comes out as Fable.exe has it.'
PROBLEM='The row wrote the entity script, the script thing, the two predicates and the empty script as classes of its own, and the copies and tables it emitted were those of these classes.'
WHAT={}
ITEMS=['''**No header changes.** The class CUndeadFellow stands in engine/CPersonalScript_EmptyScript.h already, behind the landed switch FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES, with Init and Main private and the members of Ego_r.pdb. The row sets that switch.''',
'''**The devices, each measured alone.** Own function: 1003 bytes in Fable.exe. "Copies" are the other functions the object emits.

| Taken out | Own function | Copies |
|---|---|---|
| `/d2vol8` | 791 | 7 change |
| `#pragma optimize("g", on)` | 1679 | 14 change |
| both, and `/Og-` (plain /O2 /Oy /W3) | 1019 | 18 change |
| the forceinline ~CPredicate_And of two terms | 983 | one more: ~CPredicate_And |
| the specialised CSpawnedFunc1 constructor under inline_depth(0) | 1047 | ~CSpawnedFunc1 more, ~CSpawnedFuncBase gone, ??_GCSpawnedFunc1 30 instead of 40 |
| inline_depth(1) behind that constructor | 1003 | ??_GCSpawnedFunc1 30; the same with inline_depth(0) or inline_depth(2) there |
| the declaration between inline_depth(1) and the reset | 1003 | ??_GCSpawnedFunc1 30, ~CSpawnedFunc1 more |
| inline_depth(0) at the first, second or third return after the wait | 1148, 1159, 1150 | none |

The three switches CLEVELSCRIPTBASE, CDEFSTRINGTABLE and DEF_CLASS_BASE of the first draft changed nothing and are not in the row.''',
'''**The declaration between the two pragmas** is the forward declaration of CPersonalScript_EmptyScript. As measured, the deleting destructor of CSpawnedFunc1 is compiled with the inline_depth that holds at the first declaration behind the constructor; with a reset straight behind inline_depth(1) that state never counts. The kind of declaration does not matter (two forward declarations of other classes, one prototype and this one give the same object). Its home 0x00EF8D00 has the 40 bytes.''',
'''**Two copies stay as they are at HEAD: open work.** They are used by the class tables, differ from their homes, and the row at HEAD has them already with the same bytes. HEAD has five such copies, the kit two.

| Home | Function | Bytes, home and copy |
|---|---|---|
| 0x00CDF160 | deleting destructor of CIsThingAlive | 45, 30 |
| 0x00EF5B80 | deleting destructor of the three-term CPredicate_And | 53, 75 |''']
TESTS='The test is written anew and links the row; the old one ran a copy of the body. The game, the texts, the predicates, the spawned function and the handle are stand-ins that note what they are given, and each run is compared as one line with the end of every object in its order. The copy and the end of a script thing are those of the row, so the reference counts are real: Me is held once more by the spawned function, and each counted block that ends is freed exactly once. Nine runs: every return, a handle that is valid at the start, no memory for the spawned function, and a missing marker. 36 controls, each with one error in the row or in a shared class, all fail.'
COMMENTS='The note "inline-depth, most likely never written by retail" is replaced by five Inline-budget lines that name each device, its place and the size without it.'
TOP='''**On top: what needs reading**

- **Two used copies that differ from their homes stay OPEN WORK**: 0x00CDF160 and 0x00EF5B80. HEAD has the same two.
- **Flags**: `/Og- /d2vol8` with `#pragma optimize("g", on)`, the landed form of 0x00CE15E0. Pragmas on inline_depth at five places of the row; no header change.

'''
OPEN='''- The two used copies above.
'''
FROM=', from the open tables'
SLOTLINE=''
