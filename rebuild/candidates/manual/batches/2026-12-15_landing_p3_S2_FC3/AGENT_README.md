# Plan 3 kit S2_FC3: two more GetSubDef rows replace a referenced fake stand-in copy with the home's real body

Staged and gated; nothing landed. N2 round 10, family (c), continuing S2_FC1. The pairs are home-first in catalog order (rank 3), referenced copy defects.
- 2 landed rows change their sources (tests unchanged): 0x006B0780 CTCPhysicsBase::OnCreate and 0x005BF77D NInventory::CTCInventoryBase::GetResurrectionItemInInventory.
- 2 shared def headers gain an add-only TYPENAME_INLINE opt-in, CPhysicsDef.h and CResurrectionItemDef.h (FINDINGS -3). Step 4b: 1,312 includers, only the 2 kit rows differ.
- No table, catalog or tracker change (0 moves); selves unchanged.
- No excl10 address (26 lines), no N1 / K02 / K02b / n13 row.
- Gated on origin/FullDecomp 0f7a535beb (regated after the comment correction). The run ends with `KIT_S2_FC3_GATES_PASS`.

| caller | symbol | home (selection) | before (caller) | after |
|---|---|---|---|---|
| 0x006B0780 | GetSubDef<CPhysicsDef> | 0x006B0FA0 (NODUPLICATES) | pick-any 51 B stand-in over FindDef_s7r_0 | 182 B e16cd90f7f50, IDENTICAL |
| 0x006B0780 | GetDef<CThingBaseDef> | 0x0042AF3C (pick-any) | stand-in over FindDef_s7r_1 | 98 B e56672cd39e3 (the size-mode body), IDENTICAL |
| 0x005BF77D | GetSubDef<CResurrectionItemDef> | 0x005C0CFB (NODUPLICATES) | pick-any 25 B stand-in over LookUpSubDef | 162 B 18a1d0c7720d (size mode), IDENTICAL |
| 0x005BF77D | GetDef<CThingBaseDef> | 0x0042AF3C | pick-any 28 B stand-in over LookUpDef | 98 B e56672cd39e3, IDENTICAL |

## Device
S2_SUBDEF's def-side move, as in S2_FC1:
- 0x006B0780 takes the GETSUBDEF_BODY and the home's size-mode GetDef<CThingBaseDef> body (`..._GETDEF_CTHINGBASEDEF_SIZE_BODY`, REREAD SetDynamicCast).
- Its landed `PhysicsDef.Clear()` (release with a null-tested zero store, then an unconditional one) is the shared inline `Reset(0)` (FABLE_RETAIL_CDEFPOINTER_RESET).
- 0x005BF77D is a size-mode TU (`optimize("s", on)` at its head). The generic visible GETSUBDEF_BODY / GETDEF_GLOBAL_BODY instances take that mode at the end of the TU, which is exactly the homes' 162 B / 98 B forms.

Each graded body's disassembly is unchanged (LEAFEQ 2 / 2). The landed local CThing / component models stay (HDR_AS_HEAD, 0 gained). Leaf lines completed: 0x006B0780 had none; 0x005BF77D's was bare.

## NODUPLICATES homes (FINDINGS -2)
0x006B0FA0 and 0x005C0CFB are NODUPLICATES. Their callers were pick-any in HEAD: 6b HEAD debt, and the same 2 LNK2005 lines in 7b on both sides. Their selection fix, S2_FC3S, follows this kit (S2_SUBDEF-4).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings |
| 3c / 3b | 1,028 -> 1,028 / 0 |
| regrade | 2 / 2 RELOCATION_MATCH with test PASS (strict leaf) |
| 4b | 1,312 includers, only the kit rows differ |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes, 2 HEAD debt (the NODUPLICATES homes), 0 selection changes |
| LEAFEQ | 2 / 2 |
| owner link (7b, with the 3 homes) | 2 LNK2005 lines on both sides (the gate's `lines=` count adds LNK1169), 0 gained |
| tracker | 0 moves |

## Landing
After S2_FC1 / S2_FC1S, or independently: it shares no file with them. S2_FC3S follows it directly.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC3 \
      "land: two more GetSubDef rows replace a referenced fake stand-in copy with the home's real body on the shared def headers (PLAN3 kit S2_FC3)" \
      "PLAN3 N2 S2_FC3: 4 caller copies DIFFERENT -> IDENTICAL, 2 add-only def-header opt-ins, 0 tracker moves."
