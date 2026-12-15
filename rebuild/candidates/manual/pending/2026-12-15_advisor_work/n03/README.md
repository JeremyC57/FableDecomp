# Naming kit n03: the three SheatheItemToInventory_For* Clone rows and their three PerformAction forwarders on their real classes and PDB selves

Staged and gated; nothing landed. In-place port of six landed rows (`OWNERS.tsv`), one add-only header opt-in, and one table delete.
Audit line: `../t03/CALLEE_IDENTITY_AUDIT.tsv` (`??0CScriptGameResourceObjectScriptedThingBase@@QAE@ABV0@@Z` at 0x006A0C50,
WITNESS_WRONG_SELF; the three binders 0x006A0C90 / 0x006A0CC0 / 0x006A0CF0). This is the second half of the Clone-family screen in n02's
README: six wrong rows on two targets; n02 did the 0x0084C9A0 three.

## Finding (two sources)
Retail 0x006A0C50 stores vftable 0x0125C83C first (exe), and retail RTTI (`rtti-vtables.tsv`) gives that vftable to
CCreatureAction_SheatheItemToInventory. The landed row at 0x006A0C50 defines `??0CCreatureAction_SheatheItemToInventory@@QAE@ABV0@@Z`, and the
table witness 0x006A0C20 binds the same name. `??0CScriptGameResourceObjectScriptedThingBase@@QAE@ABV0@@Z` is retail's 0x00905330 (self and table
witness 0x00CD378D). So the self is right; the three Clone rows' generated stand-in base names another function.

## Change
- **Clone x3** (0x006A0C90 / 0x006A0CC0 / 0x006A0CF0). The rows were generated stand-ins: a local base `CScriptGameResourceObjectScriptedThingBase`
  with one fake `v00` slot, and a non-virtual Clone. Each now uses the shared class headers:
  - DivineWrath / UnholyPower: their existing `_VIRTUAL_MODEL` opt-ins (Clone already declared at slot 11 in the PDB spelling).
  - ForEnflame: its `_CLASS` + `_RTTI_DECLS` opt-ins, plus the new `_VIRTUALS` opt-in below.
  - The base header's `COPYCTOR_DECL` keeps the base copy constructor out of line, as 0x006DFCE0 does.
- **PerformAction x3** (0x0069F740 / 0x0069F7F0 / 0x0069F8A0, each retail `jmp 0x0069F4F0`). These were free extern "C" forwarder
  stand-ins: `_CCreatureAction_SheatheItemToInventory_For*_PerformAction` calling `_ForwardTarget_0069f4f0`. Each is now the member
  `CCreatureAction_SheatheItemToInventory_For*::PerformAction()` calling `CCreatureAction_SheatheItemToInventory::PerformAction()` non-virtually
  (VC7.1 emits the same tail `jmp`).
  - *Why they are in this kit:* the ported Clone rows emit the real vftables. vtgate2 compares slot 3 with the landed self at 0x0069F7xx,
    so the forwarders' stand-in selves had to become the PDB members in the same kit.
- **Header** `engine/CCreatureAction_SheatheItemToInventory_ForEnflame.h`: a new add-only opt-in
  `FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORENFLAME_VIRTUALS` inside the `_CLASS` block. It declares the class's slot 3 / 4 / 11 / 12
  overrides (PerformAction, FinishAction, private const Clone, Initialise) in their PDB spellings, as the twins' VIRTUAL_MODEL opt-ins do.
  Declarations only; no includer defines it, so their text is unchanged (step 4b).
- **Table** (`TABLE_CHANGES.tsv`): delete `_ForwardTarget_0069f4f0 -> 0x0069F4F0` (witness 0x0069F740). Its three binders are respelt here.
  0x0069F4F0's own self and the line of witness 0x0069EF80 are the PDB `?PerformAction@CCreatureAction_SheatheItemToInventory@@UAEXXZ`.

| row | was | now (PDB) |
|---|---|---|
| 0x006A0C90 | `?Clone@..._ForEnflame@@QAEPAVCScriptGameResourceObjectScriptedThingBase@@XZ` | `?Clone@CCreatureAction_SheatheItemToInventory_ForEnflame@@EBEPAVCCreatureActionBase@@XZ` (Ego_r 0x006C5860) |
| 0x006A0CC0 | `?Clone@..._ForDivineWrath@@QAEPAVCScriptGameResourceObjectScriptedThingBase@@XZ` | `?Clone@CCreatureAction_SheatheItemToInventory_ForDivineWrath@@EBEPAVCCreatureActionBase@@XZ` (Ego_r 0x006C58C0) |
| 0x006A0CF0 | `?Clone@..._ForUnholyPower@@QAEPAVCScriptGameResourceObjectScriptedThingBase@@XZ` | `?Clone@CCreatureAction_SheatheItemToInventory_ForUnholyPower@@EBEPAVCCreatureActionBase@@XZ` (Ego_r 0x006C5920) |
| 0x0069F740 | `_CCreatureAction_SheatheItemToInventory_ForEnflame_PerformAction` | `?PerformAction@CCreatureAction_SheatheItemToInventory_ForEnflame@@UAEXXZ` (Ego_r + FableWin) |
| 0x0069F7F0 | `_CCreatureAction_SheatheItemToInventory_ForDivineWrath_PerformAction` | `?PerformAction@CCreatureAction_SheatheItemToInventory_ForDivineWrath@@UAEXXZ` (PDB) |
| 0x0069F8A0 | `_CCreatureAction_SheatheItemToInventory_ForUnholyPower_PerformAction` | `?PerformAction@CCreatureAction_SheatheItemToInventory_ForUnholyPower@@UAEXXZ` (PDB) |

## Proof of bytes
- **Forwarders: step 7c** (`RENAME.tsv`, column 3 = owner): whole-object equality with HEAD under {old self -> new self,
  `_ForwardTarget_0069f4f0` -> the base PerformAction}.
- **Clone rows: step 7d** (`LEAFEQ.tsv`, `tools/leafeq.py`): their class model changes (real 70-slot vftable), so the check is the graded
  COMDAT, 47 bytes and 3 relocations, equal under {old self -> new, stand-in copy constructor -> the real one}. All three new vftables read
  GATE2 OK.

## Gates (`land_check.sh` = r10's advisor gate + t04's 7c + 7d; last line `ADV_N03_GATES_PASS`; results `logs/land_check.log`)
Regrade of the six owners and every includer of the changed header (strict headers + strict leaf), header equivalence (4b), byte purity,
pk_all (no NEQ gained), vtgate2, 7c / 7d, owner link, residual-binder census (0), tracker moves == `EXPECTED_MOVES.tsv` (seven: 0x0069F4F0 split_fixable -> agree_pdb, the six owners rtti_identified -> agree_pdb), booking.

## Landing
After n02 or before it (disjoint files). Changes `reloc_bindings.tsv` by one delete.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n03 \
      "land: the SheatheItemToInventory_For* Clone rows and PerformAction forwarders move onto their real classes and PDB selves (naming kit n03)" \
      "Callee identity: 0x006A0C50 stores SheatheItemToInventory's vftable; the generated Clone stand-ins and extern C forwarders become the PDB members, bytes equal."
