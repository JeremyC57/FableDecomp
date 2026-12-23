# C_SORTFAM_1: 59 rows, nine STLport sort families take the names of their instantiations

Account C link-first kit, plan C7 (link_first/agents/C/plans/C7), group SORT_FAMILIES and the container lines of the same rows. Names only: every row's own function keeps its bytes. No shared header changes.

**Version 2.** Account A read the first version and sent two rows back, 0x00A73770 and 0x00A73790. Each had a new local CCompareString and kept a made-up class (`CVectorMap_T_20_00a73770`, `CVectorMap_T_00a73790`). Both are now explicit instantiations of CVectorMap::Sort from engine/CVectorMap.h, as the landed 0x004CD650, with CCompareString from engine/CSymbolMap.h, and they have their PDB names. The other 57 rows are byte for byte those of the first version.

**Problem.** The functions of one sort call each other: sort, introsort loop, partition, insertion sort, heap. Here they stood under local words (`_Push_heap`, `SFloatLess`, a struct `Element12`), so a caller and the function it calls had two names, and a link could not join them.

**Fix.** Each function gets the name the compiler gives the STLport 4.6 template for the element and the comparator of its family. In 47 rows the local template and element models are gone: the row includes the shared STLport header and the element's shared header, sets opt-ins that exist already, and instantiates the function explicitly (new comment line `Form (link names)`). The other 12 keep their local template text and only take the PDB's words (std::pair and std::less are structs there).

| Family (element, comparator) | Name in a PDB |
|---|---|
| pair<CCharString,CSymbolMap::CSymbolInfo>, CCompareString | sort_heap 0x009E7950: Ego_r.pdb, FableWin.pdb |
| pair<unsigned long,C3DHelperPoint>, CKeyPairCompareLess | sort 0x00A35150, sort_heap 0x00A338C0: FableWin.pdb |
| pair<unsigned long,C3DDummyObject>, CKeyPairCompareLess | sort_heap 0x00A339A0: FableWin.pdb |
| pair<CCharString,C3DHelperPoint>, CCompareString | sort_heap 0x00A719A0: FableWin.pdb |
| pair<CCharString,C3DDummyObject>, CCompareString | none; one row, 0x00A6F6F0 |
| float, less<float> | none |
| pair<unsigned long,unsigned long>, less | none |
| pair<unsigned __int64,bool>, CKeyPairCompareLess | none |
| pair<unsigned __int64,CANavQuadTreeNode*>, CKeyPairCompareLess | none |

55 rows change their own name, four only a callee's (0x009E6C80, 0x00A35310, 0x00A35330, 0x00A81BC0). Two of the 55 are the containers that call their sort: 0x00A73770 is CVectorMap<CCharString,C3DHelperPoint,CCompareString<C3DHelperPoint> >::Sort, 0x00A73790 the same with C3DDummyObject.

0x00A34150 keeps local text with two helpers that no PDB has, `__unguarded_linear_insert_in_place` and `__copy_backward_in_place`. The names are descriptive (the row had `Unguarded` and `CopyBackward`) and stand for STLport's `__unguarded_linear_insert` and `__copy_backward`, which retail expanded in place there. The row's function calls neither; its object holds one unused pick-any copy of each, at no retail address.

In two rows that keep their own name the `// Leaf:` comment is completed or new: 0x00A35330 had a short spelling, 0x00A35310 had none.

**Evidence.** Seven of the 55 names are in a PDB: five sorts, as in the table, and the two CVectorMap::Sort (FableWin.pdb has the symbols in lib_physics_mesh_2.obj, Ego_d.pdb the functions). The other 48 are the instantiations that the same family needs: function by its shape, element and comparator from the map the family sorts. They are plain standard library names, so they get no line in descriptive_names.tsv (GOTCHAS, 2026-12-07); the tracker counts them as agree_std, not as PDB names.

**Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 59 are equal. This is a stronger check than the plan's `source_a` column, which only says that the relocations could be mapped.

**Counts.** 107 edit lines of plan C7 are done; by the plan's own count they close 66 entries.

**Selection changes (step 7d).** 31 rows change from a strong definition to a pick-any one: 0x009E67C0, 0x009E7060, 0x009E7950, 0x00A31410, 0x00A323D0, 0x00A32440, 0x00A32500, 0x00A329B0, 0x00A32A70, 0x00A32B50, 0x00A32C20, 0x00A32CC0, 0x00A338C0, 0x00A339A0, 0x00A35150, 0x00A586D0, 0x00A5ABA0, 0x00A6B4F0, 0x00A6B950, 0x00A6B990, 0x00A6E7C0, 0x00A6F0F0, 0x00A701D0, 0x00A717A0, 0x00A719A0, 0x00A735A0, 0x00A73770, 0x00A73790, 0x00A82820, 0x00A82870, 0x00A841F0. 29 are standard library function templates, and 0x00A73770 and 0x00A73790 are members of a class template, which the compiler always makes pick-any. No other row changes. No copy of a kit name in another landed object disagrees with its home (step 6b: 0 clashes, 15 identical pick-any copies).

**Tests.** The behaviour tests of all 59 rows pass on the staged kit (logs/kit_tests.log). The tests of 0x00A73770 and 0x00A73790 are models of the behaviour, as before; only their class has a neutral name now (`CVectorMapModel`). No other test changes.

**Left.** 0x00A72380, 0x009E6D10, 0x009E7590, 0x009E7D30 and 0x009E7E40 need rows that account B holds. 0x00A314E0 goes with 0x00A33800 into a later kit.

**One line answered by hand.** The build left one old table line, the name under which 0x00A32500 called 0x00A31410, because its text search also hit 0x00A206F0 and the census cache had nothing on that row. 0x00A206F0 is another instance of the same template (the A* open list), and its compiled object does not hold the old name. The line is deleted in TABLE_CHANGES.tsv and the hit is answered in RESIDUAL_OK.tsv.

**Tracker findings of the build.** Nine addresses differ from the prediction in the build's own tracker run, none from agree to open. That run reads the landed text for the `// Leaf:` line and the catalog, not the staged one: eight rows still show their old name there, and 0x00A35150 its old module. The pre-check applies the kit first, and all nine move as predicted. The move of 0x00A31410 was added to EXPECTED_MOVES.tsv by hand, because the build had left the line that 0x00A206F0 seemed to need.

**Checks.**
- Call targets: every reference in each row's own function (135) was compared with the address Fable.exe holds at that place, and none points elsewhere (kit/calltargets.py, logs/calltargets.log). Its one stand-in line, 0x00A81BC0 to 0x00A7FE70, compares with the name list of the landed state: the caller said `iter_swap` until now, the home row says `std::swap`, and this kit makes the caller follow the home.
- Pre-check: logs/precheck.log. Steps 5 and 6b and the selection report, run before the gate: logs/step5_6b.log. Full gate: logs/land_check.log.

**Not checked.** The game was not run. The 48 names without a PDB entry rest on the family they belong to, as said above.

## Landing

- Queue subject: land: 59 rows of nine sort families take the names of their STLport instantiations
- Body: The functions of one sort (sort, introsort loop, partition, insertion sort, heap) now call each other under one name per address, the one the compiler gives the shared STLport template. The function of every row keeps its bytes. No header changes.
