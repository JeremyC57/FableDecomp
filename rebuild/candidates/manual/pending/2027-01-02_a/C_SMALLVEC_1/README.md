# C_SMALLVEC_1: the functions of three small vectors have their names from FableWin.pdb, and each vector is one unit

Eight rows, and one switch in the shared header engine/CSmallVector.h, off by default. Six functions change their name. No compiler flag changes. All eight tests are new.

## Read this first

- **The bytes of the functions of one vector are equal, so the choice between their names rests on the order of the functions.** The files say so. Nothing in Fable.exe calls them.
- **Two landed names change places:** 0x0066C000 is `Clear` and 0x0066C150 is `~CSmallVector`; it was the other way round. Every copy in other objects is equal under the new homes (see "The copies").
- **The order holds only for the destructor of the original.** FableWin.exe has a destructor that calls `Clear`; engine/CSmallVector.h has one with the body itself. The new switch gives the form of the original.

## Names

| Address | Was | Is | Object in FableWin.pdb |
|---|---|---|---|
| 0x0044C160 | `CThingComponentSet_dtor` | `CSmallVector<CThingComponentSet::CEntry, 8>::Clear` | definition_manager.obj |
| 0x0044F6A0 | `CThingComponentSet_dtor` | `CSmallVector<CThingComponentSet::CEntry, 8>::~CSmallVector` | the same |
| 0x00A7BF70 | `CThingComponentSet_dtor` | `CSmallVector<const CANavQuadTreeNode*, 8>::Clear` | lib_nav_quad_tree.obj |
| 0x00A7DAD0 | `~CSmallVector` | unchanged | the same |
| 0x00A7DAF0 | `Clear` | `clear`, the public one | the same |
| 0x0066C000 | `~CSmallVector` | `CSmallVector<NAnimationEvents::CEvent, 32>::Clear` | tc_sound_player.obj |
| 0x0066C150 | `Clear` | `~CSmallVector` | the same |

All names are in one PDB only, FableWin.pdb. The comment of 0x00A7DAD0 said that no PDB lists the function and that it has 28 bytes; both were wrong (it has 26).

## The order

logs/order.txt: each vector compiled in five forms (explicit instantiation in two orders, plain use in three).

| Destructor | Order that VC7.1 writes, the same in all five forms |
|---|---|
| `{ Clear(); }`, as in FableWin.exe | `Clear`, `~CSmallVector`, `clear` |
| body written out, as the header has it without the switch | `~CSmallVector`, `Clear` |

- **Navigation vector:** Fable.exe has three functions with these bytes among those of lib_nav_quad_tree.obj: 0x00A7BF70, then 0x00A7DAD0 and 0x00A7DAF0 one behind the other, before `resize` 0x00A7DB10.
- **Component entries:** 0x0044C160, 0x0044F6A0 and 0x00450BA0. The last is `~CThingComponentSet`, known from its caller 0x00454B4C.
- **Events:** 0x0066C000 and 0x0066C150. Here only the order speaks. The object of 0x0066B370, compiled with that destructor, has the two in the same order (logs/order_0066b370.txt), but it does not fit Fable.exe everywhere: `size`, `allocate` and `operator[]` of its vectors stand elsewhere.

## The units

Each vector is one file, with the other functions as thin rows: 0x00A7BF70 with 0x00A7DAD0 and 0x00A7DAF0, 0x0044C160 with 0x0044F6A0, 0x0066C000 with 0x0066C150. The functions of a unit come from one object of FableWin.pdb. The object of each unit has them in the order of Fable.exe.

## The header

`FABLE_RETAIL_CSMALLVECTOR_CLEAR_CALLS`: the destructor calls `Clear`, and the public `clear` calls `Clear`. Only the three units set it. It needs FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE, which has the body of `Clear`, and stops with an error beside FABLE_RETAIL_CSMALLVECTOR_CLEAR_OUTOFLINE_ONE.

