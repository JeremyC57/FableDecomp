# Landing BEH20 (2026-12-06): CThingPhysical slot respells (rsPA + rsPA2) and CThingPhysical::Save with its binder (rsPB); rsPC held

| record | rows | kind |
|---|---|---|
| this (rsPA) + `..._rsPA2` | slots of `??_7CThingPhysical` onto engine/CThingPhysical.h: 0x005297A0 made-up `?Get@T@@QAE_NXZ` -> `?IsFragile@CThingPhysical@@UBE_NXZ` (FableWin, one PDB set; relabelled), 0x005297F0 `?PeekPMaterial@CThingPhysical@@UBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ`, 0x006A68F0 `?ModifyHealth@CThingPhysical@@UAEXM_N@Z` | respell / port |
| `..._rsPB` | 0x006A4BA0 `?Save@CThingPhysical@@MAEXAAVCCharString@@@Z` (both PDBs protected) + binder 0x0083BF90 CThingSwitch::Save on CThingSwitch.h `_SAVE`; TABLE_CHANGES UAE -> MAE | port x2 |

Coordinator checks: header bases unchanged since the agent's worktree (08fb8bfc51); every diff add-only inside new `#ifdef`s nothing defines
(CThingPhysical.h `_OVERRIDES` / `_HEALTHOVERTIMEEFFECTS` / `_INTERNALMODIFYHEALTH`, CThingSwitch.h `_SAVE`, CThing.h `_ORIGINAL_SAVE`
(BEH14's staged block, landing now with rsPB)); BEH20's includer proofs 2,053 / 5,026 SAME (one `__FILE__` path DIFF, path-normalised
SAME). land_check pre PASS x2; relabel 0x005297A0; land: rsPA 2 of 3 (0x005297A0 held: its new behaviour test printed
`005297a0_TEST PASS` while the row's registered PassPattern is `PASS_005297a0`), rsPB 2. I re-landed 0x005297A0 as rsPA2 with the agent's test
printing the registered pattern (pre's only FAIL was the stale-payload check, from the relabel I had applied: the payload's module / name
moved from `_global` / `Stub_ReturnZero`; orig equal to HEAD). Tracker over all three exactly the 4 expected moves (agree_pdb 33,497);
pk 0 NEQ x3; witness OK x3.

## Ruling on RULINGS_NEEDED.tsv
1. **rsPC (binder 0x005296B0 CThingPhysical ctor + thin `??_GCThingPhysical` 0x005297D0) stays held: option (b).** Besides T3 nf374
   naming 0x005296B0, its table change binds `??0CThing@@IAE@K@Z` at 0x004C9030 while that address's self is still the QAE spelling (rsC
   not landed): two names on one address. It lands with rsC, using BEH20's CThing.h (with `_OPERATORDELETE`), not BEH19's copy.

Next (`PRIORITY beh21`): 0x005299C0 (CThingGameObject.h / CThingVillage.h override opt-ins; self respells 0x005298E0, 0x00838A40,
0x00838BA0, 0x0083B610, 0x00529A20; thin `??_G` 0x005298C0; the +0x24 PThingStandingOn construction DIFF); CThingNoise for 0x008385B0 /
0x00838530; then rsC + rsPC together. NAME_FIXES also lists the CThingPhysical slot owners 0x006A4CF0 OnDie, 0x006A5AF0 SerialiseGameState,
0x006A4D20 OnCreate, 0x006A6880 WorldUpdate and 0x004C73B0 `??3CThing@@KIXPAX@Z`.

Worktree HEAD at hand-back 08fb8bfc51; landed on 81d9989781.
