# LF5_HITEV_1: NEntityEvents hit-event filters and flags (CIsHitEventHitByExplosion / ByShot::operator(), CEventHitBase::IsKnockDown / IsDecapitate) define their PDB names

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_HITEV_1.tsv`, `logs/edits.patch`). Built at 50b8726183. Gated at 50b8726183: `KIT_LF5_HITEV_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00810F60 `??RCIsHitEventHitByExplosion@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z` (was `?Cons_val@@YIXPAUAlloc@@PAUPair@@PAD@Z`), 0x00810F70 `??RCIsHitEventHitByShot@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z` (was `?cons_helper_008688c0@@YIXPAX@Z`), 0x00810F00 `?IsKnockDown@CEventHitBase@NEntityEvents@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@UAEEXZ`), 0x00810F10 `?IsDecapitate@CEventHitBase@NEntityEvents@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@@YI_NPAUCTCShotDefinitionBase@@@Z`).

**Headers.** engine/NEntityEvents_EventFilters.h: guarded opt-in FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITBYEXPLOSION (the class declaration, as CIsHitEventHitByShot above it). engine/NEntityEvents_CEventHitBase.h: guarded opt-in FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_HITFLAGS (two declarations). No layout change.

**Rows.** 0x00810F60 / 0x00810F70: `pevent->PHitParams->IsExplosionStrike()` / `IsShotStrike()` (CHitParameters 0x008688F0 / 0x008688C0), RELOCATION_MATCH; both were the propagated STL label `Cons_val`, a strong duplicate of each other, and 0x00810F70 called the undefined `cons_helper_008688c0`. 0x00810F00 / 0x00810F10: `PHitParams->IsKnockDown()` / `IsDecapitate()` (inline CHitParameters accessors, +0x1A / +0x1B), MATCH; both were made-up `CanBeHitByMeleeStrike` views. Ego_r places the four in this order, 0x10 apart, as retail.
**Folded binder.** 0x0094E530 CTCEntityEvents::GetEvent<CEventHitBy, CFilter_Bind2<CIsEventCreatedAfter, CIsHitEventHitByExplosion> >: its local filters take the event by pointer (as the shared header declares them) and its local CEventHitBy derives from CEventHitBase, so the call binds the PDB spelling at 0x00810F60 instead of the reference spelling `??RCIsHitEventHitByExplosion@NEntityEvents@@QBE_NABUCEventBase@@@Z` that no row defines (RELOCATION_MATCH; HAND.tsv line).
**Tests.** 0x00810F60 / 0x00810F70 tests rewritten as portable *Model tests of the new bodies.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue; LF1 planned item k49).

**Oracle names (3).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00810F60 (`std::_Cons_val<std::allocator<std::pair<EHeroMorphType,CParticleMorphs::CEntry>_>,std::pair<EHeroMorphType,CParticleMorphs::CEntry>,std::pair<enum_EHeroMorphType,class_CParticleMorphs::CEntry>_const&>` -> `NEntityEvents::CIsHitEventHitByExplosion::operator`), 0x00810F70 (`std::_Cons_val<std::allocator<std::pair<EHeroMorphType,CParticleMorphs::CEntry>_>,std::pair<EHeroMorphType,CParticleMorphs::CEntry>,std::pair<enum_EHeroMorphType,class_CParticleMorphs::CEntry>_const&>` -> `NEntityEvents::CIsHitEventHitByShot::operator`), 0x00810F00 (`CTCShotDefinitionBase::CanBeHitByMeleeStrike` -> `NEntityEvents::CEventHitBase::IsKnockDown`).

**Link items cleared (4).** group 1: 0x00810F60 and 0x00810F70 stop both defining `?Cons_val@@YIXPAUAlloc@@PAUPair@@PAD@Z` (a strong duplicate); 0x00810F00 / 0x00810F10 stop defining made-up `CanBeHitByMeleeStrike` spellings. Unresolved callers fixed: 0x007DE2E0 / 0x0096BAC0 (ByShot), 0x0094E480 / 0x00970190 (IsKnockDown), 0x0094E530 (ByExplosion, respelt), and 0x00810F70's own `cons_helper_008688c0` reference.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (5).** 00810f00 split_fixable -> agree_pdb; 00810f10 split_fixable -> agree_pdb; 00810f60 split_unknown -> agree_pdb; 00810f70 split_fixable -> agree_pdb; 008688c0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NEntityEvents hit-event filters and flags (CIsHitEventHitByExplosion / ByShot::operator(), CEventHitBase::IsKnockDown / IsDecapitate) define their PDB names, 4 rows, 5 tracker moves (LF1 kit LF5_HITEV_1)`
- Body: `The four NEntityEvents hit-event rows 0x00810F00 / 0x00810F10 / 0x00810F60 / 0x00810F70 take their PDB names (two were a Cons_val strong duplicate) and GetEvent 0x0094E530 binds the explosion filter by its PDB spelling. Built at 50b8726183: 5 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
