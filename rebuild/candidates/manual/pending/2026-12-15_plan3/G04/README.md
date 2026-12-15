# PLAN3 kit G04: the last two made-up binders of 0x005ED860 call CThingSearchTools::GetAllThings by its PDB name, and 0x008A7E00 gets its own

Staged and gated; nothing landed. This finishes the 0x005ED860 family started by G01 and G03 (the two T3 binder ports G03 booked). The
coordinator assigned both rows to this agent.

## The rows (in place)
| row | was | now |
|---|---|---|
| 0x008A7D60 CGameScriptInterface::GetThingWithScriptName | bound 0x005ED860 as the made-up `?FindThingsWithScriptName@CThingScriptNameSearch_Retail@@...`, with a strong same-TU stand-in body, on local CCharString / CThing_Retail / CWorld / vector models | binds `??$GetAllThings@VCThing@@V?$vector@PAVCThing@@...@CThingSearchTools@@QBEX...@Z` (Ego_r + FableWin) |
| 0x008A7E00 CGameScriptInterface::GetRandomThingWithScriptName | self `?GetRandomThingWithScriptName@CGameScriptInterfaceMethods@@QBE?AUScriptMethods@@ABVCCharString@@@Z` (made-up subclass), on a quarantined CThing donor projection | self `?GetRandomThingWithScriptName@CGameScriptInterface@@UBE?AVCScriptThing@@ABVCCharString@@@Z` (Ego_r + FableWin, slot 74 of engine/CGameScriptInterface.h) |

Both rows now use the shared headers, in the same form as 0x008A8570 (G01 / G03):
- CThingSearchTools.h with the G03 opt-ins (ALLTHINGSBODY + _EGOD, CTHING_SCANINCLUSION_ISALIVE, CTHING_STATTYPEFLAGS);
- CThingFilter_HasScriptName.h, CWorld.h, CScriptThing.h and CGameScriptInterface.h;
- GFRandom.h for 0x008A7E00's index: the inline GFRandom with GFROR13 0x00497890, seeded by CWorld::GetWorldSeed 0x0049D810.

Their GetAllThings copies are comdat_cmp IDENTICAL to G03's home object (`logs/COMDAT_CMP_GetAllThings_*`).

0x008A7E00's respelt callees, each bound to the address the census reads:

| was | now | address |
|---|---|---|
| `??0CopyString@@QAE@ABVCCharString@@@Z` | `??0CCharString@@QAE@ABV0@@Z` | 0x0099EC30 |
| `??_7ScriptMethods@@6B@` | `??_7CScriptThing@@6B@` | 0x01238C8C |
| `?GetScriptThing@CThingNative@@QBE?AUScriptMethods@@XZ` | `?GetScriptThing@CThing@@QBE?AVCScriptThing@@XZ` | 0x004C7E50 |
| the search | GetAllThings | 0x005ED860 |

0x008A7D60's GetScriptThing goes from `CThing_Retail` (QAE) to CThing's (QBE).

## Proof (`logs/`)
| gate | result |
|---|---|
| regrade | 2 / 2 RELOCATION_MATCH, test PASS (strict headers + strict leaf) |
| leaves | LEAFEQ PASS: 0x008A7D60 151 bytes (3 map lines), 0x008A7E00 190 bytes (5 map lines): same instructions, only the mapped names differ |
| pk_all | 0 NEQ gained |
| vtgate2 | 2 objects, OK |
| 6b | 0 clashes. The one new self has no other landed definer |
| owner link | 0 LNK2005 |
| residual census | 0, after 5 RESIDUAL_OK lines: the old names' only text hits are the rows' own host-side behaviour tests, which define their own models and are linked into no image object |
| tracker | 1 move: 0x008A7E00 rtti_identified -> agree_pdb |

Table: 4 deletes, each the only binder's line:
- `FindThingsWithScriptName` at 0x005ED860;
- `GetAllWithScriptName` at 0x005ED860;
- `??0CopyString` at 0x0099EC30;
- `?GetScriptThing@CThing_Retail@@QAE...` at 0x004C7E50.

All the new spellings are already in the table. `??_7ScriptMethods` and `CThingNative::GetScriptThing` keep their lines, because other
landed rows still bind them.

Gated at the commit in `logs/GATED_AT.txt`, before G03 landed: `KIT_G04_GATES_PASS`.

## Landing order
**Land after G03.** G04 does not need G03's sources: both rows use existing header variants. The tracker does.
- With G04 alone, 0x005ED860 still has G03's old self.
- With both landed, 0x005ED860 has the one spelling and moves split_fixable -> agree_pdb.

Whichever of the two lands second should list that move. If G03 lands first, add `005ed860 split_fixable agree_pdb` to this kit's
EXPECTED_MOVES.tsv, or regate it. The rest of the gate does not depend on the order.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh G04 \
      "land: 0x008A7D60 and 0x008A7E00 call CThingSearchTools::GetAllThings by its PDB name on the shared header, and 0x008A7E00 takes its PDB self (PLAN3 kit G04)" \
      "PLAN3 G04: LEAFEQ x2, copies IDENTICAL to G03's home, 4 table deletes; with G03, 0x005ED860 has one spelling."
