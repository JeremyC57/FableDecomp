# C_STRONG_2C: PKCDefaultFileManager.cpp of libpk as one unit, its map as a template

The 39 rows of 0x00C19F60-0x00C1B7D0 are one file now. The row of the constructor 0x00C1AC40 holds the unit, 38 thin rows include it. Their 37 unwind rows 0x012121E0-0x01212420 compile the same file. Every function keeps its bytes and its call targets. No asm, no volatile, no pragma, no `noinline` of its own, no new row.

**What was wrong at the head.** No function had wrong bytes. But eight rows wrote strong copies of functions that have their own home: `Find` 0x00C1AE50 in 0x00C1A070, 0x00C1A110, 0x00C1A370 and 0x00C1A870, `Insert` 0x00C1B720 in 0x00C1A510, `Remove` 0x00C1B7D0 in 0x00C1A370 and 0x00C1B1E0, `OpenFile` in 0x00C1B720, the destructor in 0x00C1B6B0. They are gone.

## Why this is one file

- **Order in Fable.exe.** The ordinary functions stand together from 0x00C19F90 to 0x00C1AC40, then only templates and functions defined in a class follow, up to 0x00C1B8A5. Compiled without `/Gy`, the twelve ordinary functions of the unit stand at the same distances as in Fable.exe. With `/Gy` the order of the sections behind them is not that of Fable.exe.
- **Traces.** Seven of the functions write `.\PKCDefaultFileManager.cpp` with a line number, `Push` and `Pop` write `libpk\PKCStaticQueue.h`, `Receive` writes `libpk\PKCMailbox.h`. No PDB covers libpk, so there is no object list to compare.
- **The map is a template in a header, no file of its own.** Its eight functions stand between those of PKCStaticQueue.h and PKCMailbox.h, behind the last ordinary function. In this file under `/Ob1`, `InsertFixup` and `DeleteFixup` come out as in Fable.exe only as templates. As `inline` functions or as ordinary functions of the file they differ.

## What needs reading

**/Ob1 for all 76 rows** (CATALOG_EDITS.tsv; old value `-` where the row had no CompilerFlags). Under `/Ob2`, which `/O2` sets, six of the 39 differ:

| function | Fable.exe | /Ob1 | /Ob2 |
|---|---|---|---|
| `~CRequestQueue` 0x00C1B2A0 | 104 bytes | equal | 115 bytes |
| `InsertFixup` 0x00C1B470 | 230 | equal | 463 |
| `DeleteFixup` 0x00C1B560 | 334 | equal | 659 |
| `CRequestQueue` 0x00C1B6D0 | 79 | equal | 103 |
| `Remove` 0x00C1B7D0 | 213 | equal | 200 |
| `PKCDefaultFileManager` 0x00C1AC40 | 337 | equal | 318 |

The other 33 are equal under both. Landed rows of other libpk files carry `/Ob1` already, for example 0x00C56D30 and 0x00C6E6A0.

**The map's names stay descriptive.** `PKCTRRedblackMap`, `CMapNodeAllocator` and the method names do not change; they only take the template form, with key `unsigned long` and value `SOpenFile*`. The template parameters are not provable from the bytes. New is `IMapNodeAllocator`, the interface behind the class table 0x012B2FC0 (two pure slots). `Release` 0x00C1B1E0 belongs to it, because it goes through slot 0.

**Two functions of `CRequestQueue` from strong to pick-any** (MAY lines by account A, HOME_CHANGE.tsv). Both are defined in the class now.
- 0x00C1B6D0, the constructor: by the bytes and by its position. As an ordinary function it is not written in place under `/Ob1`, and the manager's constructor 0x00C1AC40 comes out with 311 bytes instead of 337.
- 0x00C1B2A0, the destructor: by its position only. As an ordinary function all bytes stay equal, but it would stand among the ordinary functions; in Fable.exe it stands behind them.

Ten template functions also go from strong to pick-any; templates need no line. The destructor 0x00C1ADB0, the next point, has one all the same (MAY line by account A): the proof of its unwind row 0x012121E0 asks for it.

**0x00C1ADB0 is `~PKCMailbox<SFileRequest>`.** The head calls it the destructor of a `pair<CCharString, CScriptInfo>` (`~SPair_00c1adb0`, from a wrong manifest label). The two members are a `PKCSemaphore` at +0x1C and a `PKCCriticalSection` at +0x00, those of PKCMailbox.h. Fable.exe has no call of it; 0x00C1B2A0 holds the same work in place.

