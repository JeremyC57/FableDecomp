# C_USED_6: nine rows delete their UI actions as Fable.exe does, and the script definitions keep their path lists

Ten rows change their source, all proven by the builder on f4aa91f165. Their own functions were equal before and still are. What changes is one function that each row's object brings along and uses. No header changes.

## The faults

| Row | At the head | Now |
|---|---|---|
| 0x0042AA29, 0x0053DA30, 0x00540620, 0x00559230, 0x00559700, 0x0055A890, 0x0055EF00, 0x0056F615, 0x005791E5 | the object has its own `CCountedPointer<CAction>::DeleteData` 0x00429F43, which frees the action without running `~CAction` 0x0053FD00. The two lists of the action and its parameters are never given back | `DeleteData` is only declared, so the count block holds the address of 0x00429F43, which runs `~CAction` |
| 0x00CD3F50 `CScriptDefinitionManager::InitAndCompile` | the object has its own `vector<CWideString>::operator=`, which never makes room. With empty path lists it writes its second string to address 4 and crashes | the vector is the one of stlport/fable_containers.h; its `operator=` and `_M_insert_overflow` are byte for byte 0x00433DF0 and 0x00412330 |

- The nine rows get one line each: the switch FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY, which engine/CCountedPointer.h already has.
- 0x00CD3F50 is the draft of account C's copy research, tried and measured here. It sets switches that the shared headers already have. The row was claimed while the tests of the nine others changed, so the kit had to be built again anyway.
- **One function body stays in the source of 0x00CD3F50:** `__uninitialized_copy<const CWideString*>` 0x00433D8A, a specialisation under `#pragma optimize("s", on)`. Fable.exe has it as SIZE code, while the row is speed code. Without the specialisation the copy differs in 37 bytes (measured); with it the copy is byte for byte 0x00433D8A. It is the STLport text. Landed rows do the same with the same function template (0x00628000, 0x00627BE0), and so does engine/CEngineTextureMorph.h.
- No copy that was equal to its home is different now, and no new differing copy appeared (logs/copies.txt: every function that changed or is not equal, with its use). 0x00CD3F50 has 20 new small helpers of the shared header that have no address in Fable.exe; the row reaches none of them.
- One used copy still differs in form in seven rows, as at the head: the constructor `CCountedPointer<CAction>::CCountedPointer(CAction*)` 0x0042AA29. I read it line by line, and the tests now check all its three paths: an action, none, and no memory for the count block.
- Two more copies differ and are used by nothing in their objects, as at the head: `~CCountedPointer<CAction>` 0x00429B72 (six rows) and `list<CActionParam*>::push_back` 0x0042B646 (0x00540620).

## Tests

Each of the ten tests has a new part that runs the row's own object. All ten pass now, and all ten fail with the objects that the builder made from the head (logs/tests_on_both_objects.txt). What the tests checked before is still there.

**The nine rows with actions.** The test lets the row's function make its actions, takes the count block and ends the last reference.
- Each action gets 0 to 7 parameters of the types 3, 1, 4, 0, 1, 2, 1. Each parameter must be deleted once, in order and with flag 1, those of type 1 never, and the action is given back once.
- The sizes asked from `operator new`, the slots that get the actions, their order and types, and the number of references are checked as well.
- Seven rows run a second time with receivers that keep nothing, so that the actions end inside the row's function. The constructor 0x0042AA29 and `Reset` 0x005791E5 hand nothing on.
- The body of `~CAction` in the test is the source file of row 0x0053FD00, included.
- With the head's objects: "number 0, type 3, was deleted 0 times", in 0x0056F615 "the sound name was deleted 0 times".

**0x00CD3F50.** The whole function runs on path lists with room for 0 to 9 strings and 0 to that many old ones in them. The test checks the five and two paths and their order, the steps after them, every string made and given up, every block of memory with its size, and that the old memory is used again when it is large enough. With the head's object the first round, two empty lists, fails: strings are made where no room is. Without that check the same round ended in a write to 0x00000004.

**Planted mistakes** (logs/variants.txt): 574 changes in the machine code of the rows' functions and of the copies they use (jumps turned round, numbers and places changed, calls left out), 545 noticed, 46 of them because the test did not end in 10 seconds. The 29 others have no effect that the row can show:
- 0x00540620 (3): a list node one byte larger, and two zeros that are written and never read.
- 0x00CD3F50, own function (25): 19 lie in code that no run can reach, because the two local lists are always full at the second, third and fifth path and at the second compile path, and never at the fourth. 6 change the flag "at the end" to false, which then copies an empty rest.
- 0x00CD3F50, `operator=` (1): a zero in the place of an empty tag object, which nobody reads.
- `_M_insert_overflow` and the two `__uninitialized_copy` of 0x00CD3F50 were left out: they are byte for byte their homes, which have tests of their own.

## Checks

```
build: 10 rows proven, 0 renames, 10 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 10 row objects, 22 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_6: 10 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 0
CALLTARGETS C_USED_6: 151 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 10 / 10 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_6 10 rows, 0 not PASS
PKGATE C_USED_6 PASS
KIT_C_USED_6_PRECHECK_PASS
```

- Stage hash fc634e7855ae0b477f8ebe5bb82a4b5af825e80e (20 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files.

## Landing

- Queue subject: `land: UI actions are deleted whole and the script definitions keep their path lists`
- Body: `Nine rows that make UI actions brought a deleter that frees an action without its destructor, so its lists and parameters stayed behind; they use the one of Fable.exe now. The script definition manager brought a vector assignment that never made room for the paths and crashed on empty lists; it is the shared one now, equal to Fable.exe.`
