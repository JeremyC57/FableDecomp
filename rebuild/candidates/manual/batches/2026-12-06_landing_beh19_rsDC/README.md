# Landing BEH19 (2026-12-06): 0x00835AA0 CThingDeadCreature::CreateFromDef (rsDC); rsC held

| record | rows | kind |
|---|---|---|
| this (rsDC) | 0x00835AA0 `?CreateFromDef@CThingDeadCreature@@MAEXABVCThingBaseDef@@@Z` (Ego_r + FableWin; retail CThingDeadCreature vftable 0x01272B04 slot 15), off its local model onto engine/CThingDeadCreature.h with a new add-only `_CREATEFROMDEF` opt-in (`PRIORITY beh19`) | port |

Coordinator checks: header base unchanged since the agent's worktree (619989759f); the diff is 8 added lines inside a new `#ifdef` nothing
defines. land_check pre PASS at HEAD be10a8ecc9; land 1, 0 held; tracker exactly the 1 expected move (agree_unverified -> agree_pdb;
agree_pdb 33,486); pk 0 NEQ; witness OK.

## Rulings on RULINGS_NEEDED.tsv
1. **rsC (0x004C9030 CThing::CThing) stays held: option (b).** Landing it alone would leave 0x004C9030 with two spellings (the new
   `??0CThing@@IAE@K@Z` self against the QAE alias its binders 0x005296B0 / 0x008385B0 still bind, plus the made-up
   `??0CThing@N_004c9030@@QAE@J@Z` 0x00838530 binds) and would move NoThings 0x013B8A20 from agree_descriptive to split_fixable. BEH12's
   ruling (rsC lands with its binders) stands. The staged rsC / rsCx runs stay in the BEH19 workspace for BEH20 to extend; T3 nf310 is not
   waived (option c) because the destructor 0x004C8310 is that line's own port.
2. **The bitset ctor inside `bitset` is accepted** (bytes identical; keeps fable_containers.h's line-2351 abort where it is). Lands with rsC.
3. **fable_containers.h `FABLE_RETAIL_STLP_BITSET_CTOR` is granted** (add-only, per TU) to the BEH lane, landing with rsC.

Next (`PRIORITY beh20`): the CThingPhysical cascade (header override opt-in for the eleven undeclared slot overrides and the dtor, a typed
HealthOverTimeEffects, and the self respells 0x005297A0 IsFragile, 0x005297F0 PeekPMaterial, 0x006A68F0 ModifyHealth), then binder
0x005296B0; then CThingGameObject (incl. 0x005298E0 SetThingStandingOn) and CThingVillage for 0x005299C0; CThingNoise for 0x008385B0;
0x00838530's made-up alias; then rsC lands with all of them.

Worktree HEAD at hand-back 619989759f; landed on be10a8ecc9.