**`Receive` 0x00C1B030 returns the item by value.** The bytes are the same as with a pointer to the result as first argument; the class says what it means.

## Functions of Fable.exe without a row

The unit writes five more functions that stand in Fable.exe. All five are equal. None has a call or an address word there, because every use is written in place. They get no row here. The names are proposals, descriptive.

| address | bytes | name | reading |
|---|---|---|---|
| 0x00C1ADA0 | 9 | `PKCFileManager::PKCFileManager()` | stores the class table 0x012B2FB8 |
| 0x00C1AE00 | 4 | `CRequestQueue::GetMailbox()` | returns `this` + 0x14 |
| 0x00C1AE10 | 9 | `IMapNodeAllocator<Node>::IMapNodeAllocator()` | stores 0x012B2FC0, two pure slots |
| 0x00C1B1D0 | 9 | `PKCQueue<SFileRequest>::PKCQueue()` | stores 0x012B3084, four pure slots |
| 0x00C1B310 | 9 | `CMapNodeAllocator<Node>::CMapNodeAllocator()` | stores 0x012B30EC |

Not changed here: libpk/PKCStaticQueue.h says for 0x00C4BE80 that Fable.exe has no class table of the `PKCQueue` interface. It has; account A has the note, a small kit follows.

## Headers

- `libpk/PKCTRRedblackMap.h`: now the template, with its allocators. Bodies behind the new switch `FABLE_RETAIL_PKCTRREDBLACKMAP_BODIES`; the switch `_REMOVE` is gone.
- `libpk/PKCMailbox.h`: constructor, `Receive` and `Send` behind the new switch `FABLE_RETAIL_PKCMAILBOX_BODIES`.
- `libpk/PKCDefaultFileManager.h`: the part behind `_MEMBERS` has typed members, `CRequestQueue` with its two bodies and `GetMailbox`, and the declaration of `AsyncReadThread`. The parameter names of `QueueRead` are still the old ones (`size` is the offset in the file); changing them would change the text of rows outside the kit.
- The other 322 rows that read these headers see the same preprocessed text.
- The `noinline` of `OldestIndex` in PKCStaticQueue.h stays. It is not needed in this file under `/Ob1`; its other readers were not tried.

## Names and labels

Thirteen addresses change their spelling (RENAME.tsv, DESCRIPTIVE.tsv). Seven more rows keep their name and get right labels, for example 0x00C19F60 (`SetMemberConst_00c19f60`) and 0x00C1AFB0 (`sub_00c1afb0`). Wrong `Module` fields in the catalog are put right. Some file names still carry old wrong names, for example `CLandscapeBackgroundPatch_vectordeletingdestructor_00c1b6b0.cpp`; they stay.

Two new lines in TABLE_CHANGES.tsv bind the interface tables 0x012B2FC0 and 0x012B3084.

## Tests

- All 39 rows have a new test that links the object of the unit. They share rebuild/tests/00/c1/PKCDefaultFileManagerFixture.h, which account A committed before the kit (bb7293d9fb): every function the file calls writes a letter into a log and can throw; Win32 goes through the import table.
- The map is run on ordered trees of different sizes, with a second red-black tree written from the rules as reference, compared word for word.
- 370 wrong variants (logs/variants.txt): 87 for the other rows, all rejected. 283 for the eight functions of the map: every left/right, colour, comparison and rotation turned round and every statement left out, one at a time. 273 are rejected, 11 of them because they never end.
- **Ten variants are not rejected,** all in `DeleteFixup` at `w->Left->Colour = BLACK; w->Colour = RED;` and its mirror. The statements behind the rotation write both colours again, so the finished tree is the same. For these two statements only the comparison with Fable.exe speaks.
- The unwind rows keep their tests. 0x012122A4 uses the new node name in its test, 0x012121E0 names the right parent in its comment, and 22 unwind sources with a `// Flags:` line of their own get `/Ob1` there.
- Scripts in logs/control. Run lines, in the lane: `python3 var2c.py map`, `python3 var2c.py rest`, `python3 targets.py OBJ`, `python3 eh.py OBJ`, `python3 order.py OBJ`.
