# Advisor work kit r11: the four free-function stand-ins of the CNavNavigableLeafNode vftable on their PDB members (nav family N1a, 2026-12-15)

RULINGS Q5 0x00A7A8D0, kit N1, first part. Four of the ten vftable-slot rows that make 0x00A7A8D0's object read vtgate2 BAD carried free-function
or throwaway-class stand-ins. They now define the PDB members on the shared `engine/CNavNavigableLeafNode.h`. Staged and gated, nothing landed.
Gated on origin/FullDecomp 4a41d4adca (after r10 / t07) by `land_check.sh` (`logs/land_check.log`); the last line of a passing run is
`ADV_R11_GATES_PASS`. In-place kit: no new rows, 4 owners, no table change.

## Rows
| Row | Was (self) | Now (self, PDB set) | Form |
|---|---|---|---|
| 0x00A7F2A0 (slot 1) | `?M@C_00a7f2a0@@QAEPAXXZ` | `?GetNeighbours@CNavNavigableLeafNode@@UAEPAV?$CSmallVector@PBVCANavQuadTreeNode@@$07@@XZ` (FableWin only: one PDB, used as proven) | class-body inline, nf86 helper |
| 0x00A7F290 (slot 2) | `?M@C_00a7f290@@QAEPAXXZ` | `?GetNeighbours@CNavNavigableLeafNode@@UBEPBV?$CSmallVector@PBVCANavQuadTreeNode@@$07@@XZ` (Ego_r + FableWin) | class-body inline, nf86 helper |
| 0x00A7F2B0 (slot 6) | `?CNavNavigableLeafNode_GetNodeType@@YIHXZ` | `?GetNodeType@CNavNavigableLeafNode@@UBE?AW4ENavQuadTreeNodeType@@XZ` (FableWin only) | out of line |
| 0x00A75B40 (slot 11) | `?CNavNavigableLeafNode_GetLeafNodeAt@@YIPAXPAXHH@Z` | `?GetLeafNodeAt@CNavNavigableLeafNode@@MBEPBVCANavQuadTreeNode@@ABVC2DVector@@@Z` (Ego_r + FableWin) | out of line |

- **Names:** each name was grepped in `ghidra_out/egor_pdb_names.tsv`, `fablewin_pdb_names.tsv` and `egod_carved_names.tsv` (this run; Codex
  NAV_SLOTS.tsv was only a pointer). The slot binding is the retail vftable 0x0129DDA4 (vtgate2 on the Codex 0x00A7A8D0 object names these four
  symbols at these slots). Two are in one PDB set (FableWin), which the owner's 2026-11-30 rule uses as proven, with no descriptive line.
- **Header opt-ins:** every row uses `FABLE_RETAIL_CNAVNAVIGABLELEAFNODE` + `NAVQUADTREE_BUILD_PASS30` + `NAV_BUILD_LEAF_VTABLE_PASS30` +
  `CANAVQUADTREENODE_LOADSLOTS`, the declarations 0x00A7A8D0's text compiles, so the access, const and parameter types are the slots' own.
- **GetNeighbours (both):** the header defines both overrides in the class body (`NAV_BUILD_LEAF_VTABLE_PASS30`), and every TU that emits the
  vftable emits them pick-any. The rows use the nf86 / nf88 form (`// Fidelity: scaffolding, not retail`). An anonymous-namespace helper makes one
  qualified, non-virtual call, so the object emits only that COMDAT. Two other forms were measured and rejected:
  - taking `&CNavNavigableLeafNode::GetNeighbours` gives VC7.1's vcall thunk, not the body (LEAF_MISMATCH);
  - constructing the class (the 0x00B9C110 vftable form) emits the whole vftable, both destructors and the `GetPreferabilityCost` COMDAT. That
    clashes with the strong owners N2 still has to port.
- **Tests:** each test `#include`s its row unit (no pasted copy) and checks the result on leaf-shaped storage:
  - GetNeighbours returns `&Neighbours` (+0x14);
  - GetNodeType returns NAV_NODE_NAVIGABLE (1);
  - GetLeafNodeAt returns `this` for any position (through a test-local derived class, since the member is protected).
  Catalog pass patterns unchanged.

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 4 / 4 MATCH, test PASS (at HEAD: 4 LEAF_MISMATCH) |
| pk_all | 0 gained NEQ |
| vtgate2 | no row object defines a vftable |
| real VC7.1 link | 4 owner objects, 0 LNK2005. `logs/DEFINER_CENSUS.tsv`: of the 37 landed rows naming CNavNavigableLeafNode, none other defines the four symbols |
| tracker | 4 moves = EXPECTED_MOVES.tsv, each rtti_identified -> agree_pdb |
| residual-binder census (RENAMED.tsv) | 0: no source or table line spells the four old stand-ins |

## Order
No table change, and no overlap with r07 (it touches `engine/CNavQuadTree.h`, which none of these rows includes). Can land at once. The other six
slot rows (MakeRegion, AddNavigable..., SetUpNeighboursWithLeaf, SaveToFile, CNavQuadTreeNode::AddToIndexTable / ConvertIndexesToPointers) are the
next kit.

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r11.
