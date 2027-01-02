# C_NAMES2_3: seven functions of one list are one file, and two `_S_minimum` have their own names

Nine rows and two shared headers. Eight functions change their name; 0x0041C7E0 keeps its name and takes its body from the shared header. All nine tests are new and run the row's own object.

## Read this first

- **Each address keeps a function of its own.** Nine addresses have a function before the kit and nine after it. 0x0092B2B0 is the file, the other six list functions are thin rows of it, and its object has a function for each of the seven addresses. 0x0092B270 and 0x0092B290 have the same bytes and stay two functions. 0x0041C7E0 and 0x00AD01F0 too. No call gets another target.
- **The bytes do not decide the names.** None of the seven list functions, nor 0x00AD01F0, has a caller or a stored address in Fable.exe. The list comes from FableWin.pdb: ai_state_group_apprentice_hero.obj has `size()` of `list<CThingGameObject*>`, and the seven stand behind a function of that object, 0x0092B110, in the order in which VC7.1 writes them.
- **0x00AD01F0 is paired by order only.** Three such functions stand in lib_3d_quadric_optimiser_internals.obj: 0x00ACF450, 0x00AD01F0, 0x00AD0250. Three trees are copied there, in 0x00AD3A10, 0x00AD4210 and 0x00AD5920. VC7.1 writes both groups in the same order, so the second of the three belongs to `map<unsigned long, float>`. The other two have no row.
- **Two homes go from strong to pick-any:** 0x0041C7E0 with your MAY line, and 0x00AD01F0, a member of a class template now, which needs none. None goes to strong.

## Names

| Address | Was | Is |
|---|---|---|
| 0x0092B2B0 | `size` of a list with a made-up element | `std::list<CThingGameObject*>::size() const` (FableWin.pdb) |
| 0x0092B230 | constructor of an iterator, made-up element | constructor of the `const_iterator` of that list |
| 0x0092B240 | `operator++`, made-up element | the same of that `const_iterator` |
| 0x0092B250 | `begin`, made-up element | `begin() const` of that list |
| 0x0092B260 | `end`, made-up element | `end() const` of that list |
| 0x0092B270 | `__distance`, made-up element | `std::__distance` of that `const_iterator` |
| 0x0092B290 | `__distance`, made-up element | `std::distance` of that `const_iterator` |
| 0x00AD01F0 | `_Rb_tree_node_base::_S_minimum`, the name of 0x0041C7E0 | `_S_minimum` of the tree of `map<unsigned long, float>` |

All but the first are descriptive, because no PDB has STLport (DESCRIPTIVE.tsv, seven lines). MANIFEST_RELABEL.tsv gives the eight rows their names in the list of addresses; seven of them were `FUN_<address>` there.

## Headers

- **stlport/fable_containers.h, FABLE_RETAIL_STLP_LIST_NODE_CTOR**, off by default, set by 0x0092B2B0 only. Three `#ifdef FABLE_RETAIL_STLP_VSYNC_LIST` also take the new switch. They give the constructor of the iterator the type `_List_node<T>*`. The landed rows 0x009F77F0 and 0x009F7810 have this name, `PAU?$_List_node@...@1@`, for the same reason.
- **stlport/fable_map.h, FABLE_RETAIL_STLP_TREE_SMINIMUM**, off by default, set by 0x0041C7E0 and 0x00AD01F0 only. It gives `_S_minimum` of the node base and of the tree their bodies.
- **The source of these two bodies are landed rows, not a copy of STLport.** I have no STLport 4.6 here. 313 landed rows have the two lines as they stand in 0x00835140:

```
static _Base_ptr __cdecl _S_minimum(_Base_ptr __x) { while (__x->_M_left != 0) __x = __x->_M_left; return __x; }
static _Link_type __cdecl _S_minimum(_Link_type __x) { return (_Link_type)_Rb_tree_node_base::_S_minimum(__x); }
```

