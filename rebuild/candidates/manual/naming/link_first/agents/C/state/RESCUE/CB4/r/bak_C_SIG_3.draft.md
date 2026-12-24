# C_SIG_3: the base constructor of the creature actions and the shot definitions take the PDB signatures, 60 landed rows

Account C kit (builder CB4), built from the edits of the draft kit SIG_3 of account A (agent ED1), cut again on today's text and extended. Built at BASESHA. Gated at GATEDSHA. No shared header changes.

**Problem.** These landed functions had pointers where Ego_r.pdb and FableWin.pdb have references, most of them in the first parameter of a constructor. The shot definitions also missed their namespace `NThingShot`. Correct callers could not find them.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **0x00693B30 is `CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long)`.** Its landed callers change with it. Those that call 0x006924B0 use its landed name `CCreatureActionBase::GetRandomAnimFromName`, protected and static.

2. **The callers' own constructors take the PDB signatures too.** For most of them the landed callers outside the kit had the right name already, so these links close without another edit. 0x00842370 `CCreatureAction_AlertAllNearbyToThing` takes `(CThingAICreature&, long, const CThing&)`; its two members are `Radius` and `Thing`, not a thing number and a radius.

3. **The shot definitions.** Eight constructors and ten factories have the namespace `NThingShot` and take `CThing&`. The factories are in both PDBs; most of the constructors are in FableWin.pdb only (see the table). 0x007BCF67 `CTCShotDefinitionQueenHornetShot` had a base class named `CEnginePrimitiveGroupManager`; it is `CTCShotDefinitionSpreadShotProjectile`. 0x004DB15E and 0x007BCF67 use the shared headers, so their class tables 0x012403F4 and 0x0126DFEC have all 44 slots now; at HEAD they had one stand-in slot. With the shared headers the unit of 0x007BCF67 writes the destructors of `CEnginePrimitiveHandle` and `CTCShotDefinitionProjectile`; the switches are those of the landed home 0x004DC9D2, so the copies equal 0x0041C4A0, 0x0041C500 and 0x004DC9D2. 0x004DB15E sets the optimizer back at its end, so the copies of `CIntelligentPointer<CThing>` equal 0x004A96F0 and 0x004A9710.

4. **0x007EB2D0, 0x00843840 and 0x008438C0 hold a real `CIntelligentPointer`.** Their pointer member had a local class without a destructor and without its type. The class tables that the constructors store say which one it is (RTTI): `CIntelligentPointer<CThingObject>` 0x0125A858 in the first and `CIntelligentPointer<CThingAICreature>` 0x0123E7E0 in the other two. With the class of the shared header the deleting destructors that the constructors write equal their homes 0x007EB360, 0x0084B430 and 0x0084B460.

5. **0x008AB9D0 `CCreatureAction_SitDown`** uses engine/CCountedPointer.h in place of a counted pointer of its own. The object holds unused copies of the copy constructor (25 bytes) and the destructor (53 bytes) of `CCountedPointer<CModeSitBase>`; no landed function has these names.

6. **Every own name that changes**, with its address in both PDBs and every call site of Fable.exe. `none` means that the name stands in the other PDB only. `*` row of this kit, `+` landed row outside that has the new name already, `!` landed row outside with another name, `at .. ?` call site in a function that is not landed.

