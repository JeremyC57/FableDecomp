# runs/uOB (agent BEH36, 2026-12-07): 0x00858CC0 OnBlowBlocked port onto SetCurrentAction(const CCreatureActionBase&) + its ctor callee 0x0087CF90 + the other made-up emitter 0x008C52C0 -- READY PENDING RULING (vtgate2; one unit; stands on HEAD alone)

| address | change | grade (overlay = HEADERS/) |
|---|---|---|
| 0x00858CC0 | full port: the row-local CThingCreatureBase / CCombatActionBase / GeneralInterruptedAttack / CTCCarrying / CCombatTypeDef / IS_THING_ALIVE models replaced by the shared headers (the landed 0x0087E710 Clone preamble: `FABLE_RETAIL_KRAKEN_ROAR` selects CCombatActionBase.h's first, full-PDB branch; CCreatureActionBase.h FULL_MEMBERS; the class `_VIRTUAL_MODEL`; plus ThingAlive.h, CTCCarrying.h, CCombatTypeDef.h retail `RecoilStyle != RECOIL_NONE`). Binds `?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z`, `?OnBlowBlocked@CCreatureActionBase@@UAEX_N@Z` (was made-up CreatureOnBlowBlocked) and the PDB ctor. Self unchanged. | RELOCATION_MATCH PASS strict (new test) |
| 0x0087CF90 | port + respell `??0CCreatureAction_GeneralInterruptedAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@VCCharString@@@Z` (stand-in) -> `...@AAVCThingCreatureBase@@AAVCThing@@VCCharString@@@Z` (Ego_r 0x00840FC0 + FableWin 0x02873EA0) on the shared headers; new add-only opt-in `FABLE_RETAIL_CCREATUREACTION_GENERALINTERRUPTEDATTACK_CTOR` | RELOCATION_MATCH PASS strict (test adapted to references) |
| 0x008C52C0 | port + respell `?FinishAction@CCreatureAction_WaspQueenDeath@@QAEXXZ` (stand-in) -> `...@@UAEXXZ` (Ego_r + FableWin) on the 0x00858CC0 preamble + CTCDParticleEmitter.h FULL; row-declared WaspQueenDie / WaspQueenDeath (no shared header, as landed 0x008C5370), every override its `U..` spelling (Ego_r + FableWin; HasFrameUpdate and the inline WaspQueenDie ctor FableWin only). Calls `?Detach@CTCDParticleEmitter@@QAEXXZ` (0x006E0DE0: Ego_r 0x005354A0 + FableWin 0x01D682A0, right after AttachToCamera = retail 0x006E0DB0 in both; body `jmp ClearAttachments`) through the inline PeekTCDriver, `?FinishAction@CCombatActionBase@@MAEXXZ` (0x00859A20 self). | RELOCATION_MATCH PASS strict (HEAD test, Detach spelling) |

TABLE_CHANGES (witness a run row): delete the made-up `...ABVCCombatActionBase@@@Z` SetCurrentAction line (both landed emitters, 0x00858CC0 and 0x008C52C0, are ported here; 0x008C2810
already binds the PDB form; grep of rebuild/src/compiled finds no other declaration); replace the stand-in ctor line by the PDB spelling (target 0x0087CF90 = its
respelt self); delete `?CreatureOnBlowBlocked@CCombatActionBase@@QAEX_N@Z` (only 0x00858CC0 emitted it); replace `?ClearAttachments_006e0de0@...` by `?Detach@CTCDParticleEmitter@@QAEXXZ`.
HAND_TABLE_CHANGES.tsv (witness outside the run): rewitness `?FinishAction@CCombatActionBase@@QAEXXZ` (0x00859A20) from 0x008C52C0 to 0x008CF610, which still emits it (row-local
public non-virtual FinishAction, like ~10 other CCreatureAction FinishAction rows).
EXPECTED_MOVES (trksim2, TABLE_CHANGES applied; HAND rewitness changes no status): 0x006644F0 split_fixable -> agree_pdb; 0x006927F0 split_fixable -> agree_pdb; 0x0087CF90
agree_unverified -> agree_pdb; 0x008C52C0 rtti_identified -> agree_pdb; 0x006E0DE0 split_unknown -> split_fixable (PDB binder v its `_Forward` self: NAME_FIXES lead).

Checks: pk 0x00858CC0 EQ=5 NEQ=0; 0x0087CF90 EQ=1 NEQ=0; 0x008C52C0 EQ=3 NEQ=0. Relocation symbols (logs/relocs.txt): every `??` is a reloc_bindings line, a landed self, or
bound by this run's TABLE_CHANGES (the ctor and Detach spellings); the two `??_7` lines are the existing vftable data lines.
vtgate2 (logs/vtgate2.txt): 0x00858CC0 GATE2 OK; **0x0087CF90 BAD slot 43, 0x008C52C0 BAD slots 11 / 43 / 81** -- in every BAD slot we emit the PDB spelling and the target's
landed self is a stand-in: slot 43 0x00857D10 `?GetWeaponTrailUsedInStrikeAction@CCombatActionBase@@MBEPAVCTCWeaponTrail@@AAJ@Z` (Ego_r 0x00838280 + FableWin 0x0282BBE0; self
`QAE...PAJ`, a for_each / stand-in-list row); slot 11 0x008C5E90 `?Clone@CCreatureAction_WaspQueenDie@@UBEPAVCCreatureActionBase@@XZ` (both sets; self `QAEPAUCBase_0062f3b0@@`);
slot 81 0x008C5B70 `?HasFrameUpdate@CCreatureAction_WaspQueenDie@@UBE_NXZ` (FableWin, one PDB set; self `@CCreatureAction_WaspQueenDie_HasFrameUpdate@4`). Slot count and every other slot
(incl. the ??_G bytes) agree. HEAD's two rows emitted 1-slot `v00` tables. RULINGS_NEEDED.
grade WARN lines: only RELOC_NAME `?Detach@CTCDParticleEmitter@@QAEXXZ -> 006e0de0 labelled '_global::TailJmp_ClearAttachments_006e0de0'` (the stale catalog label of
0x006E0DE0: NAME_FIXES lead); no RELOC_IDENTITY. Census (every `SetCurrentAction(` declaration in rebuild/src/compiled): only 0x00858CC0 and 0x008C52C0 declare the
CCombatActionBase form; all others take CCreatureActionBase (reference or pointer) or CCountedPointer<CCreatureActionBase>.
land_check pre (no-claim): PASS with `T3PORT="00858cc0:nf324 008c52c0:nf314"` -- T3_PORT_QUEUE nf324 (0x00858CC0 still references CreatureOnBlowBlocked) and nf314 entry 76
(0x008C52C0's emitted WaspQueenDie vtable) are the lines this run ports: close nf324; close nf314 with the vtgate2 ruling (its subject is the WaspQueenDie table vtgate2 flags). nf310 line (0x006644F0, binder 0x008C2810) is stale: RULINGS_NEEDED.
hdrcheck2 (logs/hdrcheck2.txt): CCreatureAction_GeneralInterruptedAttack.h CHANGED, default and every macro `=same`; static assert pinned at line 30 (`FABLE_STATIC_ASSERT_AT`);
includer proof 3 / 3 SAME. The header is in neither lane's set (BRIEF_DEF29 = DEF28's + CCountedPointer.h: CDefClassBase.h, CSubDefClassBase.h, *Def.h, C2DVector.h,
COpinionReactionManager.h, CReactionFrequencyTraitsArray.h, CSmallVector.h, CThingComponentSet.h, CCountedPointer.h); CCombatTypeDef.h (DEF set) is used read-only.
