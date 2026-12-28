# Order model: which template instance stands at which address

For functions of one shape that differ only in a template argument (tree iterators, pair constructors, ...), that nothing in Fable.exe
refers to and that no PDB can name (both PDBs were built with another standard library).

## What goes in
1. The source order of the file. `ghidra_out/fablewin_obj_functions.tsv`, the lines of the object, sorted by address. The debug build
   appears to keep the order of the source; Ego_r does not (it is ordered differently).
2. The uses. For every function of the file that touches the containers: which container, and which use (find, begin/end loop, `*it`,
   insert, operator[], erase(key), clear). Taken from the landed rows and the calls in Fable.exe, not guessed.
3. The class with its container members in the order of the engine header, and the same typedefs.

## How
- One small .cpp: the class, then one short function per real function, in the source order, with only the container uses in it.
- The row's own library header (`stlport/fable_map.h`) with the bodies visible (insert, hinted insert, erase by key, distance), and the
  optimisation of the retail object (here size mode). Compile with the VC7.1 of the lane.
- List the code COMDATs of the object in object order (section order = the order the compiler wrote them; the linker keeps it).
- Lay the list beside the addresses. Fixed points are the functions that already have a proven name, and bodies whose size or copied
  bytes allow only one type.
- Repeat with two or three other source orders. What stays the same in all of them is a property of the compiler; what moves with the
  source order is only as good as the source order.

## What it can show
- Which functions belong together in one group and in what sequence. Seen here: `++` of a type that is only used through an inlined library
  body stands early, before that type's `__distance`; `++` of a type that is stepped in a normal function stands late.
- Within one kind (`--`, pair copy constructors) the types came in the order in which the iterator class is first used in the source.
- Contradictions: a named function that falls elsewhere than the model says makes the model wrong.

## What it cannot show
- It is not the original source. A missing use, or an extra one, moves functions.
- An instance that an earlier object of the link already supplies is not in this place in the game, although the model writes it.
- Equal bodies stay equal: there is no byte that proves the type. The names are descriptive and are not counted as proven.
- The plain order "all functions of the tree class" is NOT the order of the iterator operators; do not carry one over to the other.

## Example (C_SHARED_3, tc_inventory_trade.obj, 005b1546 to 005b19c0)
Four source orders tried. Held in all four: 005b1546 `++` CList*, 005b167f `++` pair<long,long>. Only in FableWin's order: 005b16e8, 005b172e and
the four `--` 005b198d to 005b19c0. Fixed points met: 005b155a, 005b157d, 005b1653, 005b16ff. Not reproduced: the model writes one more `++` and `--`
(map<CComponent*, long>) and two more pair copy constructors.
