# C_CARRAY_1: lists of lists in three particle renderers grow through the same functions as in Fable.exe

Three rows, all proven by the builder on 33abffbdde: 0x00AFCC30 `CPSCRenderSprite::PreparePrimitives`, 0x00B03CA0 `CPSCRenderMesh::PreparePrimitives`, 0x00B1F200 `CPSCDecalRenderer::PreparePrimitives`. Every own function keeps its bytes and call targets. Every copy of another function in the three objects that has a known address is equal to it now, in bytes and call targets. No name changes, no new row, no asm, no volatile, no new compiler flag, no table line. One shared header gets one switch, off by default.

**What to read first**

- **The fault.** `vector<CArray<long> >::_M_fill_insert` (home 0x00AFE7C0) in these objects moved the lists behind the insert position by copying their three words. Afterwards two lists share one block of memory, or a list points to a block that is already freed. Fable.exe moves them with `operator=` 0x00454886.
- **The game does not reach it through these three functions.** They call `resize` only, which inserts at the end, where nothing is moved. The copy is pick-any, so another caller could get it in the link.
- **The test shows both.** On the head's objects an insert with room gives 475 wrong results in 3,000 random cases (on 0x00AFCC30's object, counted once by a changed test that is not in the kit: a pointer to a freed block in 344, a shared block in 171, both in some); resize to a smaller or larger size and insert without room give none. On the new objects nothing is wrong (logs/head_objects.txt).
- **The specialization of `std::_Construct` for `CArray<long>`** in engine/CArray.h is a way to keep the copy constructor out of line in two functions. It is no fact about the original text. It does what the general template does, because `CArray<long>` is a `vector<long>` without members of its own. Rows without the switch do not see it.

## What changes

At HEAD each of the three objects has the same six differing copies. Cause: the rows need `/d2inlT1537` (0x00AFCC30, 0x00B03CA0) and `/d2inlT1156` (0x00B1F200) for their own function, and the same budget expands the helpers into each other.

| Home | Function | HEAD | Now |
|---|---|---|---|
| 0x00AFE7C0 | `vector<CArray<long> >::_M_fill_insert` | 795 bytes, **other behaviour** | 308, equal |
| 0x00AFE910 | `vector<CArray<long> >::resize(n, x)` | 165 bytes | 98, equal |
| 0x00AFE6F0 | `vector<CArray<long> >::_M_insert_overflow` | 617 bytes | 203, equal |
| 0x00440F00 | `vector<long>::_M_fill_insert` | 481 bytes | 276, equal |
| 0x00AF7910 | `vector<CArray<long> >::erase` | 134 bytes, no caller in the object | not in the object, called outside |
| 0x00AF72D0 | `__copy<CArray<long>*>` | 74 bytes, no caller in the object | not in the object |

- New in the objects and equal to their homes: 0x00AFE530, 0x00AFE5C0, 0x00AFE4B0, 0x00AFE660, 0x0043DF80. `_M_clear` 0x00AFE6B0 was equal and is called outside now.
- Besides these, 13 unused helpers without a known address go, four unused ones come and one unused one changes (`uninitialized_fill_n`, 135 to 26 bytes). Nothing in the objects calls one of them.
- Every other function of the three objects is as at HEAD. The full list, function by function, is logs/functions.tsv.

**The switches.** Each row sets eleven; ten exist already. I left each one out in turn: the own functions stay equal every time, and at least one copy that is in use differs in all three rows (logs/ablation.txt).

## The header

engine/CArray.h, `FABLE_RETAIL_CARRAY_LONG_GROWTH`, off by default, agreed by main:

- `erase` 0x00AF7910 and `_M_clear` 0x00AFE6B0 of `vector<CArray<long> >` are declared only.
- `std::_Construct` for `CArray<long>` as above: 0x00AFE5C0 and 0x00AFE4B0 expand the vector's copy constructor, 0x00AFE7C0 and 0x00AFE6F0 call it at 0x00514160.
- The existing copy constructor block of `FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32` is read with either switch. Its text is unchanged.
- **Inline control:** that block holds `#pragma inline_depth(1)` and, right behind the one constructor, `#pragma inline_depth()`, both between `#ifdef _MSC_VER` and `#endif`. They are balanced and were there before. Without them 0x00AFE6F0 has 305 bytes for 203 and 0x00AFE7C0 394 for 308; nothing else with a known address changes (logs/ablation.txt, line DEPTH).

