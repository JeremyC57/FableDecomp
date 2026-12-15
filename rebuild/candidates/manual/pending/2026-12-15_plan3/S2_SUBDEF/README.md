# Plan 3 kit S2_SUBDEF: four GetSubDef binders call the template by its PDB name on the shared def headers

Staged and gated; nothing landed. PLAN3 N2 item 2 (S2_QM-4), first part.
- 4 landed rows change (0x008FA280, 0x008C2810, 0x008EF390, 0x008EFA00, all at or above 0x00840000), sources only (selves unchanged; tests untouched).
- No shared header changes; no new self. `reloc_bindings.tsv`: 4 deletes.
- 3 tracker moves split_fixable -> agree_pdb (the homes 0x006D3EF0, 0x008C3510, 0x008F00F0 lose their stand-in spellings).
- No K02 / K02b / n13 / N1 row or address.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_S2_SUBDEF_GATES_PASS`.

| row | callee | was | device (witness) |
|---|---|---|---|
| 0x008FA280 CTCGift::IsGiftOfType | 0x006D3EF0 `??$GetSubDef@VCGiftDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCGiftDef@@@@@Z` | `?GetSubDef@CThingBaseDef@@QAE_NPAUCDefPointer_CGiftDef@@@Z` | GETSUBDEF_BODY, engine/CGiftDef.h (0x00894BF0) |
| 0x008C2810 CCombatAction_StrikeResponseMazeDoForcePush::FinishAction | 0x008C3510 `??$GetSubDef@VCMazeBattleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCMazeBattleDef@@@@@Z` | `?GetSubDef@CDefClassBase@@QBE_NAAUCMazeBattleDefPointer@@@Z` | GETSUBDEF_NOINLINE, quarantine CMazeBattleDef (0x00956060) |
| 0x008EF390 CTCTavernGameCoinBase::EnterGame | 0x008F00F0 `??$GetSubDef@VCTavernGameCoinBaseDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTavernGameCoinBaseDef@@@@@Z` | `?GetDef@CThingDefHolder@@QAEXPAUCDefPointer@@@Z` | 0x008EF520's `template<> inline` specialization |
| 0x008EFA00 CTCTavernGameCoinBase::AddNewCoin | the same | `?GetDef@CThingDefHolder@@QAE_NPAUCDefPointer@@@Z` | the same |

Each row keeps its landed model; only the def side (local def class, def pointer struct, local CDefClassBase / holder and the same-TU
stand-in body with its made-up FindDef callee) moves onto the shared headers, and the +0x70 word takes the shared def-pointer type. The visible
noinline body does the stand-in's job (the def stays in a register). Gained pick-any copies, compared with tools/comdats.py (size, bytes and
relocation names): GetSubDef<CGiftDef> 600218b58f2c, GetSubDef<CMazeBattleDef> 9f8cb225017f and GetSubDef<CTavernGameCoinBaseDef> 6b64fbca8bec,
the same in the home, the witness and the binder (182 bytes each). 0x008EF390 also drops HEAD's CDefReference (the def is read through the
CDefPointer, as retail's source would), and 0x008FA280 / 0x008EFA00 get full Leaf lines.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings (the 4 owners keep HEAD's local models: HDR_AS_HEAD.txt) |
| residual census | 0 |
| regrade | 4 / 4 RELOCATION_MATCH with test PASS (strict leaf) |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes |
| leaf equality | LEAFEQ 4 / 4 |
| owner link (7b) | 3 LNK2005 lines on both sides, 0 gained (existing home NODUPLICATES v pick-any debt, S2_SUBDEF-4) |
| tracker | 3 moves == EXPECTED_MOVES |

## Findings (`FINDINGS.tsv`)
- S2_SUBDEF-1: why the def side moves (a letters respell would make the stand-in body a different copy of the PDB name).
- S2_SUBDEF-2: the three SnowTroll binders are ported and pass but are held: LEAFEQ cannot name an anonymous-namespace leaf portably.
- S2_SUBDEF-3: Leaf lines fixed. S2_SUBDEF-4: NODUPLICATES homes v pick-any copies, as HEAD's witnesses.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SUBDEF \
      "land: four GetSubDef binders call the template by its PDB name on the shared def headers, dropping their stand-in bodies (PLAN3 kit S2_SUBDEF)" \
      "PLAN3 N2 S2_SUBDEF: 4 callee respells (LEAFEQ 4 / 4), identical pick-any copies, 3 tracker moves to agree_pdb, 4 table deletes."
