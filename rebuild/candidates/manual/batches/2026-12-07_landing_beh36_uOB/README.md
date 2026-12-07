# Landing BEH36 (2026-12-07): uOB (SetCurrentAction PDB callers), uHQ (HoverHornetQueenTakeDamage::Update), uMF (0x009212C0 partial port)

| record | rows | kind |
|---|---|---|
| this (uOB) | 0x00858CC0 CCombatActionBase::OnBlowBlocked ported (calls `SetCurrentAction(const CCreatureActionBase&)`, the PDB ctor); 0x0087CF90 ported and respelt to `??0CCreatureAction_GeneralInterruptedAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@VCCharString@@@Z` (Ego_r + FableWin); 0x008C52C0 ported and respelt to `?FinishAction@CCreatureAction_WaspQueenDeath@@UAEXXZ` (calls `?Detach@CTCDParticleEmitter@@QAEXXZ` 0x006E0DE0); add-only CCreatureAction_GeneralInterruptedAttack.h `_CTOR`; 2 deletes, 2 replaces, 1 HAND rewitness | port x3 |
| `..._beh36_uHQ` | 0x0095B280 full port, self respelt from a made-up `Methods` class to `?Update@CAIStateGroup_HoverHornetQueenTakeDamage@@UAEXXZ`; calls the ctor 0x0095CAC0 (HEAD named it DragonRoar; it is the WaspQueenLashOutAttack ctor); add-only CCreatureAction_WaspQueenLashOutAttack.h `_CTOR`; 2 deletes, 1 replace | port |
| `..._beh36_uMF` | 0x009212C0 partial port: its two NCreatureMode calls move onto the shared NCreatureMode.h declarations (namespace, by reference); the other helpers stay row-local as in HEAD (non-strict headers, as HEAD); 2 deletes | partial port |

## Rulings
1. **uOB vftables accepted with CONFLICT slots as debt** (as landing def27_lr R27-2): 0x0087CF90 slot 43 and 0x008C52C0 slots 11 / 43 / 81 emit
   the PDB spelling where the target's landed self is a stand-in (0x00857D10 GetWeaponTrailUsedInStrikeAction, 0x008C5E90 WaspQueenDie::Clone;
   slot 81 0x008C5B70 HasFrameUpdate bound by a derived line in this landing). Slot counts and `??_G` bytes equal retail. The selves are
   `PRIORITY beh37`.
2. **T3 closed:** nf324 0x00858CC0 (the binder respell is done) and nf314 0x008C52C0 (this run emits the full WaspQueenDie vtable)
   (`T3_CLOSED.tsv`).
3. **T3 nf310 0x006644F0 stays open:** its binder 0x008C2810 reaches the PDB spelling only through a reinterpret_cast on a row-local model;
   the base-class port it asks for is still owed.
4. **HAND rewitness applied** (`?FinishAction@CCombatActionBase@@QAEXXZ` -> 0x00859A20, witness 0x008CF610).
5. **uMF partial port accepted:** the changed declarations come from the shared header (not a reshaped row-local model, so landing beh32 ruling
   2 does not apply) and the grade equals HEAD's; the full port is debt.
6. **Headers:** CCreatureAction_GeneralInterruptedAttack.h and CCreatureAction_WaspQueenLashOutAttack.h (add-only, includer proofs SAME) join the BEH set.

## Coordinator checks
Header bases unchanged since the agent's worktree (05069a843b); hdrcheck2 `=same`; includer proofs 3 / 3 (uOB), 7 / 7 (uHQ). land_check pre
PASS x3 (the two closed T3 lines removed first); land 3 + 1 + 1, 0 held. pk PASS x3 (no NEQ). Witness OK x3; uOB derived 11 slot lines,
slotscreen kept 7 (the CONFLICT slots held), applied. One derived line moved 0x008C5B70 rtti_identified -> agree_pdb (`?HasFrameUpdate@CCreatureAction_WaspQueenDie@@UBE_NXZ`,
FableWin, one PDB set; witnessed by the landed WaspQueenDie vftable), added to the expected moves. Tracker exactly the 10 moves (agree_pdb 33,701).

## Open (`PRIORITY beh37`)
0x00857D10 / 0x008C5E90 selves; SetKiller 0x00669230 + binder 0x00663F50; 0x006E0DE0 Detach access unit; binders 0x00962A90 / 0x0097DA40 /
0x00859A20; 0x009212C0 full port; 0x008FD010 IsStopping (CAIBrain +0x05 unnamed in every PDB layout); 0x0093D180 full port; the behaviour pool.