**Header proof** over every row whose source or test reaches CArray.h through any number of headers, comparing the preprocessed text:

| Rows | How found | Differ |
|---|---|---|
| 30,570 | the builder, three include levels | 3, the rows of this kit |
| 1,324 | deeper levels | 0 |
| 1,595 | includes that the builder's search pattern does not match | 0 |

Control: with a marker line in CArray.h the second group shows 99 rows that read the header (logs/HEADERS_DEEP.txt). I made no such control for the third group.

## Tests

The three tests keep HEAD's model test of `PreparePrimitives` with every check. It stands in a namespace of its own, its lists have an allocator type of their own, and its `main` is a function now. Behind it, new: 3,000 random cases on **the row's own object**, `resize` to a smaller and a larger size and `_M_fill_insert` at any position with and without room. They check the contents, that every list has a live block to itself, that a write into one list shows in no other, and that no block is lost or freed twice. The test supplies `operator=`, `erase` and `_M_clear`, which the objects call outside.

- 21 wrong variants, seven per row, all rejected (logs/WRONG_VARIANTS.txt).
- The own functions `PreparePrimitives` are still tested on HEAD's model and not on the object. Their bytes did not change.

## Checks

```
3d: orphan_check rc 0
KIT_TESTS C_CARRAY_1 3 rows, 0 not PASS
OWNLINK C_CARRAY_1: 3 owner objects: new rc=145 LNK2005/LNK1169 lines=3; HEAD rc=145 LNK2005/LNK1169 lines=3; gained 0
strong-definition pre-check: 3 row objects, 120 self hits compiled, 0 clashes, 22 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
CALLTARGETS C_CARRAY_1: 399 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
PKGATE C_CARRAY_1 PASS
56778 rows read; orphans: 0
KIT_C_CARRAY_1_PRECHECK_PASS
strict leaf + headers: 3 / 3 MATCH or RELOCATION_MATCH with PASS
```

Stage hash 8f7982e89ff34f2c8d4749f1dec22f6851fb085a (sha1 over path and sha1 of the 7 files in FILES.tsv).

**Known and not from this kit**

- Step 7b: the link of the owners fails with the same three lines at HEAD and now; gained 0.
- The target check names one stand-in: 0x00B1F200 calls `ClearDecal` 0x00AF5430 with `struct _List_iterator`, the PDBs have `class`. That is so at HEAD too; descriptive_names.tsv has the `struct` form for 0x00AF5430. Nothing is changed here.
- The strict step warns that engine/CPSCRenderMesh.h exists and 0x00B03CA0 has its own class. That is so at HEAD (HDR_AS_HEAD.txt).

**Not checked:** the full link and the game itself. Functions without a known address cannot be compared with Fable.exe; the ones that this kit adds or changes have no caller. tables.py was not run, because no name changes; logs/functions.tsv compares the objects instead.

## Other rows that hold these functions

I searched the older full object set (lp5) for every function of the table above and compiled the 14 rows it names again at this head (logs/holders_at_head.txt). None of them copies the lists word by word any more. Two rows still hold another form of two helpers: 0x00AFE6F0 and 0x00AFE7C0 have `__uninitialized_copy` with 46 bytes (home 0x00AFE5C0, 115) and `__uninitialized_fill_n` with 42 (home 0x00AFE4B0, 127). They call the copy constructor 0x00514160, which the homes expand; that is the same work, read from the call lists and not run. These four copies are in LEFT.tsv. This kit does not touch those rows.

This kit cures the twelve lines of C_ONE_LEFT3's LEFT.tsv for its own three rows.

## Landing

- Queue subject: `land: lists of lists in three particle renderers grow without sharing memory`
- Body: `The copies of vector<CArray<long> >'s growth functions in PreparePrimitives of the sprite, mesh and decal renderers equal Fable.exe now. The old copy of _M_fill_insert moved lists word by word, so that two could share one block; the three functions themselves never insert in the middle. One switch in engine/CArray.h, off by default. Each test runs the growth functions of the row's own object. No own function changes a byte.`
