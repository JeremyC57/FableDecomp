# Landing DEF11 (2026-12-06): pdcbE (four ParentDefClassBase owners), csj (ControlledStrafeJump), b1 (CWorld::EAControlledCreatureRoll)

| record | rows | kind |
|---|---|---|
| `..._def11_pdcbE` | 0x0062FE60 / 0x006303C0 NUISystem::CUIDef ctors (`FABLE_RETAIL_CPARENTDEFCLASSBASE` turned on; own bytes identical), 0x00434540 CEngineVideoOptionsDef::Alloc (new add-only `_PARENT_OVERRIDES` on CEngineVideoOptionsDef.h), 0x00F29FA0 CRegionScriptDef::Alloc (existing opt-ins) | self unchanged; their `??_GCParentDefClassBase` copies become retail's 19-instruction one |
| `..._def11_csj` | 0x0085C190 `??0CCombatAction_ControlledStrafeJump@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVC3DVector@@2@Z` (new add-only `_C3DVECTOR_MEMBERS`), thin 0x0085C310 `??_GCCombatAction_ControlledStrafeJump@@UAEPAXI@Z` (+ relabel) | ports |
| this (b1) | 0x0062D3D0 `CWorld::EAControlledCreatureRoll` (new row) + `?g_RollingWithProjectileWeaponEnabled@@3_NA` -> 0x013B86E6 (descriptive, its only reader) | new row |

Coordinator checks: the two headers are add-only and unchanged at HEAD since the agent's base; their 77 landed includers preprocess
identically. land_check pre PASS x2; land 6 (pdcbE re-landed, below); tracker over the round exactly the 2 expected moves (csj;
agree_pdb 33,453); pk: csj 0 NEQ, pdcbE 2 NEQ debt lines identical in HEAD's objects; witness OK. b1: RELOCATION_MATCH strict, objcheck9 0;
its landing binds the csj reference-form ctor at 0x0085C190 (one spelling there). Slot reader: 15 lines applied; conflicts queued
(`PRIORITY def13`: 0x00434110, 0x006314B0, 0x00631510) or already known (0x00857D10, 0x004303F0; `??_E` aliases not applied).
- **pdcbE's first land attempt held all four rows:** its RESULTS.tsv carried prose in the old / new columns, so land_scripted's graded-symbol
  check could not match; the sources were restored automatically. The coordinator set both columns to the (unchanged) self symbol and
  re-landed: 4 landed, 0 held.

## Rulings on RULINGS_NEEDED.tsv
1. **0x006772D0's port:** `engine/CThingComponentSet.h` and `engine/CSmallVector.h` are granted to the def lane for it, add-only opt-ins only;
   CSmallVector.h is a widely included template header, so its proof is the transitive includer compare. That releases pdcbG.
2. **The 1-instruction `??1CParentDefClassBase` copies** in 0x00430430 / 0x00431DF0 / 0x0067C4D0 / 0x00679560 (0x00430300 is 12): now tracked
   (`PRIORITY def13` debt line); settle them in the pdcbG unit.
3. **pdcbE ahead of pdcbG: accepted** (no name bound, no table line, no new NEQ, no tracker move; four of the five short copies are gone).
4. **0x00746EB0:** the self takes its PDB spelling (search all three sets for the stealth-TC member); the callers 0x0062AA70 / 0x0062AB00 bind
   that spelling; if no PDB name exists, a best-guess name with a descriptive line replaces `?EditWorldUpdate@@YI_NPAUS@@@Z`.
