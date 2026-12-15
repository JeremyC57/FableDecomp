# Plan 3 kit S2_05 (covers PLAN3 S2_05 and S2_06): four script-interface and message rows take their PDB spellings in place

Staged and gated; nothing landed. PLAN3 N2 sweep kits S2_05 (rows 0x00890250..0x008986D0) and S2_06 (to 0x008AF120) in one kit:
- 46 of their 62 lines are header_test_first. Their 16 respell lines fit one landing (FINDINGS S2_05-1).
- Built with `naming_batch/respell_batch.py`; gated by the shared kit gate (stub `land_check.sh`).
- No row below 0x00840000 is edited; no K02 / K02b / n13 address or row is touched.
- 4 landed rows change, 3 `reloc_bindings.tsv` adds, 4 tracker moves.

Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_S2_05_GATES_PASS` (`logs/land_check.log`).

## Rate (PILOT.tsv; column 2 names the PLAN3 kit)
- **4 PASS, 9 HELD, 3 LEFT (STLport, N1), 46 NOT_ATTEMPTED (header_test_first).**
- respell_existing_model route: **4 / 16 = 25 %**; without the STLport lines **4 / 13 = 31 %**.
  - S2_05 alone: 1 / 5.
  - S2_06 alone: 3 / 11, or 3 / 8 without STL.

## Changes (each proven by OBJEQ_RENAME against HEAD; Ego_r + FableWin spellings)
| row | was | now |
|---|---|---|
| 0x008954A0 CGameScriptInterface::EntityFollowThing | `QBE` | `virtual` (`UBE`) |
| 0x008A37B0 CGameScriptInterface::GetScriptingStateGroup | `QAEK` (unsigned long) | `virtual EScriptingStateGroups` (engine/EScriptingStateGroups.h); the TC stand-in member is CTCAIScratchpad::ScriptingStateGroup (+0x38) |
| 0x008A5FF0 CGameScriptInterface::SetKillSelfAndStealableItemAfterReachingDestination | `QAE(CScriptThing, unsigned char)` | `virtual (CScriptThing, bool)` |
| 0x008AD050 CMessageEventManager::ForEachMessage<...MsgOnLevelLoaded_Callback> | `QAEJ ... AAU` | `QBE?BJ ... ABU`: a const member returning `const long`; the callback by const reference |

0x008AD050 needs 5 map lines: the self, the callback's operator() (now const, the PDB `QBE`), and the local CList's begin / end (now const).
Those four are pick-any inlines of the row; no table line is written for them.

`reloc_bindings.tsv`: 3 adds, the PDB selves of 0x008954A0, 0x008A37B0, 0x008A5FF0 bound by their own rows.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 4 staged sources, 0 gained warnings (all HDR_AS_HEAD) |
| regrade | 4 / 4 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 4 / 4 |
| pk_all | 0 NEQ gained |
| vtgate2 | 2 objects with a vftable, 2 OK |
| strong-definition pre-check | 6 self hits compiled, 0 clashes |
| owner link | 0 LNK2005 (HEAD 0) |
| residual-binder census | 0 |
| tracker | 4 moves, all in EXPECTED_MOVES: 0x008AD050 split_fixable -> agree_pdb; 0x008954A0 / 0x008A37B0 / 0x008A5FF0 rtti_identified -> agree_pdb |

## Held (PILOT.tsv, FINDINGS.tsv, T3_ADD.tsv)
- **Five rows define the CThingSearchTools / CTCEntityEvents template instances on row-local `*Methods` subclasses of headered
  classes.** Respelling them is the n13 shape, so they go to one header-port family.
- **ShowOnScreenMessage and TryToRespawnDefNamed pass their PDB argument types on to stand-in callees.** Those callees (0x0043A2A0
  CPlayerGui, 0x0065B349 CTCVillage) are header_test_first lines of the same kit.
- **0x00593666 GetDef and 0x008ABF20 FindMostRecentMessage** need the class / template models.

## Landing
Independent of the other kits; touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_05 \
      "land: four script-interface and message rows take their PDB spellings in place (PLAN3 kits S2_05 + S2_06)" \
      "PLAN3 N2 S2_05 (+S2_06): objeq_rename 4 / 4, 0 LNK2005, 4 tracker moves, 3 table adds; 12 held / left, 46 header-first."
