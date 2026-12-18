# CXD_C10_DefinitionOwners_1

Base: 48e4c0771ecf15f3ddc9fa3602aafd1fa610593f

Sixteen decisions passed against 180 ledger lines. Three unresolved owners are in LEFT.tsv. No edits or tracker moves. Seven P1 symbol map leads were checked independently against the retail type descriptors, the calls from slot zero and the debug destructor symbols. The other four virtual destructors have the same independent evidence. The shared CPatchTesselationEdgeStrip label came from repeated code shapes. Each deleting wrapper identifies a separate concrete class.

| Destructor | Retail table | Slot zero | Retail RTTI class | FableWin destructor |
|---|---|---|---|---|
| 00450bff | 01232c24 | 00450be3 | CGameDefinitionManager | 01913cff |
| 004567db | 01233be4 | 004567bf | CCameraManagerDef | 019398b3 |
| 00457132 | 012340c4 | 00457116 | CSpecialAbilitiesBattleChargeDef | 0194070f |
| 0045720a | 0123412c | 004571ee | CSpecialAbilitiesMultiStrikeDef | 01940bec |
| 004572a7 | 01234194 | 0045728b | CSpecialAbilitiesMultiArrowDef | 01941030 |
| 004576db | 012342cc | 004576bf | CSpecialAbilitiesForcePushDef | 01943600 |
| 004579c2 | 0123446c | 004579a6 | CSpecialAbilitiesHealLifeDef | 0194501b |
| 00457ae4 | 0123453c | 00457ac8 | CSpecialAbilitiesTurncoatSpellDef | 0194558a |
| 00457e03 | 01234674 | 00457de7 | CSpecialAbilitiesSummonSpellDef | 019465cb |
| 00457ed6 | 01234744 | 00457eba | CSpecialAbilitiesElectrocutedEffectDef | 01946b7a |
| 00458476 | 012349b4 | 0045845a | CSoundDef | 01949860 |

## Container identities

The five STLport names follow shared headers and typed owner fields. The weapon container is a set. GameActionValues is a map. The two vector releases use the same protected method for different element types. The opinion mask removes a single iterator from its reaction map. The VC7.1 probes used the shared container declarations.

## Coordination

P1 holds the deleting wrappers and 00453de0. P2 holds 00454467 and P3 holds 0045cc79. Coordinate the declarations, wrappers and behavioral tests with those owners. The separate DefinitionTrees work already covers the associated allocation helpers. No changes to their symbols are proposed here.

## Additional address references

- 00453572  `??0?$set@W4EWeaponClass@@U?$less@W4EWeaponClass@@@std@@V?$allocator@W4EWeaponClass@@@3@@std@@QAE@XZ`  
  std. 00453de0 constructs ValidBlockWeaponTypes at 00453e04. CCombatAbilityBlockingData.h names this set<EWeaponClass>. Its only tree constructor call is 00451add. VC7.1 STLport probe.
- 004543c6  `??1?$map@VCCharString@@W4EGameAction@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@4@@std@@QAE@XZ`  
  std. 00459e46 calls at 00459eba on GameActionValues at +940. CPlayerGuiDef.h identifies map<CCharString,EGameAction>. The destructor clears at 00453630 and frees its sentinel. VC7.1 STLport probe.
- 004545ca  `?_M_clear@?$vector@VCDegradableInfo@@V?$allocator@VCDegradableInfo@@@std@@@std@@IAEXXZ`  
  std. CDegradableDef assignment 00454434 at vtable 01232d1c slot 19 assigns its vector at +30 through 00454467. It calls here at 004544b1 on the old storage of 28-byte CDegradableInfo objects. VC7.1 STLport probe.
- 0045cde2  `?_M_clear@?$vector@UCEntry@CAppearanceModifierGraphics@@V?$allocator@UCEntry@CAppearanceModifierGraphics@@@std@@@std@@IAEXXZ`  
  std. 0045cc04 binds CAppearanceModifierGraphics::operator= at 0045cc79, calling here at 0045ccc3. CAppearanceModifierGraphics.h gives CArray<CEntry> as Graphics. The six words match 24-byte stride. VC7.1 STLport probe.
- 0045deba  `?erase@?$map@W4EOpinionReactionType@@_NU?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@2@@2@@Z`  
  std. COpinionReactionMaskDef::Transfer at 0045de67 calls here at 0045dea8. RTTI 01233d84 slot 18. COpinionReactionMaskDef.h identifies ReactionEnabled at +40 as map<EOpinionReactionType,bool>. VC7.1 STLport probe.
