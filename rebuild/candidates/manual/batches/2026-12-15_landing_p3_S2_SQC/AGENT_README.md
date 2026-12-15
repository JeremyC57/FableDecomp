# Plan 3 kit S2_SQC: SetQuestAsCompleted takes its PDB name, and both quest-result script methods call Rest by name

Staged and gated; nothing landed. PLAN3 N2 item 1 (S2_QM-3, held 0x00892F80).
- 2 landed rows change (0x00892F80, 0x00892FD0, both at or above 0x00840000), sources and tests. No shared header changes.
- 1 new self (6b: 0 copies). `reloc_bindings.tsv`: 4 deletes (row-local stand-ins whose PDB names are bound already).
- 4 tracker moves to agree_pdb: 0x00892F80 rtti_identified; 0x004B1D30, 0x004B0160, 0x006E71F0 split_fixable (their stand-in spellings go).
- No K02 / K02b / n13 / N1 row or address.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_S2_SQC_GATES_PASS`.

| row | was | now | proof |
|---|---|---|---|
| 0x00892F80 | `?CGameScriptInterface_SetQuestAsCompleted@@YIXPAVCGameScriptInterface@@HHDHH@Z` (free __fastcall stand-in) calling the row-local `CQuestMgr::Notify` / `CQuestMgr::Reload` and `CGameScriptInterface_Methods::SetQuestProgress` | Ego_r / FableWin `?SetQuestAsCompleted@CGameScriptInterface@@UBEXABVCCharString@@_N11@Z` (vtable slot 288) calling `?SetQuestAsCompleted@CQuestManager@@QAE_NABVCCharString@@_N11@Z` (0x004B1D30), `?OnQuestFinishScreenDisplayed@CQuestManager@@QAE_NABVCCharString@@@Z` (0x004B0160) and `?Rest@CGameScriptInterface@@IBEXM@Z` (0x006E71F0) | LEAFEQ 79 bytes |
| 0x00892FD0 | self unchanged; callee 0x006E71F0 as `?applyFloat@CGameScriptInterface_Methods@@QAEXM@Z` | `?Rest@CGameScriptInterface@@IBEXM@Z` | LEAFEQ 79 bytes |

Opt-ins: FABLE_RETAIL_NSCRIPT, FABLE_RETAIL_CGAMESCRIPTINTERFACE_ENDCUTFADE_CALLEES (Rest, as 0x0088E4F0), FABLE_RETAIL_CQUESTMANAGER,
FABLE_RETAIL_CQUESTMANAGER_COMPLETE_PASS26 (as the home 0x004B1D30), FABLE_RETAIL_CQUESTMANAGER_FINISHSCREEN (as 0x00892FD0). Tables: TABLE_CHANGES
deletes the four stand-in lines; SELF_SYMBOLS 1 (replace), RENAMED 1, RESIDUAL_OK 5.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings (test notes in HDR_GATE.txt: mangled-name models, as S2_QM) |
| residual census | 0 |
| regrade | 2 / 2 RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | 0 NEQ gained |
| vtgate2 | no vftable objects |
| 6b + new-self check | 0 clashes; 1 new self, 0 define a copy |
| leaf equality | LEAFEQ 2 / 2 |
| owner link (7b, with 0x004B4A10) | 0 LNK2005 |
| tracker | 4 moves == EXPECTED_MOVES |

## Findings (`FINDINGS.tsv`)
- S2_SQC-1: S2_QM-3 needed no header round: COMPLETE_PASS26 + FINISHSCREEN + ENDCUTFADE_CALLEES declare all three callees.
- S2_SQC-2: the sibling 0x00892FD0's applyFloat stand-in respelled to Rest.
- S2_SQC-3: tests are mangled-name models over all three branches.

## Landing
Independent of the other pending kits (S2_QM touches 0x00892EA0 / 0x00892EE0 only).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SQC \
      "land: SetQuestAsCompleted takes its PDB name as a CGameScriptInterface member, and both quest-result script methods call Rest by name (PLAN3 kit S2_SQC)" \
      "PLAN3 N2 S2_SQC: 1 port + 1 callee respell (LEAFEQ 2 / 2), 1 new self, 4 tracker moves to agree_pdb, 4 table deletes."
