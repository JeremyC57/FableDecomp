# Missing-code kit MC2_BOAST_1: the 19 unlanded CHeroBoastsScript boast watch threads, 0x00CE3D90..0x00CE61B0, as new manifest rows

This kit is staged and gated; nothing is landed. It covers the 19 missing109 addresses in CHeroBoastsScript, all from `$S/missing_code/REFERENCED.tsv`.
Each one had no manifest row and is now a new row (NEW_ROWS manifest `add`, BOUNDS line, oracle line, self_symbols line).
Gated on origin/FullDecomp 8f5b38d264 (`logs/GATED_AT.txt`): `KIT_MC2_BOAST_1_GATES_PASS`.

## Identity (two sources for each row)
- **PDB names:** Ego_r.pdb and FableWin.pdb both carry each decorated name `?Boast<X>@CHeroBoastsScript@NScript@@QAEXVCCharString@@@Z`.
- **The one reference:** the landed CHeroBoastsScript::ControlNewBoast 0x00CE1C90 stores each address into the
  CSpawnedFunc1<CHeroBoastsScript, CCharString> it builds. The store sits next to a thread-name literal that is exactly the function
  name (the store site and literal address are cited in each source header).
- **Binding:** `reloc_bindings.tsv` already binds each symbol at its address from 0x00CE1C90, so there are no table changes.
- **Retail does call them.** The address goes into the spawned thread object, and the thread runs it.

## Rows
| address | function | bytes | grade |
|---|---|---:|---|
| 0x00CE3D90 | BoastUseNoWeapons | 434 | RELOCATION_MATCH, test PASS |
| 0x00CE3F50 | BoastDoQuestNaked | 384 | RELOCATION_MATCH, test PASS |
| 0x00CE4290 | BoastTakeNoDamage | 382 | RELOCATION_MATCH, test PASS |
| 0x00CE4410 | BoastOrchardFarmNoArtefactsLost | 494 | RELOCATION_MATCH, test PASS |
| 0x00CE4770 | BoastDarkwoodSaveAllTraders | 296 | RELOCATION_MATCH, test PASS |
| 0x00CE48A0 | BoastDarkwoodPickpocketedAllTraders | 404 | RELOCATION_MATCH, test PASS |
| 0x00CE4A40 | BoastMadBomberNoBombsExplode | 296 | RELOCATION_MATCH, test PASS |
| 0x00CE4DF0 | BoastHobbeCaveBoyUnharmed | 296 | RELOCATION_MATCH, test PASS |
| 0x00CE4F20 | BoastBanditCampKillNoBandits | 296 | RELOCATION_MATCH, test PASS |
| 0x00CE5250 | BoastOrchardFarmKillNoBandits | 333 | RELOCATION_MATCH, test PASS |
| 0x00CE53A0 | BoastOrchardFarmKillNoGuards | 333 | RELOCATION_MATCH, test PASS |
| 0x00CE54F0 | BoastBanditCampKillManyBandits | 296 | RELOCATION_MATCH, test PASS |
| 0x00CE57A0 | BoastAmbushTradersKillAllGuards | 312 | RELOCATION_MATCH, test PASS |
| 0x00CE58E0 | BoastAmbushTradersKillAllTraders | 312 | RELOCATION_MATCH, test PASS |
| 0x00CE5A20 | BoastAmbushTradersKillNone | 317 | RELOCATION_MATCH, test PASS |
| 0x00CE5B60 | BoastAmbushTradersUnassisted | 288 | RELOCATION_MATCH, test PASS |
| 0x00CE5C80 | BoastBountyHuntTimeLimit | 397 | RELOCATION_MATCH, test PASS |
| 0x00CE6090 | BoastHangingTreeProtectAllGuards | 280 | RELOCATION_MATCH, test PASS |
| 0x00CE61B0 | BoastHangingTreeProtectAllBandits | 280 | RELOCATION_MATCH, test PASS |

## Model
- **Headers:** shared headers only.
  - `FABLE_RETAIL_NSCRIPT` CLevelScriptBase<CQ_SunnyvaleMasterData> (Game +0x40, MasterScriptData +0x44).
  - CGameScriptInterfaceBase virtuals.
  - `engine/CQ_SunnyvaleMasterData.h` (Ego_r field names and offsets).
  - `FABLE_RETAIL_CCHARSTRING` fable_string.h.
  - Two rows (0x00CE3D90, 0x00CE3F50) also include `engine/CScriptThing.h`, `engine/CCountedPointer.h` and the real EHeroAbility enum
    (`FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26`; HERO_ABILITY_PHYSICAL_SHIELD_SPELL = 4).
  - The only local class is `NScript::CHeroBoastsScript`, which has no shared header (as for the 29 landed siblings).
- **Body shape:** the landed sibling shape (0x00CE5050 BoastBreakSiegeNoAssistance): a rotated `while (!IsActiveThreadTerminating())`
  watch, where each report is re-guarded by IsActiveThreadTerminating() and the failure screen is DisplayGameInfo plus a
  MsgIsGameInfoClickedPast wait.
- **Objects:** each row object defines only its leaf and its string literal(s).
- **Tests:** self-contained. Each test runs the row body against a scripted fake game: every outcome (completed, failed, the
  info-screen path, termination on entry and mid-wait), plus a check that a deliberately wrong expectation fails.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy (1e) | 0 gained warnings |
| new rows (2) | catalog 19, manifest 19, oracle 19, bounds 19 |
| regrade (4) | 19 / 19 RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (5) | 0 NEQ |
| 6b / row link (7) | 0 clashes, 0 LNK2005 |
| tracker (8) | 0 moves. All 19 were already `agree_pdb` through the 0x00CE1C90 binders; they become landed. EXPECTED_MOVES is empty |

## Landing
- Queue subject: `land: MC2_BOAST_1, the 19 missing CHeroBoastsScript boast watch threads become new rows under their PDB names, 19 rows (missing-code kit MC2_BOAST_1)`
- Body: `Nineteen missing109 bodies (0x00CE3D90..0x00CE61B0) had no manifest row. Each is named by Ego_r.pdb and FableWin.pdb and stored by ControlNewBoast 0x00CE1C90 beside a thread-name literal of the same name. Each is now a clean C++ row on the shared NScript / CQ_SunnyvaleMasterData headers, RELOCATION_MATCH with its test PASS. There are 19 new manifest and boundary lines, no table changes, and no tracker moves (all were already agree_pdb).`

