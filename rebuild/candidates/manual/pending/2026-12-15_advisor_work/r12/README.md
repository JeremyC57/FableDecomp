# Advisor work kit r12: the six big CNavNavigableLeafNode / CNavQuadTreeNode slot rows on their PDB members (nav family N1b, 2026-12-15)

RULINGS Q5 0x00A7A8D0, kit N1, second part (r11 is the first). Staged and gated, nothing landed. Gated on origin/FullDecomp 4a41d4adca by
`land_check.sh` (`logs/land_check.log`); the last line of a passing run is `ADV_R12_GATES_PASS`. In-place kit: 9 owners, 4 table lines.

**Acceptance (advisor):** vtgate2 on the Codex 0x00A7A8D0 object (`/Gr`, the pass 33 text read as data) reads `GATE2 OK` with r11 + r12
applied. Before, it read BAD on the 10 slots (`logs/VT_00a7a8d0_before.txt`, `logs/VT_00a7a8d0_after_r11_r12.txt`).

## Rows (names grepped in egor_pdb_names / fablewin_pdb_names this run)
| Row | Slot | Now | How |
|---|---|---|---|
| 0x00A76B90 | leaf 16 | `?SetUpNeighboursWithLeaf@CNavNavigableLeafNode@@MAEXW4ENavQuadTreeNeighbours@@PAVCANavQuadTreeNode@@@Z` (Ego_r + FableWin) | ported onto `engine/CNavNavigableLeafNode.h` (+ CSMALLVECTOR_RESIZE push_back), strict |
| 0x00A76490 | leaf 13 | `?AddNavigableNodeNeighbouringSwitchableNodeToRegion@CNavNavigableLeafNode@@MAE_N...AAV?$list@...` (both) | ported, strict |
| 0x00A77B00 | leaf 12 | `?MakeRegion@CNavNavigableLeafNode@@MAE_N...AAV?$list@...` (both) | ported (STLport list push_back from fable_containers.h), strict |
| 0x00A789F0 | quad 20 | `?AddToIndexTable@CNavQuadTreeNode@@MBEXAAJAAV?$map@...` (both) | ported onto `engine/CNavQuadTreeNode.h` (+ CANAVQUADTREENODE_FRIENDNODE), strict |
| 0x00A77CA0 | quad 22 | `?ConvertIndexesToPointers@CNavQuadTreeNode@@MAEXABV?$map@J...` (both) | ported; the table by const reference, so STLport's const member-template find (FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE), strict |
| 0x00A77A10 | leaf 21 | `?SaveToFile@CNavNavigableLeafNode@@MBEXAAVCAFile@@ABV?$map@...` (both) | local model respelt (class map / allocator); port tried twice, see below; HDR_AS_HEAD |
| 0x00A77C30 | switchable 21 | `?SaveToFile@CNavSwitchableLeafNode@@MBEXAAVCAFile@@ABV?$map@...` (FableWin only: one PDB, used as proven) | local model respelt (protected virtual overrides, class map / allocator); it is the binder that called 0x00A77A10 under a stale QBE / U spelling; HDR_AS_HEAD |
| 0x00A7F880 | - | `??$find@J@?$_Rb_tree@J...@std@@QBE?AU?$_Rb_tree_iterator@...U?$_Const_traits@...@ABJ@Z` | STLport const member template; respelt from the non-const instance |
| 0x00A80500 | - | `?find@?$map@J...@std@@QBE?AU?$_Rb_tree_iterator@...U?$_Const_traits@...@ABJ@Z` | the const map::find wrapper that calls 0x00A7F880; respelt; test now `#include`s the unit |

- **Constness of 0x00A7F880 / 0x00A80500 (two sources):** both PDB sets give ConvertIndexesToPointers a `const map&` (ABV). With STLport's
  `<map>` a const map's find is the const tree member template. 0x00A77CA0 calls 0x00A7F880, so 0x00A7F880 is the const instance. 0x00A80500 calls
  0x00A7F880 too, so it is the const map::find. Both were landed as the non-const instances (one address, two names after the port otherwise).
- **0x00A77A10 port, not done (logs/PORT_ATTEMPTS.tsv):**
  - attempt 1 calls the const find out of line (205 v 226 B);
  - attempt 2, with the inline const find, is 224 v 226 B: retail copies `begin()` into a second register for `end()`, and the shared CSmallVector
    has no const `begin()` / `end()`.
  The fix is an add-only const begin/end opt-in on `engine/CNavNavigableLeafNode.h`; that is a header change for another kit (FINDINGS). The row
  keeps its local model with the PDB spelling.
- **Tests:** 0x00A80500's test now includes the row unit, with a const-find fixture. The other rows keep their landed host-model tests (still PASS).

## Tables (TABLE_CHANGES.tsv: changes reloc_bindings.tsv)
- replace `?SaveToFile@CANavQuadTreeNode@@MBE...ABU?$map@...U?$allocator...` -> the PDB V spelling (target 0x00A778D0, witness 0x00A77A10);
- delete the `_Rep_type::insert_unique` stand-in line (0x00A819B0, witness 0x00A789F0): the port calls STLport `_Rb_tree::insert_unique`, already
  bound there (witness 0x00A78B20);
- replace `??$find@J@...QAE...Nonconst...` -> `...QBE...Const...` (0x00A7F880, witness 0x00A77CA0);
- replace `?SaveToFile@CNavNavigableLeafNode@@QBE...U?$map...` -> the PDB MBE / V spelling (0x00A77A10, witness 0x00A77C30).
Self lines of the 9 rows replaced. `RENAMED.tsv` feeds their old selves to the census.

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 9 / 9 MATCH or RELOCATION_MATCH, test PASS (7 strict; 0x00A77A10 / 0x00A77C30 plain headers, HEADER_POLICY at HEAD too) |
| pk_all | 0 gained NEQ |
| vtgate2 | no row object defines a vftable; the 0x00A7A8D0 object reads GATE2 OK (above) |
| real VC7.1 link | 9 owner objects, 0 LNK2005 |
| tracker | 8 moves = EXPECTED_MOVES.tsv: seven rows rtti_conflict / rtti_identified -> agree_pdb; 0x00A778D0 split_unknown -> split_fixable (its stand-in self is pre-existing, now beside the PDB spelling) |
| residual-binder census | 0 after RESIDUAL_OK.tsv: 9 text-only hits, each compiled and checked for the exact old symbol (logs/CENSUS_OBJ.tsv). Only 0x00A77B00's pasted host-model test defines old spellings for itself, and it never links the row |

## Order
Independent of r07 and r10. N3 needs r11 and r12. Changes reloc_bindings.tsv (4 lines), so it lands after t02.

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r12.
