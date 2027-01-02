# C_TRADE_1: 23 functions of the trade screens and their fourteen names are one file again

51 rows, no shared header changed, no new name. 0x005A04F7 is the unit; 22 functions and the 28 start-up and exit functions of the names become thin rows of it. Three new test headers were committed by account A as 575479be6f.

**What was wrong at the head**

- Five functions had strong bodies in several landed files (logs/doubles.txt, which also lists the thin row 0x0059B79A with everything it includes):

| function | own row | further strong bodies in |
|---|---|---|
| GetMenuBranchFromDefIndex | 0x0059B79A, thin row of 0x005A04F7 | 0x005AECC0, 0x005AF64E, 0x005A3734 |
| GetCategoryIndexForTradeType | 0x0059B6F4, which gave only the function's address | 0x0059C6B0, 0x0059C6DD, 0x0059C710, 0x0059C747 |
| InitialiseBuyableItems | 0x005A30A1 | 0x005A4CDD, 0x005ACEDA |
| ResetInventoryTradeItems | 0x0059D9AD | 0x005ACEDA |
| ConstructNormalShopListPC | 0x005A6769 | 0x005ACEDA |

  All are equal to Fable.exe except one: InitialiseBuyableItems in 0x005A4CDD had other stack places. With the kit it is gone. The link of the 51 rows has 18 lines LNK2005/LNK1169 at the head and 0 with the kit.
- The fourteen names (SPEC_SUBTITLE .. CATEGORY_CHILD_SELL_LIST_STRING) stood in the unnamed namespace of fourteen other files. A function that used one meant a name of its own file, which nobody defined. Now the file that uses them makes them.

**Why one file.** FableWin.pdb has all 23 functions in tc_inventory_trade.obj; the unit gives the line number of each and has their order. In Fable.exe they stand between 0x0059B6F4 and 0x005B01FD, among other functions of the class. Both PDBs have the start-up functions of the fourteen names in this object, in the order of Fable.exe (0x0121A935 .. 0x0121AAAE), which is also the order in the unit. Seven functions depend on the body of another one in the file; the unit says where (comment "Shape").

## The 28 rows of the names

logs/strings_28.tsv has for each name the start-up and exit address, the address of the object, the literal with its length, and the comparison with the unit's object. 14 of 14 lines are equal. The 37 uses of the names in the 23 functions all hold the right object address. The functions are found through the object's start-up table, not through their numbers `_$E<n>`.

- 0x0121AA00 `_$E22` has section alignment 1 instead of 16: account A's line in rebuild/oracles/size_stretch.tsv.
- 0x01228F25 `_$E2`: graded with the exact-name rule that the owner allowed (5df5415bdf).
- SELF_MULTI_OK.tsv, 12 lines: `_$E<n>` is a file-static name, other files have their own function of that number.

Rows outside the kit that use the names keep their `namespace { extern CCharString ..; }`, so their names are still not the ones of this file: 0x005A29F4 (SPEC_SUBTITLE), 0x005A8175 and 0x005B01FE (WEAPONS_, CLOTHES_ and ITEMS_SUBTITLE). They are functions of the same source file and wait for their own kit.

## Results

- builder at 5f73ad3608: 51 rows proven, 42 renames, 28 own names respelt, 13 table lines, 0 predicted moves, 0 lines left
- strict leaf and headers: 51 of 51 PASS, all rows graded with strict headers
- tests: 51 of 51 PASS; all 51 run the unit's object, and none links without it
- 3d: orphan_check rc 0
- 6: 2,099 references, 0 bad; 6b: 0 clashes
- 7b with the unit as one object: rc 0, gained 0 (logs/ownlink_unit.log). The second run links each thin row as an object of its own; it lists functions there and says that it does so.
- package gate PASS, full pre-check PASS, 0 residual binders
- HDR_AS_HEAD.txt is emptied: no row of the kit has a shared-header warning.

**Wrong variants:** 2,319, each with one mistake in the unit, run against the function's own test (logs/variants.txt). 2,004 are rejected by the test, 274 do not compile, 12 do not link, 1 gives the same code, 28 pass. I read the 28; none changes what the game does:

| variants | place | why it passes |
|---|---|---|
| 1547 1548 1549 1553 1554 1556 1557 1558 1561 1565, 2246 | 0x005AC10E, 0x005A6769 | the changed 0 is the second argument of GFDebugPDynamicCast, which only gives the type |
| 469 470 477 478 485 486, 1693 1694, 1920 1921, 2126 2127 | 0x005A04F7, 0x005AC10E, 0x005A4CDD, 0x005A5B31 | `find` looks in another map, so the other branch adds to an entry that operator[] has just made as 0: the same number |
| 37, 1980 | 0x005A04F7, 0x005A5B31 | `> 0` as `>= 0`; the counts start at 1 |
| 1047 | 0x005AF64E | the first value of `total` is replaced before it is read |
| 1279 | 0x0059B79A | category 4 falls into the last branch, which gives the same entry and type |
| 2264 | 0x005A6769 | the result of GetTC is not used |

The line numbers in logs/variants.txt are one lower than in the file: one switch came in afterwards (FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE, for a copy that nothing uses). All 460 functions of the kit's object are byte for byte those of the object the tests were written on.

Hand-written: the unit, the 50 thin rows, the 51 tests, SELF_MULTI_OK.tsv, HDR_AS_HEAD.txt (emptied).

## For the reviewer

- The switch FABLE_RETAIL_CTCINVENTORYTRADE_CTOR looks unused, but the register choice in BuyItem 0x005AF64E depends on the declarations the file sees. Of the 58 switches and lines I had left out, seven switches, one header and one typedef cure it, each alone; I kept this one.
- The ship script stops at "new row-local class model" for `struct CTradeTypeCategory` in the unit; SHIP_LOCALMODEL_OK is yours to decide. It is not new: the landed rows 0x0059C6B0, 0x0059C6DD, 0x0059C710 and 0x0059C747 have the same two-field struct, and so has engine/CTCInventoryTrade.h. There it comes only together with an inline body of GetCategoryIndexForTradeType, and by the header's own note that body does not give 0x0059C6B0 the code of Fable.exe. The unit needs the ordinary body, so it cannot use that switch. Splitting the struct from the body would be a header change; the only row that defined the switch is 0x0059B6F4, so after this kit no row does.
- g_TradeTypeCategories 0x0137CCDC and its type have descriptive names; no PDB has them.
- The notes in the heads of the fourteen name rows stand in short form in the unit.

**From pick-any to strong:** 0x0059B6F4, stated in TO_STRONG.tsv (added by account A after the first run of the landing check stopped there): tc_inventory_trade.cpp lines 1942-1952 in FableWin.pdb.

## Not checked

- No full link and no run of the game.
- The other functions of tc_inventory_trade.cpp keep their own files.

## Landing

- Queue subject: `land: 23 functions of the trade screens and their fourteen name strings are one file, as in Fable.exe`
- Body: `The functions of tc_inventory_trade.cpp that call each other had strong bodies in several files, one of them (InitialiseBuyableItems in the object of 0x005A4CDD) with other stack places than Fable.exe, and named strings that no file defined for them. They are one unit now, 0x005A04F7, with the fourteen strings in the order of Fable.exe; 50 rows include it. All 51 rows have tests that run the unit's object.`
