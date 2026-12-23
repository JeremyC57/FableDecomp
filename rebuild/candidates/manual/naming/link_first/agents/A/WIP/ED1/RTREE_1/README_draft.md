# E1_RTREE_1: the two destructors of 17 STLport trees get their own names

Built at BASE with `respell_batch.py prep / build --headers` (edits: `logs/edits.patch`). No function byte changes, no shared header or compiler flag changes.

**Problem.** Each of these trees has two destructors with the same bytes in retail: the tree's (`~_Rb_tree`) and the one of the map around it. Both rows carried one stand-in name, `~CRetailTree_erase<address>`, so a call by that name could reach either address.

**Names.** The type comes from the landed `_M_erase` that both bodies call. Which address is which follows ruling R-B1-2 (precedents: 0x00B44290 / 0x00B44320, 0x00AD5F00 / 0x00AD6650): the container's destructor stands directly behind the container's constructor, the tree's destructor is the lower address. That was read for all 17 pairs in the landed rows. It is evidence by order, not a direct proof; STLport instances of these types are in no PDB name set, so all 34 names have a line in descriptive_names.tsv.

| _M_erase | tree destructor | container destructor | container |
|---|---|---|---|
| 0x004AD690 | 0x004ADFF0 | 0x004AE200 | `std::map<CCharString, CCountedPointer<C3DSkeletalMorphTarget>>` |
| 0x004C2950 | 0x004C3F10 | 0x004C4310 | `std::map<void*, CRGBColour>` |
| 0x004C4490 | 0x004C53B0 | 0x004C5840 | `std::map<void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry>` |
| 0x005286D0 | 0x00529FB0 | 0x0052AF40 | `std::map<unsigned __int64, std::pair<CCharString, CWideString>>` |
| 0x00553690 | 0x00553C00 | 0x00553F20 | `std::map<NUISystem::ETableSprites, CCountedPointer<NUISystem::CComponent>>` |
| 0x00567980 | 0x005689C0 | 0x00569260 | `std::map<long, CCountedPointer<CTexture>>` |
| 0x0056D440 | 0x0056DD20 | 0x0056DE00 | `std::map<NUISystem::CMenuEntry*, CQuestManager::CBoast>` |
| 0x006196D0 | 0x00619D00 | 0x00619E70 | `std::map<long, CRegion>` |
| 0x00630A10 | 0x00630D00 | 0x00630F90 | `std::map<NUISystem::ETableSprites, long>` |
| 0x00696970 | 0x00696D60 | 0x00696EB0 | `std::map<EActionRegisteredType, CCountedPointer<CCreatureActionBase>>` |
| 0x00755E80 | 0x00756720 | 0x00756AB0 | `std::map<CCharString, std::pair<long, long>>` |
| 0x00792300 | 0x00792880 | 0x00792B70 | `std::map<CThingCreatureBase*, CTCDivineWrath::PerCreatureInfo>` |
| 0x00797840 | 0x00797C20 | 0x00797E70 | `std::map<CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo>` |
| 0x00527950 | 0x00528E90 | 0x00529EE0 | `std::map<unsigned __int64, unsigned __int64>` |
| 0x007E8FE0 | 0x007E99A0 | 0x007E9D00 | `std::map<CThing*, float>` |
| 0x00738EB0 | 0x00739910 | 0x00739AB0 | `std::multimap<ECombatAbilityDataType, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility>>` |
| 0x00869BB0 | 0x00869E70 | 0x00869F00 | `std::multimap<CDefPointer<CArmourDef const>, float>` |

**Where this kit differs from the research patches (RS5).** 0x00739AB0 and 0x00869F00 are `~multimap`, not `~map`: the constructor directly before each is multimap's, and the type of the other landed members agrees. Both use the opt-in FABLE_RETAIL_STLP_MULTIMAP_DTOR_DECL_ONLY and an empty body, as 0x00AD6650.
Pairs whose constructor does not stand directly before the higher body, or whose `_M_erase` still needs a name, are left out (0x004AA650, 0x006F4C20, 0x00824830; 0x0047C6A0, 0x004AE490, 0x00569A80, 0x0056DE50, 0x005E1F30, 0x00782FE0).

**Callers.** Two landed rows call these bodies, both the container's: 0x004AE3B0 (CSkeletalMorphResourceManager, member CachedMorphs; it had a local copy of the STL classes and uses stlport/fable_map.h now) and 0x00756CC0 (CTCHeroRememberCrimes, member RegionNamesToCrimeDurationAndFine). The other bodies have no reference in Fable.exe.

HOMES

**Tests.** The 34 destructor tests are unchanged: they check a copy of the algorithm, not the row's source. 0x004AE3B0's test follows the new class. 0x00756CC0's test only prints PASS, as before.

**Checks.** CHECKS

## Landing
- Queue subject: `land: the destructors of 17 STLport trees get their own names (E1_RTREE_1)`
- Body: `Name-risk work, list RS5. The tree's and the container's destructor shared one stand-in name per tree; each has its own name now, and the two callers call the map destructor. No function byte changes.`