- **Both switches of one header in one file** (logs/log_combo.txt, the older switch's rows and tests):
  - List: 6 rows and 1 test, 0 functions differ. The test of 0x009F73C0 could not be measured; its compile takes longer than the 150 s that the script allows, also at the head.
  - Tree, with FABLE_RETAIL_STLP_TREE_COPY_CTOR_SMINMAX: 2 rows, and both compile; the declaration does not stand twice. In 0x0053CB9B two copy constructors change (116 to 121 bytes), because VC7.1 now expands `_S_minimum` in them. No file sets both switches, and none of those rows should.
- Header proof: 38935 landed rows in 42517 files, preprocessed with the header of the head and the new one: 0 differ; with a class planted in the header: 25450 differ.

## 0x0041C7E0 in the link

The name has unused copies in 21 landed rows outside the kit; 20 are equal to the home. The one in 0x0045D7FE differs (16 bytes, size code), as before this kit. link_order_first.tsv has the line for it, and the home stands first in link_order.txt (line 640, 0x0045D7FE line 2619). No line goes or comes. The ship script stops once for this copy ("48 definers, 46 identical"): the two that differ are this one copy, read once for 0x0041C7E0 and once for 0x00AD01F0, which had the same name at the head. The check says of it: identical to that row's own copy at the head, and unreferenced. Before the kit the home was strong and won in any order; now it wins because it stands first. order_link.py with the pair 0x0041C7E0:0x0045D7FE reports nothing wrong. 0x00AD01F0 has no copy in another row.

Added by account A after the first landing stopped here: the copy has the same behaviour as the home, shown by 300 emulator runs of both (DIFFCOPY_OK.txt, logs/smin.txt).

## Tests

The nine are new and run the row's object; none links without it (logs/selflink.txt). Each call also checks the stack and the registers that the caller must find unchanged.

logs/variants.txt: 53 planted mistakes, one instruction at a time, 51 rejected. The two left are the same one in 0x0041C7E0 and 0x00AD01F0, at +0xF: a filler instruction whose result the next one overwrites.

## Checks

```
build: 9 rows proven, 8 renames, 9 leafeq, 8 self respells, 8 table lines, 6 predicted moves (tracker check: 4 mismatches, 0 agree->open (FINDINGS.tsv)), 0 lines left
--headers: 38239 includers of 2226 headers, 9 differ
3d: orphan_check rc 0
orphan check: 7 symbols lose their last address
strong-definition pre-check: 9 row objects, 21 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
new-self check (S2_CST-2): 10 new selves (0 homes define no copy, 0 anonymous-namespace), 87 candidate objects read (49 landed compiled, 0 not compilable), 48 define the self: 46 identical pick-any copies, 0 T3 pick-any debt, 2 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
OWNLINK C_NAMES2_3: 9 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=2; gained 0
CALLTARGETS C_NAMES2_3: 0 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 0 objects, 0 bad
strict leaf + headers: 9 / 9 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_NAMES2_3 9 rows, 0 not PASS
PKGATE C_NAMES2_3 PASS
alignment: 9 rows, 0 differ
KIT_C_NAMES2_3_PRECHECK_PASS
```

- logs/copies.txt: 428 landed rows whose own text names `_S_minimum` or a list of game objects, compiled at the head.
- home_change.py --report, both directions: 9 rows measured, 7 unchanged, 2 changed, 0 not measured. logs/home_change.txt.
- EXPECTED_MOVES.tsv was written before the build, from the names. logs/moves_expected.txt is that list, logs/moves_tracker.txt is what the tracker printed: the two lists are equal.
- Stage hash 174858773d70c17e823d16141fe137be127fb7ce (20 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- self_symbols.tsv keeps its old lines of 0x00662820 and 0x009C7EF0. They come in C_NAMES2_5; the builder takes a row only when a file of it changes.
- 0x0041C800 `_S_maximum` is the same case as 0x0041C7E0 and is not in this kit.
- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: seven functions of the list of game objects are one file, and two _S_minimum have their own names`
- Body: `The seven functions had made-up element types, one in each row. FableWin.pdb has size() of this list in the object where they stand. _S_minimum of the node base is inline now, and 0x00AD01F0 has the name of its tree. Nine tests run the rows' own objects.`
