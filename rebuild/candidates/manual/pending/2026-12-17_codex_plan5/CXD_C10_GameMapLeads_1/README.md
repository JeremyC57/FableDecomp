# CXD_C10_GameMapLeads_1

Base: 50f2b33e8d3595c979d7f0a34c7d8b736617eaa7

Decisions only. These addresses passed the preliminary decision check but stopped during the one permitted proof round. No staged source, fresh tracker moves or landing claims. The producer should check ownership and the complete set of binders again on the landing base.

The spellings and evidence are copied from the Codex MAP_LEADS tables. The PDB tiers P1 through P3 are accepted by PLAN6 section 4, and LIB uses vendor signatures. The tags cf, byt and vt mean donor references, bytes or shape, and a virtual table slot. The ref and ref1 tags use Ego_r reference propagation. The cdx family uses the retail symbol map. Reconcile shared headers and test models before attempting the port.

## Evidence and last proof result

- **00437910**  `?GetPerceivedThings@CPlayerGui@@QAEXAAV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z`  
  symbol map P1: ref. Route A stopped at parameter_count. Check 00437910.

- **004458f0**  `?GetMouseMovement@CGamePlayerInterface@@QBE?AVC2DVector@@ABVCInputEvent@@@Z`  
  symbol map P2: ref,cf,cdxr. Route A stopped at compile (C2146 syntax error : missing ',' before identifier 'GetMouseMovement', C2501 'CInputEvent::C3DVector' : missing storage-class or type specifiers, C2065 'C3D…). Check 004458f0.

- **0044fa6d**  `??1CTattooDef@@UAE@XZ`  
  symbol map P2: byt,ref. Route R stopped at tracker_move_not_predicted. Check 0044fa6d.

- **00578797**  `?OnSerialise@CTCInventoryExperience@@UAEXAAVCPersistContext@@_N@Z`  
  symbol map P2: cf,cdx,refx. Route A stopped at virtual_slot_unproven. Check 00578797.

- **0057de14**  `?ApplyPenaltyForDeath@CTCHeroStats@@QAEXXZ`  
  symbol map P2: byt,ref,cdxr,prop. Route A stopped at compile (C2653 'CTCHeroStats' : is not a class or namespace name, C2228 left of '.PHeroStatsDef' must have class/struct/union type, C2227 left of '->RenownLossOnDeat…). Check 0057de14, 008977f0.

- **005bf03c**  `?GetItemThings@CItem@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z`  
  symbol map P2: byt,ref,cdxr. Route A stopped at no_member_at_offset. Check 005bf03c.

- **005d9380**  `?OnCreate@CTCInventoryItem@@UAEXXZ`  
  symbol map P2: cf,cdx,refx. Route A stopped at compile (C2227 left of '->GetDef' must point to class/struct/union, C2227 left of '->GetSubDef' must point to class/struct/union, C3861 'GetThing': identifier not fo…). Check 005d9380.

- **005ee0e7**  `?SetAllAbilitiesAsAvailable@CTCInventoryAbilities@@QAEX_N@Z`  
  symbol map P2: byt,cf,cdxr. Route A stopped at compile (C3861 'IsAbilityPotentiallyAvailable': identifier not found, even with argument-dependent lookup, C2027 use of undefined type 'CThing', C2227 left of '->Lea…). Check 005ee0e7.

- **005f3eca**  `?ForceAllAbilitiesToLevel@CTCInventoryAbilities@@QAEXJ@Z`  
  symbol map P2: byt,cf,cdxr. Route A stopped at compile (C3861 'IsAbilityPotentiallyAvailable': identifier not found, even with argument-dependent lookup, C3861 'ForceAbilityLevelTo': identifier not found, even wi…). Check 005f3eca.

- **005f3f14**  `?ForceAllAbilitiesToNextLevel@CTCInventoryAbilities@@QAEXXZ`  
  symbol map P2: byt,cf. Route A stopped at compile (C3861 'IsAbilityPotentiallyAvailable': identifier not found, even with argument-dependent lookup, C2039 'Level' : is not a member of 'std::pair<_T1,_T2>', C…). Check 005f3f14.

- **005f4c45**  `?GetAvailableAbilityDefs@CTCInventoryAbilities@@QBEXAAV?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@@Z`  
  symbol map P2: byt,cf,cdxr. Route A stopped at compile (C2440 'initializing' : cannot convert from 'std::vector<_Tp>::const_iterator' to 'SAbilityEntry *', C2446 '!=' : no conversion from 'std::vector<_Tp>::const…). Check 005f4c45.

- **0065bfbc**  `?SetStanceToHero@CTCVillage@@QAEXW4EVillageStanceToHero@@@Z`  
  symbol map P1: ref. Route A stopped at compile (C2440 '=' : cannot convert from 'EVillageStanceToHero' to 'unsigned char [4]', C2039 'SetEnemyToHeroStatus' : is not a member of 'CTCVillage'). Check 0065bfbc.

- **00661ee0**  `?GetDamageEffect@CThingCreatureBase@@QBEKXZ`  
  symbol map P1: ref. Route A stopped at compile (C2027 use of undefined type 'CThingCreatureDef', C2039 'refs' : is not a member of 'CDefPointer<T>'). Check 00661ee0, 008444a0.

- **006622c0**  `?IsInvulnerableDuringGenericResponse@CThingCreatureBase@@QBE_NXZ`  
  symbol map P1: ref,cdxr. Route A stopped at compile (C2027 use of undefined type 'CThingCreatureDef', C2039 'm_field' : is not a member of 'CDefPointer<T>'). Check 006622c0.

- **006637d0**  `?CreateWeaponHitTargetEffect@?A0xeff05290@@YIXPBVCThing@@ABVC3DVector@@1_N22@Z`  
  symbol map P1: cf,cdxr. Route R stopped at token_edit: template_or_unparsed_name. The tracker now classifies the split as fixable. The source name still lacks the anonymous namespace shown in the donor. Check 006637d0.

- **00687d20**  `?GetMouseMovement@CInputProcessGameBase@@QBE?AVC2DVector@@ABVCInputEvent@@@Z`  
  symbol map P2: byt,cf,cdxr. Route A stopped at parameter_count. Check 00687d20, 00687fd0.

- **00711fd0**  `?OnActivate@CActionBase@CTCScriptedControl@@UAEXXZ`  
  symbol map P1: vt,cdxr. Route R stopped at token_edit: not_a_token_respell (prefix, scope depth or signature d. Check 00711fd0.

- **00712bb0**  `?Update@CActionDoCreatureAction@NTCScriptedControl@@UAEXXZ`  
  symbol map P1: vt,cdx,prop. Route A stopped at no_member_at_offset. Check 00712bb0.

- **0071a6d0**  `?IsToBePlacedInMapwho@CTCMapwho@@QBE_NABVC3DVector@@@Z`  
  symbol map P1: cf,ref1. Route A stopped at compile (C2061 syntax error : identifier 'CTCMapwho', C2653 'CTCMapwho' : is not a class or namespace name, C2270 'IsToBePlacedInMapwho' : modifiers not allowed on n…). Check 0071a6d0.

- **0071e130**  `?DoMorphUpdate@CTCHeroMorph@@MAEXXZ`  
  symbol map P1: cf,cdxr,refx. Route A stopped at no_member_at_offset. Check 0071e130.

- **007306c0**  `?OnInitialActivate@CTCDoor@@UAEXXZ`  
  symbol map P2: cf,cdx,prop,refx. Route A stopped at compile (C2227 left of '->GetDefNameString' must point to class/struct/union, C3861 'Parent': identifier not found, even with argument-dependent lookup, C2512 'CChar…). Check 007306c0.

- **007311f0**  `?FrameUpdate@CTCDoor@@UAEXXZ`  
  symbol map P3: byt,cf,cdx,prop,refx. Route A stopped at compile (C3861 'UpdateAnimation': identifier not found, even with argument-dependent lookup, C2440 'reinterpret_cast' : cannot convert from 'CDefPointer<T>' to 'CDoo…). Check 007311f0.

- **0077cde0**  `?HandleMessage@CTCHighlightItem@@UAEXABVCMessageBase@NTCMessages@@@Z`  
  symbol map P1: cf,cdxr,refx. Route A stopped at compile (C2027 use of undefined type 'NTCMessages::CMessageBase', C2227 left of '->GetType' must point to class/struct/union, C2039 'DoHighlightAction' : is not a me…). Check 0077cde0.

- **00787c07**  `?ManualActivate@CTCTrapBase@@QAEXXZ`  
  symbol map P1: ref. Route R stopped at token_edit: no_single_self_spelling_at_head. Check 00787c07, 00895130, 0097b780.

- **007befa0**  `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@NThingShot@@QBE_NXZ`  
  symbol map P1: ref. Route A stopped at compile (C2039 'm_value' : is not a member of 'CThingShotDef'). Check 007befa0.

- **007f5070**  `?FrameUpdate@CTCStockItem@@UAEXXZ`  
  symbol map P2: cf,cdx,refx. Route A stopped at compile (C3861 'GetStockHolder': identifier not found, even with argument-dependent lookup, C2036 'CThing *' : unknown size). Check 007f5070.

- **00810f30**  `?GetBuildupTime@CEventHitBase@NEntityEvents@@QBEMXZ`  
  symbol map P1: ref. Route A stopped at compile (C2039 'm_value' : is not a member of 'CHitParameters'). Check 00810f30.

- **00830100**  `?GetContinueAIWithInformation@CThingAICreature@@QBE_NXZ`  
  symbol map P1: ref. Route A stopped at no_member_at_offset. Check 00830100.

- **00880800**  `?HasCollidedWithThingAt@CTCPhysicsBase@@UBE_NABV1@ABVC3DVector@@AAVCPhysicsCollideResponse@@@Z`  
  symbol map P1: cf,cdxr,refx. Route A stopped at compile (C2440 'reinterpret_cast' : cannot convert from 'const CTCPhysicsBase' to 'CTCPhysicsBaseVirtuals *', C2227 left of '->GetPhysicsMeshInfo' must point to clas…). Check 00880800.

- **008d6a30**  `?OnActivate@CModeDragonHover@NCreatureMode@@UAEXXZ`  
  symbol map P2: byt,vt,cdx. Route A stopped at probe_table_not_constant. Check 008d6a30.

- **0090190f**  `??1CAIStateGroup_Thunder@@UAE@XZ`  
  symbol map P1: ref. Route A stopped at leaf_differs. Check 0090190f.

- **00903265**  `??1CAIStateGroup_JackOfBladesStage1@@UAE@XZ`  
  symbol map P1: ref. Route A stopped at leaf_differs. Check 00903265.

- **0090332e**  `??1CAIStateGroup_Guildmaster@@UAE@XZ`  
  symbol map P1: ref. Route A stopped at leaf_differs. Check 0090332e.

- **00903456**  `??1CAIStateGroup_ScorpionKing@@UAE@XZ`  
  symbol map P1: ref. Route A stopped at leaf_differs. Check 00903456.

- **0094f9e0**  `?ResetTimers@CAIStateGroup_JackDragon@@AAEXXZ`  
  symbol map P2: byt,cf,cdxr. Route A stopped at compile (C3861 'GetWorld': identifier not found, even with argument-dependent lookup). Check 0094f9e0.

- **0098e1b0**  `?ProcessDirtyDiscError@CThreadedFileManager@@SIXXZ`  
  symbol map P1: ref. Route A stopped at leaf_differs. Check 0098e1b0.

- **00e76040**  `?GossipSetup@CV_ExposeMayorScript@NScript@@QAEXXZ`  
  symbol map P1: cdx,fw,prop. Route R stopped at token_edit: not_a_token_respell (prefix, scope depth or signature d. Check 00e75ba0, 00e76040.

The proof exclusions in LEFT.tsv preserve the failed attempts. Their proposed spellings remain in DECISIONS.tsv for producer review. There are no staged changes or verified moves for those addresses.
