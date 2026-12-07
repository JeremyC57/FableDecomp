# runs/uMF (agent BEH36, 2026-12-07): 0x009212C0 CAIStateGroup_MinionFollowThing::OnActivate binder port onto NCreatureMode.h (moves 0x0085F3E0 / 0x0085F600) -- READY PENDING RULING (partial port; one row; stands on HEAD alone)

| address | change | grade (no overlay: HEADERS/ empty) |
|---|---|---|
| 0x009212C0 | partial port (the NF557-3 shape NF559 used on this row): the row-local global `bool __fastcall IsAbleToMove(CThing*)` / `void __fastcall RemoveMovementBlockingModes(CThing*)` declarations replaced by the shared engine/NCreatureMode.h opt-ins `_ISABLETOMOVE` / `_REMOVEMOVEMENTBLOCKINGMODES` (Ego_r + FableWin `?IsAbleToMove@NCreatureMode@@YI_NABVCThing@@@Z` / `?RemoveMovementBlockingModes@NCreatureMode@@YIXAAVCThing@@@Z`; uMB added the second); the calls pass `*GetBrainCreature(PBrain)`. Self unchanged (agree_pdb). Every other helper model stays HEAD's row-local one. | RELOCATION_MATCH PASS (strict leaf; headers non-strict as HEAD: the row-local CThing / CAIBrain / CTCFollowed models fail strict headers, unchanged from HEAD; HEAD test) |

TABLE_CHANGES (witness 0x009212C0): delete `?IsAbleToMove@@YI_NPAVCThing@@@Z` and `?RemoveMovementBlockingModes@@YIXPAVCThing@@@Z` (0x009212C0 was their last emitter since the beh35 uMB
rewitness; grep finds no other declaration; the PDB lines are bound, witness 0x00714370).
EXPECTED_MOVES (trksim2): 0x0085F3E0 split_fixable -> agree_pdb; 0x0085F600 split_fixable -> agree_pdb.
Checks: pk EQ=1 NEQ=0; vtgate2 GATE2 OK; relocation symbols: every `??` a reloc_bindings line or landed self (logs/relocs.txt); land_check pre (no-claim) PASS; no header change.
Ruling (RULINGS_NEEDED): supporting precedent NF557-3 / NF559 (this row's helper models kept row-local); against it landing beh32 ruling 2 (a pointer -> reference
shape change on a row-local model held for a shared-header port). Accept with the full port onto CThing.h / CTCFollowed.h / CTCRegionFollower.h / the
physics TC as debt, or hold it for the full port (RULINGS_NEEDED).
