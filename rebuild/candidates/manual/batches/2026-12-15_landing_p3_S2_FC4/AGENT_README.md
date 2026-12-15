# Plan 3 kit S2_FC4: CTCInventory::UseContextSensitiveItem and RemoveItemFromInventory replace referenced fake stand-in copies with the homes' real bodies

Staged and gated; nothing landed. N2 round 10, family (c), continuing S2_FC1 / S2_FC3. The pairs are referenced copy defects, home-first in catalog order (rank 3).
- 2 landed rows change their sources (tests unchanged): 0x00583A92 CTCInventory::UseContextSensitiveItem and 0x00583CD4 CTCInventory::RemoveItemFromInventory.
- 1 shared def header gains an add-only opt-in: CLightDef.h, `FABLE_RETAIL_CLIGHTDEF_TYPENAME_INLINE`. The declaration sits in the retail class and the inline body after it. Evidence: FableWin.pdb `?StatGetTypeName@CLightDef@@SI?AVCCharString@@XZ`, 41 B in the user object debug\tc_inventory.obj, no Ego_r / Fable.exe copy. Step 4b: 10 includers, only the kit row differs.
- No table, catalog or tracker change (0 moves); selves unchanged.
- T3: fixes `S2_K002 0x005933C8 open copy defect (pick-any)` (its one referenced caller copy, 0x00583A92, is now IDENTICAL). `S2_K002 0x0042AF3C` stays open: 2 of its 37 copies (0x00583A92, 0x00583CD4) are now IDENTICAL. No queue line names 0x0059346A.
- No excl10 address, no N1 / K02 / K02b / n13 row.
- Gated on origin/FullDecomp 5422fdbfae. The run ends with `KIT_S2_FC4_GATES_PASS`.

| caller | symbol | home (selection) | before (caller) | after |
|---|---|---|---|---|
| 0x00583A92 | GetSubDef<CContextSensitiveItemDef> | 0x005933C8 (pick-any) | pick-any 28 B stand-in over LookUpSubDef | 162 B c6d4d279ec89, IDENTICAL |
| 0x00583A92 | GetDef<CThingBaseDef> | 0x0042AF3C (pick-any) | pick-any 30 B stand-in over LookUpDef | 98 B e56672cd39e3, IDENTICAL |
| 0x00583CD4 | GetSubDef<CLightDef> | 0x0059346A (NODUPLICATES) | pick-any 28 B | 162 B 831f3edf5df9, IDENTICAL |
| 0x00583CD4 | GetDef<CThingBaseDef> | 0x0042AF3C | pick-any 30 B | 98 B e56672cd39e3, IDENTICAL |

## Device
- Both TUs are size-mode: `optimize("y", off)` / `("s", on)` at the head, restated after 0x00583A92's /O2 LowerBound block. So the generic visible GETSUBDEF_BODY and GETDEF_GLOBAL_BODY (REREAD SetDynamicCast) instances take the homes' 162 B / 98 B forms, with no size-body opt-in.
- The def classes come from engine/CContextSensitiveItemDef.h (FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_CLASS, its in-class inline StatGetTypeName) and engine/CLightDef.h (FABLE_RETAIL_CLIGHTDEF).
- 0x00583A92's landed ItemType / Slot read Ego_r's Type / ExtraData1 (FINDINGS -3).
- The TU's other same-TU bodies (LowerBound, IS_THING_ALIVE) stay as landed.
- Leaf lines completed on both rows. The graded bytes are unchanged (LEAFEQ 2 / 2).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings (HDR_AS_HEAD: the landed local models) |
| 3c / 3b | 1,028 -> 1,028 / 0 |
| regrade | 2 / 2 RELOCATION_MATCH with test PASS (strict leaf) |
| 4b | 10 includers, only the kit row differs |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes, 1 HEAD debt (the NODUPLICATES home 0x0059346A) |
| LEAFEQ | 2 / 2 |
| owner link (7b, with the 3 homes) | 1 LNK2005 line on both sides (0x0059346A; the gate's `lines=2` adds LNK1169), 0 gained |
| tracker | 0 moves |

## Landing
Independent of the other pending kits. S2_FC4S, the selection fix of 0x0059346A, follows it directly.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC4 \
      "land: CTCInventory::UseContextSensitiveItem and RemoveItemFromInventory replace referenced fake stand-in GetDef / GetSubDef copies with the homes' real bodies (PLAN3 kit S2_FC4)" \
      "PLAN3 N2 S2_FC4: 4 caller copies DIFFERENT -> IDENTICAL, 1 add-only def-header opt-in, 0 tracker moves."