| Function | Name at HEAD | New name | Ego_r.pdb | FableWin.pdb | Call sites in Fable.exe |
|---|---|---|---|---|---|
| 0x0047CF3F | `?TransferBinaryIn@?$CPersistTraits@VC3DVector@@@@QAEXPAVCMemoryDataInputStream@@PAVC3DVector@@@Z` | `?TransferBinaryIn@?$CPersistTraits@VC3DVector@@@@QAEXAAVCMemoryDataInputStream@@AAVC3DVector@@@Z` | none | 0x019961F9 | 0x004859AD* |
| 0x004D5414 | `?CTCShotDefinitionQueenHornetShot_Alloc@@YIPAUCTCShotDefinitionQueenHornetShot@@PAX@Z` | `?Alloc@CTCShotDefinitionQueenHornetShot@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F2648 | 0x01BB30B8 | data 0x004F39A3 |
| 0x004D545A | `??0CTCShotDefinitionThrow@@QAE@PAVCThing@@@Z` | `??0CTCShotDefinitionThrow@NThingShot@@QAE@AAVCThing@@@Z` | none | 0x01BB3214 | 0x004D54B2*, 0x004D8D9C* |
| 0x004D54B2 | `??0CTCShotDefinitionThrowPredictive@@QAE@PAX@Z` | `??0CTCShotDefinitionThrowPredictive@NThingShot@@QAE@AAVCThing@@@Z` | none | 0x01BB3369 | 0x004D8DD8* |
| 0x004D5500 | `??0CTCShotDefinitionTearInGround@@QAE@PAVCThing@@@Z` | `??0CTCShotDefinitionTearInGround@NThingShot@@QAE@AAVCThing@@@Z` | none | 0x01BB35FD | 0x004D8E14* |
| 0x004D5575 | `??0CTCShotDefinitionDragonFireball@@QAE@PAVCThing@@@Z` | `??0CTCShotDefinitionDragonFireball@NThingShot@@QAE@AAVCThing@@@Z` | none | 0x01BB3BA1 | 0x004D8E50* |
| 0x004D8D9C | `?CTCShotDefinitionThrow_Alloc@@YIPAUCTCShotDefinitionThrow@@PAX@Z` | `?Alloc@CTCShotDefinitionThrow@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F3E5A | 0x01BB3166 | data 0x004F3AE4 |
| 0x004D8DD8 | `?CTCShotDefinitionThrowPredictive_Alloc@@YIPAUCTCShotDefinitionThrowPredictive@@PAX@Z` | `?Alloc@CTCShotDefinitionThrowPredictive@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F3E86 | 0x01BB32BB | data 0x004F3B4F |
| 0x004D8E14 | `?CTCShotDefinitionTearInGround_Alloc@@YIPAUCTCShotDefinitionTearInGround@@PAX@Z` | `?Alloc@CTCShotDefinitionTearInGround@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F3EB2 | 0x01BB354F | data 0x004F3C25 |
| 0x004D8E50 | `?CTCShotDefinitionDragonFireball_Alloc@@YIPAUCTCShotDefinitionDragonFireball@@PAX@Z` | `?Alloc@CTCShotDefinitionDragonFireball@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F3EDE | 0x01BB3AF3 | data 0x004F3CFB |
| 0x004DC991 | `??0CTCShotDefinitionProjectile@NThingShot@@QAE@PAVCThing@@@Z` | `??0CTCShotDefinitionProjectile@NThingShot@@QAE@AAVCThing@@@Z` | 0x004F6BE2 | 0x01BB2BE3 | 0x004DCA3A*, 0x004DCA91*, 0x004DCAB9*, 0x004DCAE9*, 0x004DEA57*, at 0x004DCA69? |
| 0x004DCA3A | `??0CTCShotDefinitionSpreadShotProjectile@@QAE@PAVCThing@@@Z` | `??0CTCShotDefinitionSpreadShotProjectile@NThingShot@@QAE@AAVCThing@@@Z` | none | 0x01BB2EC5 | 0x004DEA93*, 0x007BCF67* |
| 0x004DCA91 | `??0CTCShotDefinitionProjectilePredictive@@QAE@PAVCThing@@@Z` | `??0CTCShotDefinitionProjectilePredictive@NThingShot@@QAE@AAVCThing@@@Z` | none | 0x01BB34B3 | 0x004DEB0B* |
| 0x004DCAE9 | `??0CTCShotDefinitionFireballSpell@@QAE@PAVCThing@@@Z` | `??0CTCShotDefinitionFireballSpell@NThingShot@@QAE@AAVCThing@@@Z` | none | 0x01BB389F | 0x004DEB83* |
| 0x004DEA57 | `?CTCShotDefinitionProjectile_Alloc@@YIPAUCTCShotDefinitionProjectile@@PAVCThing@@@Z` | `?Alloc@CTCShotDefinitionProjectile@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F921A | 0x01BB2B35 | data 0x004F3A79 |
| 0x004DEA93 | `?CTCShotDefinitionSpreadShotProjectile_Alloc@@YIPAUCTCShotDefinitionSpreadShotProjectile@@PAX@Z` | `?Alloc@CTCShotDefinitionSpreadShotProjectile@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F923A | 0x01BB2E17 | data 0x004F3A0E |
| 0x004DEACF | `?CTCShotDefinitionNymphFun_Alloc@@YIPAUCTCShotDefinitionNymphFun@@PAVCThing@@@Z` | `?Alloc@CTCShotDefinitionNymphFun@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F9266 | 0x01BB2F61 | data 0x004F3938 |
| 0x004DEB0B | `?CTCShotDefinitionProjectilePredictive_Alloc@@YIPAUCTCShotDefinitionProjectilePredictive@@PAX@Z` | `?Alloc@CTCShotDefinitionProjectilePredictive@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F9286 | 0x01BB3405 | data 0x004F3BBA |
| 0x004DEB83 | `?CTCShotDefinitionFireballSpell_Alloc@@YIPAUCTCShotDefinitionFireballSpell@@PAX@Z` | `?Alloc@CTCShotDefinitionFireballSpell@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z` | 0x004F92EE | 0x01BB37F1 | data 0x004F3E87 |
| 0x00693B30 | `??0CCreatureActionBase@@QAE@PAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z` | `??0CCreatureActionBase@@` | none | none | 0x007EB2D0*, 0x007EE7E0*, 0x00842370*, 0x008424F0*, 0x00842570*, 0x00842740*, 0x00842960*, 0x008430B0*, 0x00843510*, 0x00843790*, 0x00843840*, 0x008438C0*, 0x008440C0*, 0x00860060*, 0x00865940*, 0x0087E7A0*, 0x008AB9D0*, 0x008C7FD0*, 0x008D5200*, 0x008D5280*, 0x008ED650*, 0x00916590*, 0x00945410*, at 0x0062D787?, at 0x0062D837?, at 0x0062D8D5?, at 0x0062DA25?, at 0x0062DB1A?, at 0x0062DC0A?, at 0x0062DCEA?, at 0x0062DDCA?, at 0x0062DEAA?, at 0x0062DF8A?, at 0x0062E06A?, at 0x0069EFC9?, at 0x0069F13C?, at 0x006A0023?, at 0x006A01A6?, at 0x006DF76B?, at 0x0071869A?, at 0x0071875A?, at 0x0078AE7D?, at 0x007E8017?, at 0x007EB075?, at 0x007EB4DA?, at 0x007EBA65?, at 0x007ED017?, at 0x007ED495?, at 0x007ED7C5?, at 0x007EE055?, at 0x00842195?, at 0x0084222A?, at 0x008422BA?, at 0x0084234A?, at 0x00842608?, at 0x00842690?, at 0x00842A55?, at 0x00842ACA?, at 0x00842B3A?, at 0x00842CB5?, at 0x00842F1D?, at 0x008434B2?, at 0x00865A4A?, at 0x008C7FA5?, at 0x008D5070?, at 0x008D5152?, at 0x0091113A?, at 0x009111C5?, at 0x0091584A?, at 0x0092E32C?, at 0x00933D05?, at 0x00933F55?, at 0x00940635?, at 0x00941B6A?, at 0x00982195?, at 0x0098225A? |
| 0x007BCF67 | `??0CTCShotDefinitionQueenHornetShot@@QAE@PAX@Z` | `??0CTCShotDefinitionQueenHornetShot@NThingShot@@QAE@AAVCThing@@@Z` | 0x007BBFDE | 0x027089A0 | 0x004D5414* |
| 0x007BF460 | `??0CTCShotDefinitionBase@NThingShot@@QAE@PAVCThing@@@Z` | `??0CTCShotDefinitionBase@NThingShot@@QAE@AAVCThing@@@Z` | 0x007BEAF0 | 0x026FBDA0 | 0x004D545A*, 0x004D5500*, 0x004D5575*, 0x004DB15E*, 0x004DC991*, 0x007BBC65* |
| 0x007EB2D0 | `??0CCreatureAction_AddRealObjectToInventory@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_AddRealObjectToInventory@@QAE@AAVCThingCreatureBase@@AAVCThingObject@@@Z` | 0x007E5190 | 0x02542080 | 0x007EB390* |
| 0x00842370 | `??0CCreatureAction_AlertAllNearbyToThing@@QAE@PAVCThingCreatureBase@@JJ@Z` | `??0CCreatureAction_AlertAllNearbyToThing@@QAE@AAVCThingAICreature@@JABVCThing@@@Z` | 0x0051C880 | 0x01DDBC50 | none |
| 0x00842570 | `??0CCreatureAction_PlayAnimation@@QAE@PAVCThingCreatureBase@@PAVCAnimationEntry@@ABVCSoundPair@@_N33JJ@Z` | `??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@ABVCSoundPair@@_N33JJ@Z` | 0x0051CA80 | 0x01DDF0C0 | 0x0091B570+, 0x0093B9F0+, 0x0093C6D0+, 0x00981410+, at 0x00842E6A?, at 0x00914F4A?, at 0x00915051?, at 0x0091B534?, at 0x0097FBA3? |
| 0x00842740 | `??0CCreatureAction_PlayIntoLoopOutOfAnimation@@QAE@PAVCThingCreatureBase@@ABVCCharString@@11J_NJJ@Z` | `??0CCreatureAction_PlayIntoLoopOutOfAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@11J_NJJ@Z` | 0x0051CC50 | 0x01DDF830 | none |
| 0x00842960 | `??0CCreatureAction_PlayIntoLoopOutOfAnimation@@QAE@PAVCThingCreatureBase@@ABVCCharString@@_NJJ@Z` | `??0CCreatureAction_PlayIntoLoopOutOfAnimation@@AAE@AAVCThingCreatureBase@@ABVCCharString@@_NJJ@Z` | 0x0051CE90 | 0x01DDFE90 | 0x008438C0* |
| 0x00843790 | `??0CCreatureAction_DowseFire@@QAE@PAVCThingAICreature@@PAVCThingBuilding@@K@Z` | `??0CCreatureAction_DowseFire@@QAE@AAVCThingAICreature@@AAVCThingBuilding@@K@Z` | 0x0051DEA0 | 0x01DDACC0 | none |
| 0x00843840 | `??0CCreatureAction_FillBucket@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_FillBucket@@QAE@AAVCThingAICreature@@@Z` | 0x0051DF60 | 0x01DDB110 | 0x00935C40+ |
| 0x008438C0 | `??0CCreatureAction_ShowLove@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_ShowLove@@QAE@AAVCThingAICreature@@@Z` | 0x0051DFF0 | 0x01DDB5C0 | none |
| 0x008440C0 | `??0CCreatureAction_PickUpThingAtTable@@QAE@PAVCThingCreatureBase@@PAVCThing@@JJ@Z` | `??0CCreatureAction_PickUpThingAtTable@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@W4EMode@NCreatureMode@@@Z` | 0x0051E850 | 0x01DE1940 | 0x00922EE0*, 0x00947B70*, 0x0096C9A0*, at 0x00966867?, at 0x009679A0?, at 0x0096C7D7? |
| 0x008AB9D0 | `??0CCreatureAction_SitDown@@QAE@PAVCThingCreatureBase@@PAVCAnimationEntry@@UCCountedPointer_CModeSitBase@@@Z` | `??0CCreatureAction_SitDown@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@V?$CCountedPointer@VCModeSitBase@NCreatureMode@@@@@Z` | 0x008E99A0 | 0x02A93A90 | at 0x008A8DAA?, at 0x0090F94E?, at 0x009384D1?, at 0x009394FE?, at 0x0093B581?, at 0x00949828?, at 0x0096CF42? |
| 0x008D5200 | `??0CCreatureAction_FireMissileTest@@QAE@PAVCThingCreatureBase@@PBVCThing@@JPAVCAnimationEntry@@MJJ@Z` | `??0CCreatureAction_FireMissileTest@@QAE@AAVCThingCreatureBase@@ABVCThing@@JABVCAnimationEntry@@MJJ@Z` | 0x0090BF10 | 0x02ADC140 | none |
| 0x008D5280 | `??0CCreatureAction_FireMissileTest@@QAE@PAVCThingCreatureBase@@JPAVCAnimationEntry@@MJJ@Z` | `??0CCreatureAction_FireMissileTest@@QAE@AAVCThingCreatureBase@@JABVCAnimationEntry@@MJJ@Z` | 0x0090BFA0 | 0x02ADC3E0 | none |
| 0x00916590 | `??0CCreatureAction_PickUpGoods@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z` | `??0CCreatureAction_PickUpGoods@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z` | 0x0093A290 | 0x02BA5340 | 0x00915890! |
| 0x00922EE0 | `??0CCreatureAction_RemoveFoodFromTable@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` | `??0CCreatureAction_RemoveFoodFromTable@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z` | 0x00945F80 | 0x02C571D0 | 0x009236C0* |
| 0x00AED2F0 | `?IsVisible@CParticleEmitter@NParticleEngine@@QAE_NMPBVCEnginePrimitivePrepareInfo@@@Z` | `?IsVisible@CParticleEmitter@NParticleEngine@@QAE_NMABVCEnginePrimitivePrepareInfo@@@Z` | 0x00AB28C0 | 0x02F09970 | 0x00AEB2D0*, at 0x00AEABB3? |

7. **The base constructor 0x00693B30 and 0x008C7FD0 use the shared `CIntelligentPointer<T>`** in place of two local classes. The tables of the pointer classes, 0x01238C6C and 0x0123E7D8, take their right names, and the deleting destructor of `CIntelligentPointer<CThingCreatureBase>` has the 28 bytes of its home 0x004D6915 in both rows; at HEAD the copy in 0x00693B30 had 30 bytes. For that the inline constructor of the pointer is instantiated for size, as in the landed 0x0074C130.

8. **Class tables.** This kit corrects names of constructors and does not complete class tables. Every table that its rows write was compared with Fable.exe in slots and length:

SHORTTABLES

9. **19 rows use more shared headers**, with switches that exist already, in place of declarations of their own:

| Headers | Rows |
|---|---|
| engine/NCreatureMode.h | 5: 0x008440C0 0x00922EE0 0x00947B70 0x00967930 0x0096C9A0 |
| engine/CBaseObject.h | 3: 0x00842740 0x00843790 0x00916590 |
| engine/CTCBase.h | 2: 0x004DC991 0x007BF460 |
| engine/CBaseObject.h, engine/CIntelligentPointer.h, engine/CThingAICreature.h, fable_string.h | 2: 0x00843840 0x008438C0 |
| engine/CThing.h, engine/NThingShot_CTCShotDefinitionDrainLife.h, fable_string.h | 1: 0x004DB15E |
| engine/CThingCreatureBase.h | 1: 0x00693B30 |
| engine/CEnginePersistentPrimitiveBase.h, engine/CThing.h, engine/NThingShot_CTCShotDefinitionSpreadShotProjectile.h, fable_string.h | 1: 0x007BCF67 |
| engine/CBaseObject.h, engine/CIntelligentPointer.h, engine/CThingObject.h, fable_string.h | 1: 0x007EB2D0 |
| engine/CCountedPointer.h | 1: 0x008AB9D0 |
| engine/CBaseObject.h, engine/CThingCreatureBase.h, fable_string.h | 1: 0x008C7FD0 |
| engine/CThingAICreature.h | 1: 0x0097FA00 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB where the new one is not.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. 0x00AEB2D0 keeps its landed spelling: it has a list class of its own. Callee names that keep a landed spelling different from the PDBs, as at HEAD: 0x00922F50, 0x00923510 and 0x00922FC0 in 0x009236C0.

**Rows (60)**


**Own functions.** All 60 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** 0x0090F830 calls 0x008AB9D0 with a mode class of its own. 0x00915890 `FetchGoods` calls 0x00916590 `CCreatureAction_PickUpGoods` under the stand-in name `CCreatureAction_FetchGoods`, as at HEAD; the right name needs a constructor in engine/CCreatureAction_PickUpGoods.h. 0x00A2E5B0 `C3DGeneratorObject::LoadBinary` and its caller 0x00A2F2D0 are left for later, because another open kit edits the caller. 0x00AEB990 has the PDB name for its call of 0x00AEB2D0.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: creature action and shot constructors take the PDB signatures, 60 rows (C_SIG_3)`
- Body: `The base constructor of the creature actions and the constructors that call it take the references of Ego_r.pdb and FableWin.pdb. The constructors and factories of the shot definitions get their namespace NThingShot, as the landed registry already calls them.`
