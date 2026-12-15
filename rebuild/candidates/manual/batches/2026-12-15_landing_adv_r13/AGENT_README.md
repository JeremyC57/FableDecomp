# Advisor work kit r13: the two LNK2005 owners of the nav family in the pick-any form (nav family N2, 2026-12-15)

RULINGS Q5 0x00A7A8D0, kit N2. g49 measured two LNK2005 owners against 0x00A7A8D0's object. Both rows now define their member from the shared
header body in the nf86 / nf88 pick-any form, so the owner and every TU that emits the vftable carry the same COMDAT. Staged and gated, nothing
landed. Gated on origin/FullDecomp 4a41d4adca with r11's and r12's files applied (local base) by `land_check.sh` (`logs/land_check.log`); the
last line of a passing run is `ADV_R13_GATES_PASS`. In-place kit: 2 owners, no table change, no rename.

## Rows
- **0x00A76A30** `??0CNavNavigableLeafNode@@QAE@ABVC2DVector@@EEE@Z` (Ego_r): retail's out-of-line copy of the header's inline generator
  constructor, which 0x00A7A8D0 and 0x00A79930 emit pick-any.
  - Was a strong definition on a row-local model (HEADER_POLICY at HEAD). It now uses `engine/CNavNavigableLeafNode.h`, with the opt-ins
    0x00A7A8D0 uses: GENERATOR_CTOR for both classes, `CNAVNAVIGABLELEAFNODE_REGION` and `NAV_LEAF_DTOR_PASS33`.
  - A scaffolding helper constructs one node (the 0x00B9C110 vftable form), so the object emits the constructor, the vftable and its inline
    slots pick-any.
  - Without REGION, slot 7 bound the base GetRegion. Without LEAF_DTOR, the `??_E` copy expanded the destructor inline, where retail's calls
    0x00A76A80. With both, the object reads vtgate2 GATE2 OK (HEAD's object read BAD).
- **0x00A75A90** `?GetPreferabilityCost@CNavNavigableLeafNode@@UBEEXZ` (Ego_r + FableWin): the header's class-body inline under
  `NAV_BUILD_LEAF_VTABLE_PASS30`. Was a strong out-of-line definition (RTTI_DECLS). A qualified-call helper now emits only the COMDAT, as r11 does
  for GetNeighbours.
- Tests unchanged (both PASS).

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 2 / 2 MATCH or RELOCATION_MATCH, test PASS |
| pk_all | 0 gained NEQ (EQ 5) |
| vtgate2 | 0x00A76A30's object GATE2 OK |
| real VC7.1 link | the 2 owners + the 39 landed objects that define any symbol they define (`OWNER_DEFINERS.txt`, `logs/DEFINER_CENSUS.tsv` from a compile of the 223 rows naming either node class): gained 0. The remaining lines are the pre-existing CNavigatorAStar duplicates, the same at HEAD |
| link with 0x00A7A8D0 (`logs/LINK_with_00a7a8d0.txt`) | HEAD owners: 2 LNK2005 (the constructor, GetPreferabilityCost); r13 owners: 0 |
| tracker | 0 moves |

## Not here: the push_back copy
0x00A84FB0 (the `vector<pair<unsigned __int64, list<C2DLineF> > >::push_back` row) is already landed. The 194 v 59 B NEQ copy g49 measured is the
one 0x00A7A8D0's own TU emits, so it is handled with the row in N3.

## Order
After r11 and r12: the constructor's vftable names their PDB members. No table change.

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r13.
