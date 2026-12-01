# HP33 landing (2026-12-01): the header round's first items, seven headers and eleven rows

The hand-back is in `pending/2026-12-01_hp33_handback/`. Rulings RHP33-1 / RHP33-2 are in BRIEF_NF_BATCH.md.
agree_pdb 32,602 -> 32,611 (9 moves; 0x00B90390's split closes). Landed with `land_all.sh` against NF563's post-landing tracker dump.

## Headers (add-only opt-ins)
- engine/CCombatSequenceBase.h `FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS` (FableWin's protected GetCreature / GetTarget / PushAction),
  engine/CTCAICreatureWillPowerIndicator.h `_ISPOWEREDUP`, engine/CTCCombat.h `_ISVULNERABLETOUNBLOCKABLEATTACK` (F560-1).
- engine/CTCPerceiveThing.h `FABLE_RETAIL_CTCPERCEIVETHING_FLAT_GETSOUNDRADIUS` (F560-4).
- engine/CTCSleep.h `FABLE_RETAIL_CTCSLEEP_SETREADY` (F561-1).
- engine/CEngineInternalPrimitiveGroup.h `FABLE_RETAIL_CENGINEINTERNALPRIMITIVEGROUP_RESETOCCLUSIONINFO` (F560-10).
- engine/CThingCreatureBase.h `FABLE_RETAIL_CTHINGCREATUREBASE_GETCURRENTMESHHEIGHT` (F559-11 / F561-7; the two rows stop borrowing
  the PASS26 opt-in; objects unchanged).

## Rows
0x00906330, 0x009096E0, 0x00909780, 0x00909830, 0x00909640 (CCombatSequence rows), 0x00909A00 (row-local CCombatSequenceBase retired,
DEBT NF560-4), 0x0084D8B0 / 0x00661AA0 (opt-in respell), 0x0092D7C0 (CTCSleep::SetIsReadyToSleep; ??_7CAnimFilterAnyGroup now in
retail slot order, Clone slot pair added), 0x00BC6130 (closes 0x00B90390's split), 0x0089CD70 (CGameScriptInterface::
CanThingBe_Heard_ByOtherThing, binding 0x00744440's landed self; relabelled).

## Coordinator checks
An includer sample (one includer per header, a PASS26 and a PASS27 definer, NF563's two includers) graded before and after the
headers: objects compared with objeq.sh (results in the journal). HEAD v new vftables for 0x0092D7C0 match retail 0x0127261C.
nf293 0x008424F0's FAMILY line was pulled for the run and restored (relocation target).
