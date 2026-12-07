# runs/uSC (agent BEH35, 2026-12-07): 0x006644F0 CThingCreatureBase::SetCurrentAction full port + its three callee rows respelt -- READY (one unit; stands on HEAD alone)

| address | change | grade (overlay = HEADERS/) |
|---|---|---|
| 0x006644F0 | full port (pays the uUA in-place debt): the row-local CThing / CThingCreatureBase / CCreatureActionBase / CTCCombat / CVectorMap models replaced by engine/CThingCreatureBase.h (retail, `_UPDATEACTION`), CThing.h (`GETTC_EXPANDED`: `GetTC(TCI_COMBAT, &combat)`), CCreatureActionBase.h (retail `FULL_MEMBERS` + new add-only `_SETCURRENTACTION`), CTCCombat.h (retail + new add-only `_SETPOSSIBLEQUEUEDACTION`), CCountedPointer.h. The action's virtual slots are the retail ones: +0x10 FinishAction, +0x2C Clone, +0x30 Initialise, +0x68 IsQueuable (HEAD: made-up OnReplaced / Start / IsCombatAction). Self unchanged. | RELOCATION_MATCH PASS strict (new test) |
| 0x00669280 | port + respell `?SetPreceedingPAnimEntry@CCreatureActionBase@@QAEXABV?$CCountedPointer@VCAnimationEntry@@@@@Z` (descriptive, row-local padded class) -> `?SetPPreceedingAnimationEntry@CCreatureActionBase@@QAEXAAV?$CCountedPointer@VCAnimationEntry@@@@@Z` (Ego_r 0x00545550 + FableWin 0x01D941B0; non-const reference) on CCreatureActionBase.h; relabel | RELOCATION_MATCH PASS strict (new test) |
| 0x007332A0 | port + respell `?SetPossibleQueuedAction@CTCCombat_Methods@@QAE_NPAUCCreatureAction@@@Z` (stand-in) -> `?SetPossibleQueuedAction@CTCCombat@@QAE_NABVCCreatureActionBase@@@Z` (Ego_r 0x0074B430 + FableWin 0x025023F0) on CTCCombat.h + CThingCreatureBase.h (`_ACTIONQUERY`, new `_HASQUEUEDACTIONS`) | RELOCATION_MATCH PASS strict (new test) |
| 0x00661F20 | port + respell `?IsActionPointFree@CTCUserActionPointBase_Retail@@QAE_NXZ` (stand-in; propagated label) -> `?HasQueuedActions@CThingCreatureBase@@QBE_NXZ` (Ego_r 0x0053CD70 + FableWin 0x01D93C10; `!PQueuedActions.empty()`, +0x108); relabel | MATCH PASS strict (new test) |

Why 0x00669280 is SetPPreceedingAnimationEntry: both PDB name sets carry the setter (the HEAD row said none survives); its only caller passes the old action's
PAnimEntry (+0x74) and the body stores PPreceedingPAnimEntry (+0x7C); the Ego_r neighbours SetKiller@CThingDeadCreature 0x00545500 / this 0x00545550 /
??0CEventDied@NEntityEvents 0x005455B0 sit in the retail order 0x00669230 / 0x00669280 / 0x00669300 (0x00669300 is the landed CEventDied ctor). The call
site reads the old action's entry through FableWin's inline non-const `?GetPAnimationEntry@CCreatureActionBase@@QAEAAV?$CCountedPointer@VCAnimationEntry@@@@XZ`
(one PDB set) and the finished flag through FableWin's inline `?IsFinished@CCreatureActionBase@@QBE_NXZ` (one PDB set): no Fable.exe copy of either.
Slot names: retail branch of CCreatureActionBase.h (CBaseObject's two slots, then ~, EditUpdate, PerformAction, FinishAction = slot 4 ... Clone 11,
Initialise 12, ... IsQueuable 26); every one is the Ego_r + FableWin `U..` spelling.

Checks: pk 0x006644F0 EQ=4 NEQ=0 NOADDR=14; 0x00669280 EQ=1 NEQ=0; 0x007332A0 / 0x00661F20 NEQ=0. vtgate2 GATE2 OK 4/4 (no vftable emitted).
Relocation symbols (logs/relocs.txt): every `??` is an existing reloc_bindings line or a landed row, plus the two this run respells (bound by the
TABLE_CHANGES replaces, their targets the run's own new selves). ppcheck: not applicable (no Alloc row).
hdrcheck2 (logs/hdrcheck2.txt): CCreatureActionBase.h / CTCCombat.h / CThingCreatureBase.h CHANGED, default and every macro `=same`; includer proof
2,530 / 2,530 SAME (logs/incproof_summary.txt). CTCCombat.h is in neither lane's set (BRIEF_DEF28 = DEF27's: CDefClassBase.h, CSubDefClassBase.h, *Def.h,
C2DVector.h, COpinionReactionManager.h, CReactionFrequencyTraitsArray.h, CSmallVector.h, CThingComponentSet.h); CCreatureActionBase.h granted (landing
beh34 ruling 4); CThingCreatureBase.h is BEH's.
TABLE_CHANGES (2 replace, witness 0x006644F0): `?TakeOver@CCreatureActionBase@@QAEXABUCActionState@@@Z` -> the SetPPreceedingAnimationEntry spelling
(target 0x00669280); `?SetPossibleQueuedAction@CTCCombat@@QAE_NPBVCCreatureActionBase@@@Z` -> the by-reference spelling (target 0x007332A0). relocdiff
HEAD v new (logs/relocdiff.txt): no other line witnessed by a run row stops being emitted (0x007332A0 keeps `?HasQueuedActions` / `?AddQueuedAction`, 0x006644F0 keeps the rest).
relabel.tsv: 0x00669280 CCreatureActionBase::SetPPreceedingAnimationEntry, 0x00661F20 CThingCreatureBase::HasQueuedActions (file names still carry the old
names: CCreatureActionBase_SetPreceedingPAnimEntry_00669280.cpp, CTCUserActionPointBase_IsActionPointFree_00661f20.cpp; rename at landing if wanted).
land_check pre (no-claim): PASS with `T3PORT=006644f0:nf310` -- T3_PORT_QUEUE line 1014 (nf310, binder 0x008C2810 declares SetCurrentAction(const
CCombatActionBase&)) names 0x006644F0 for a reason this run does not touch (the self is unchanged): set aside for pre / land, restore unchanged (RULINGS_NEEDED).
EXPECTED_MOVES (trksim2, relabel + TABLE_CHANGES applied): 0x00661F20 split_fixable -> agree_pdb; 0x00669280 split_unknown -> agree_pdb; 0x007332A0
split_unknown -> agree_pdb. 0x006644F0 stays split_fixable (binder 0x00858CC0's made-up `...ABVCCombatActionBase@@@Z` line, nf310's subject).
