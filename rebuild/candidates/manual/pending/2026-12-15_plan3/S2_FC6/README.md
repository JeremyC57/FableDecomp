# Plan 3 kit S2_FC6: the other two GetDef<CBrainDef> caller copies take the home's 104 B retail form

Staged and gated; nothing landed. Gated on origin/FullDecomp 0f98fb6e07; the run ends with `KIT_S2_FC6_GATES_PASS`.
N2 round 10, family (c), from finding S2_FC5-2 (approved by the coordinator). The home 0x006D3E80 is already pick-any, so **no S kit**: this kit can land at any pair boundary.

- 2 landed rows change (one define each; sources only, tests unchanged):
  - 0x006D1E30 CTCWife::FrameUpdate gains FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD. It already used GETDEF_NAME_INLINE, the `def.Get()` / SetDynamicCast text, called out of line here.
  - 0x008338D0 CThingAICreature::InitialiseFromDef gains FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26. It already had GETDEF_NAME_BODY + REREAD. The ORIGINAL_PASS26 text (Get, then SetDynamicCast) is FableWin 0x01D7D8F0's.
- No header, table, catalog or tracker change (0 moves); selves unchanged; no excl10 address, no N1 / K02 / K02b / n13 row.
- Graded disassembly unchanged in the lane for both. 0x006D1E30's 3,484 B self differs only in a jump-table local label number (`$L20359` v `$L20326`).

| caller | HEAD copy of GetDef<CBrainDef> (by name) | kit copy |
|---|---|---|
| 0x006D1E30 | pick-any 112 B 726a62ad2953 | 104 B e3c4b031fc91, IDENTICAL to the home 0x006D3E80 |
| 0x008338D0 | pick-any 112 B 726a62ad2953 | 104 B e3c4b031fc91, IDENTICAL |

Side effects in the objects:
- 0x006D1E30's SetDynamicCast<const CDefClassBase> instance grows 50 -> 52 B (the REREAD form).
- The `*out = def` helpers the old body text used are no longer emitted: CDefPointer<const CBrainDef>::operator= / Assign / CDefPointer<const CDefClassBase>::IsNull from 0x008338D0, and Assign from 0x006D1E30. These are pick-any inline instances, so every user emits its own.

## T3
- With S2_FC5's 0x00894B90 (queued ahead of this kit), this fixes `S2_K002 0x006D3E80 open copy defect (pick-any)`: all three listed copies (0x006D1E30, 0x008338D0, 0x00894B90) are IDENTICAL.
- It also fixes `nf346 0x006D3E80 pick-any debt (copy)` (the 0x008338D0 112 B copy).
- Please strike both at landing, behind S2_FC5.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings |
| regrade | 2 / 2 RELOCATION_MATCH with test PASS (strict headers, strict leaf) |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes; 1 HEAD debt, unchanged and not this kit's: 0x006D1E30's strong `?IsMarriedToThePlayer@CTCWife@@QBE_NXZ` copy v 0x006CEC80 (the row's expanded body text); selection-change check 0 |
| LEAFEQ | 2 / 2 (3,484 B / 141 relocations; 313 B / 10) |
| owner link (7b, with the home) | LNK2005 0 / 0 and LNK1169 0 / 0 (rc 0 both sides) |
| tracker | 0 moves |

## Landing
At any pair boundary after S2_FC5 (no S kit).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC6 \
      "land: the GetDef<CBrainDef> copies of CTCWife::FrameUpdate and CThingAICreature::InitialiseFromDef take the home's 104 B retail form (PLAN3 kit S2_FC6)" \
      "PLAN3 N2 S2_FC6: 2 caller copies DIFFERENT -> IDENTICAL by one define each, 0 tracker moves, no S kit."
