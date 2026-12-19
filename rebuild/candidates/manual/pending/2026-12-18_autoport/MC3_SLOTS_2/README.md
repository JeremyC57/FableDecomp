# MC3_SLOTS_2

Ten small virtuals that only vtables reference get manifest rows and byte-matching sources. Each name is the class's RTTI vtable slot, checked against the PDB name sets.

| Address | Function | Grade | Name evidence |
|---|---|---|---|
| 0x00548AF0 | NUISystem::CTextSlider::Update | RELOCATION_MATCH | slot 1 of 0x01248A8C; Ego_r + FableWin |
| 0x00B11BD0 | NParticleEngine::CPSCEmitterGeneric::GetUpdateParam | RELOCATION_MATCH | slot 1 of 0x012A002C; Ego_r + FableWin |
| 0x004E0AE1 | CTCGatherPointBase::IsComponentSerialisable | MATCH | slot 23 of 0x012421E4; both PDBs; header slot map |
| 0x004E0AE4 | CTCGatherPointBase::Init | MATCH | slot 29; Ego_r (one PDB); header slot map |
| 0x004E0AE5 | CTCGatherPointBase::OnSerialiseLeaf | MATCH | slot 30; Ego_r (one PDB); header slot map |
| 0x007891F7 | CTCTrapBase::InitTrap | MATCH | slot 28 of 0x0126B7FC (29-31 are _purecall); FableWin (one PDB) |
| 0x004DDAA9 | CTCTargetingAI::HasFrameUpdate | MATCH | slot 8 of 0x012411FC; FableWin slot, both name sets |
| 0x004DDAAC | CTCTargetingBase::GetPTargetedThing | RELOCATION_MATCH (pick-any) | slot 33 of 0x01271E74 / AI / Spirit; both PDBs; inline in retail (in-class body under FABLE_RETAIL_CTCTARGETINGBASE_GETPTARGETEDTHING_INLINE, nf86 / nf88 helper); the landed 0x00802610 emits the identical copy |
| 0x00802640 | CTCTargetingPlayer::GetPBestThingForProjectileTargetingLock | RELOCATION_MATCH | slot 30 of 0x0124280C; both PDBs |
| 0x00691FD0 | CInputProcessDebugControls::ProcessInput | MATCH | slot 4 of 0x01237F9C; both PDBs; header slot map |

Name corrections against the auto candidates: for the packed CTC slots (0x004E0AE1/E4/E5, 0x007891F7) the candidate names were shifted by the longer debug vtables. The names above come from retail's own vtables: CTCBase's 28 slots, then each class's new virtuals.

Headers (guarded, add-only opt-ins; each header's static asserts are `FABLE_STATIC_ASSERT_AT`, so line shifts are harmless):
- `CPSCEmitterGeneric.h`: `FABLE_RETAIL_CPSCEMITTERGENERIC_GETUPDATEPARAM`.
- `CParticleUpdateParameters.h`: `FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_GETUPDATEPARAM_DECL`, an `#elif` of the inline opt-in that declares the out-of-line 0x00AF3080.
- `CTCTargetingPlayer.h`: `FABLE_RETAIL_CTCTARGETINGPLAYER_PROJECTILELOCK`.
- `CTCTargetingBase.h`: `FABLE_RETAIL_CTCTARGETINGBASE_GETPTARGETEDTHING_INLINE`, the in-class body of GetPTargetedThing (retail inlines it into 0x00802610). The first gate run stopped at S2_CST-2 because the row defined it strongly while the landed 0x00802610 emits it pick-any; the row now emits the same pick-any copy (objdump: `add ecx,25h ; jmp ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ` in both objects).

0x00B11BD0 has a function-local static key: `static unsigned long key = CCRC::Calc(0, "System Offset", 13)`, with guard 0x01436DF8 and key 0x01436DF4.

## Landing
Queue subject: land: MC3_SLOTS_2, ten vtable-only virtuals (UI slider update, emitter update param, CTC gather / trap / targeting slots, debug input) get rows (missing code, 10 rows)
Body: Each address is named from its RTTI vtable slot, checked against the Ego_r / FableWin name sets, and compiled to the retail bytes. Four guarded header opt-ins are added (three declaration-only, one in-class inline body).
