# Landing BEH64 (2026-12-08): the CarryingGoodsStand, HoverNormal and WalkInAllDirections Allocs, with their class units

Seven runs land: four respell runs, then three new-row batches. **3 tier-1 rows are left** (6 at the start of BEH64).

| record | rows | kind |
|---|---|---|
| this (uCG) | 0x0073FCE0 moves into NCreatureMode with the PDB `CThing&` ctor `??0CModeCarryingGoodsStand@NCreatureMode@@QAE@AAVCThing@@@Z`, on the typed CModeBase view (vtable 12 / 12 OK). 0x0073FD80 is a thin `??_G` row that includes the ctor row (the uPA 0x008FEA25 form). The `??_7` respell, with its R58-3 census | respell x2 |
| `..._u8G` | 0x00848730 CCreatureAction_PickUpGoods::PerformAction: the binder of uCG's ctor moves to the PDB spelling. Strict headers HEADER_POLICY at HEAD and now (R57-3). Its one leaf-referenced NEQ pick-any copy, `GetSubDef<CCarryableDef>`, is identical in HEAD's object (RN564-2 debt) | respell (binder) |
| `..._uHN` | 0x008EAC40 → `??0CModeHoverBase@NCreatureMode@@QAE@AAVCThing@@@Z` (the rM4 form); 0x00744040 into NCreatureMode on the typed view. The base-ctor binding and the `??_7` respell with its census | respell x2 |
| `..._uHS` | 4 hover vftable-slot selves, which were made-up or non-virtual, respelt to the PDB protected const virtuals: 0x00743E30, 0x007440E0, 0x00744110, 0x00743DD0. uHN's and nWA's vtables name these slots: 16 / 16 OK with uHS, BAD on slots 12 / 14 without it | respell x4 |
| `..._nCG` / `_nHN` / `_nWA` | New 0x00742710 CarryingGoodsStand, 0x00744250 HoverNormal, 0x00744160 WalkInAllDirections Allocs. nWA binds `??_7CModeWalkInAllDirections@NCreatureMode@@6B@` (census in its evidence) | new x3 |

Three descriptive_names lines are removed (0x0073FCE0, 0x00744040, 0x00743DD0): each row now has its PDB name. Catalog relabels come from
each run's `relabel.tsv`. No header is edited.

## Rulings
1. **RN64-1 (coordinator): u8G lands under the existing RN564-2 rule.** land_check's pk already passes a leaf-referenced NEQ copy that is
   identical in HEAD's object, as listed debt (BEH60's 0x00934920 landed the same way). u8G changes only its ctor binding. Its
   `GetSubDef<CCarryableDef>` copy is HEAD-identical, and symeq-identical to the copies in landed 0x00848500 / 0x00848B70. No new exception
   is made.
2. **NF532-4, waived (gate practice, 2026-12-06): the gained `??_GCAnimFilterBase@@UAEPAXI@Z` copy in uCG's, uHN's and nWA's objects.**
   - The spelling was already bound at three addresses before this landing (0x0041CCE4, 0x00429A45, 0x00834CD0). The copy is EQ at 0x00834CD0
     and NEQ (31 bytes v 29) at the other two.
   - It is symeq-identical, relocations included, to the copy that the landed 0x0073FC10 and 0x00830F20 objects already emit
     (2bac4ed7ec7e; `coordinator/NF532_4_SYMEQ.txt`). Not a new shape.
   - After the waiver, uCG's and uHN's rename and witness stages ran alone: 2 / 2 each; control 1 / 1 and 3 / 3.

## Coordinator checks
- No unit file changed since the agent's worktree.
- land_check:
  - pre PASS; land 2 / 1 / 2 / 4, 0 held; multi-target 22 → 22.
  - pk OK on u8G and uHS; uCG and uHN per ruling 2.
  - Witness OK on all four.
- New rows (R56-2 recipe):
  - `vland --land` strict RELOCATION_MATCH 1 / 1 / 1.
  - objcheck9 0 bad.
  - pk_all on the landed objects: nCG and nHN have no compared copy NEQ; nWA's 3 EQ_AMBIG lines are ruling 2's copy.
  - Each batch's table line was already applied by its u-run; the batch logged them as "dup add".
- 0x0073FD80's RELOC_NAME warning on 0x00739DB0's stand-in label was there at HEAD too. The row now binds it as `??1CAnimFilterOfGroup@@UAE@XZ`
  instead of the made-up `DestructMember_00739db0`; the label is queued.
- Derived lines: all 12 proposed slot lines applied. They are PDB spellings; slotscreen found no conflict; none is bound at another address.
- Tracker: exactly 11 moves.
  - The agent's 10.
  - Plus 0x012687AC (the WalkInAllDirections vftable) None → agree_pdb, from nWA's table line. The agent had listed the Allocs as moving
    nothing.
- agree_pdb is now 34,117.

## Tier-1 count: 3 left
- 0x0073A2E0 JackOfBladesFlash: its unit is 4 respells, and BEH64's uHN typed-view recipe applies.
- 0x00900D9E MinionLeaveRegion (one register choice).
- 0x00EE9450 (R57-2).

## Queued (`PRIORITY beh65`)
- The made-up `??_G` selves 0x0073FCB0, 0x00744130 and 0x007441A0.
- 0x00743D40 `??1CModeHoverBase`: QAE → UAE.
- 0x00739DB0's stand-in label.
- 0x00743DB0: retail's out-of-line WalkInAllDirections ctor, which has no manifest or catalog row.
