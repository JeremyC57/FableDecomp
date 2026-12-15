# Plan 3 kit S2_QM: the two ActivateMultipleQuests script methods take their PDB names on the shared headers

Staged and gated; nothing landed. PLAN3 N2 item 6 (CQuestManager / CPlayerGui member-declaration rounds), first part.
- 2 landed rows change (0x00892EA0, 0x00892EE0, both at or above 0x00840000), sources and tests. No shared header changes.
- 2 new selves (6b: 0 copies). `reloc_bindings.tsv`: 2 deletes.
- 3 tracker moves: 0x00892EA0 / 0x00892EE0 rtti_identified -> agree_pdb, 0x004B4260 split_fixable -> agree_pdb.
- No K02 / K02b / n13 / N1 row or address.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_S2_QM_GATES_PASS`.

| row | was | now | proof |
|---|---|---|---|
| 0x00892EA0 | `?CGameScriptInterface_ActivateMultipleQuests@@YGXPBX@Z` calling the row-local `?Activate@CQuestMgr@@QAEXPBXHH@Z` | Ego_r 0x008D0030 `?ActivateMultipleQuests@CGameScriptInterface@@UBEXABV?$CArray@VCCharString@@@@@Z`, calling `?ActivateMultipleQuests@CQuestManager@@QAE_NABV?$CArray@VCCharString@@@@_N1@Z` (0x004B4260) | LEAFEQ 23 bytes |
| 0x00892EE0 | `?CGameScriptInterface_ActivateMultipleQuestsWithoutLoadingResources@@YGXABUCCharStringArray@@@Z`, callee `?Activate@CQuestMgr@@QAEXABUCCharStringArray@@HH@Z` | Ego_r 0x008D0070 `?ActivateMultipleQuestsWithoutLoadingResources@CGameScriptInterface@@UBEXABV?$CArray@VCCharString@@@@@Z`, the same callee | LEAFEQ 23 bytes |

Both reach the manager through CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get() (0x013B89FC PClass), as before. Opt-ins used:
FABLE_RETAIL_NSCRIPT, FABLE_RETAIL_CQUESTMANAGER, FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE. Tables: TABLE_CHANGES deletes the two
CQuestMgr stand-in lines at 0x004B4260 (the PDB name is bound there, witness 0x004B4A10); SELF_SYMBOLS 2, RENAMED 2, RESIDUAL_OK 4.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings; 4 test notes (HDR_GATE.txt): the tests model CGameScriptInterface / CQuestManager by mangled name, because the singleton slot PClass is private in the shared header (the landed 0x006E7510 test's pattern) |
| residual census | 0 |
| regrade | 2 / 2 with test PASS (strict headers + strict leaf) |
| pk_all | 0 NEQ gained |
| vtgate2 | no vftable objects |
| 6b + new-self check | 0 clashes; 2 new selves, 0 define a copy |
| leaf equality | LEAFEQ 2 / 2 |
| owner link (7b, with 0x004B4A10) | 0 LNK2005 |
| tracker | 3 moves == EXPECTED_MOVES |

## Findings (`FINDINGS.tsv`)
- S2_QM-1 / -2: the free stand-ins and the opt-ins the members need; the tests are mangled-name models.
- S2_QM-3: 0x00892F80 held (its two CQuestManager members sit in layout branches; Rest under another opt-in).
- S2_QM-4: the GetSubDef binders held: their def classes need StatGetTypeName declarations first.
- S2_QM-5: CModeBase nested is the n13 trap (engine/CModeStandBase.h); not built.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_QM \
      "land: the two ActivateMultipleQuests script methods take their PDB names on the shared headers (PLAN3 kit S2_QM)" \
      "PLAN3 N2 S2_QM: 2 ports (LEAFEQ 2 / 2), 2 new selves, 3 tracker moves to agree_pdb, 2 table deletes."