Proof (logs/header_reach.txt): 2,732 landed rows reach the header, through 2,994 files (head ede910d91a, the same as the build). Preprocessed with the header of the head and the new one, 0 differ. With a class planted in the header only 77 differ, and the reason was measured: of the other 2,655 rows none has a chain of includes to the header that is free of conditions. Two headers include it: engine/NAnimationEvents_CManager.h without a condition, and engine/CThingComponentSet.h only with FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES.

## The copies

logs/copies.txt: 176 landed rows compiled, all that change with the planted class or name `CSmallVector` themselves. They hold 72 copies of the seven functions; 0 differ from the address that the name has after the kit, and nothing in their objects refers to them.

- **0x006FB8F0** (`std::swap` of two entries of the event map) is in the kit for this reason. Its local class gave a `~CSmallVector` of 10 bytes, without the two stores. B_OWN_1 had accepted it as a harmless copy. On the shared headers, like its neighbours 0x006FB9C0 and 0x006FBAE0, the function is equal (102 bytes) and the copy too.
- **Equal to `~CSmallVector` 0x0066C150, by name:** the copies in 0x006FB8F0, 0x006FBFD0, 0x006FC070 and 0x006FCEA0.
- **Equal to `Clear` 0x0066C000, by name:** the copies in the same four rows.

## For the reviewer

- The four lines of rebuild/oracles/link_order_first.tsv with 0x0066C000 before 0x006FB8F0, 0x006FBFD0, 0x006FC070 and 0x006FCEA0, for `~CSmallVector`, are not needed any more and can go after the landing. No other list in rebuild/oracles names this exception.
- 0x00450BA0 stays as it is. Its question (a thin row of 0x00454B4C) is on the list for later.

## Tests

Seven tests run the function on a vector with and without a block, and check that the block goes back once, before the members are cleared, and that nothing else changes. The one of 0x006FB8F0 swaps entries of several sizes, an entry without events and an entry with itself, and counts the blocks. None links without the object (logs/selflink.txt).

logs/variants.txt: 79 planted mistakes, one instruction at a time, 78 rejected. The other one is in 0x006FB8F0 at +46: a jump for the case that the local copy and the second entry are the same object, which cannot happen.

## Checks

```
build: 8 rows proven, 6 renames, 8 leafeq, 6 self respells, 9 table lines, 3 predicted moves (tracker check: matches (3 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 8 row objects, 3 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_SMALLVEC_1: 8 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=3; gained 0
CALLTARGETS C_SMALLVEC_1: 11 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 8 / 8 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_SMALLVEC_1 8 rows, 0 not PASS
PKGATE C_SMALLVEC_1 PASS
KIT_C_SMALLVEC_1_PRECHECK_PASS
```

- The strict run prints WARN STANDIN_LEAF for the six renamed rows, because the catalog of addresses still has their old names. It stops nothing.

- home_change.py --report, both directions: 8 rows measured, 5 unchanged, 3 from strong to pick-any (0x0044C160, 0x0044F6A0, 0x00A7BF70, all members of a class template, so without a line), none from pick-any to strong. None of the three has an exception frame, so none is the parent of an EH funclet row. logs/home_change.txt is a second run: the one inside the build ran before the worktree was clean again, so three objects of the head could not be compiled and it said "3 not measured".
- pk_all.py and strongdef_check.py by hand before the build: no copy differs, 0 clashes. logs/prebuild.txt.
- Stage hash d07d1d03a47bc7ff229e907d8c72aa77966a360b (17 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: the functions of three small vectors have their PDB names, and each vector is one file`
- Body: `Clear, ~CSmallVector and clear of the vectors of component entries, navigation nodes and animation events have the same bytes; their names now follow the order of the functions, measured with the destructor that FableWin.exe has. Two landed names change places. The swap of two event entries uses the shared headers, so its copy of the destructor is equal and needs no exception any more. Eight tests run the rows' own objects.`
