# E1_RTREE_1: the two destructors of 17 STLport trees get their own names

Built at 94826ef85b with `respell_batch.py prep / build --headers` (edits: `logs/edits.patch`). No function byte changes, no shared header or compiler flag changes.

**Problem.** Each of these trees has two destructors with the same bytes in retail: the tree's (`~_Rb_tree`) and the one of the map around it. Both rows carried one stand-in name, `~CRetailTree_erase<address>`, so a call by that name could reach either address.

**Names.** The type comes from the landed `_M_erase` that both bodies call. FableWin.pdb lists the destructor of all 17 containers under exactly that type (last column), so these 17 are PDB names (one PDB set). The tree's destructors are in no PDB name set and have a line in descriptive_names.tsv. Which of the two addresses is which follows ruling R-B1-2 (precedents: 0x00B44290 / 0x00B44320, 0x00AD5F00 / 0x00AD6650): the container's destructor stands directly behind the container's constructor, the tree's destructor is the lower address. That was read for all 17 pairs in the landed rows; it is evidence by order. For two trees a caller confirms it: 0x004AE200 and 0x00756AB0 are called by deleting destructors of classes whose member is the map (Ego_r.pdb).

| _M_erase | tree destructor | container destructor | container | FableWin.pdb object of the container's destructor |
|---|---|---|---|---|
| 0x004AD690 | 0x004ADFF0 | 0x004AE200 | `std::map<CCharString, CCountedPointer<C3DSkeletalMorphTarget>>` | world.obj |
| 0x004C2950 | 0x004C3F10 | 0x004C4310 | `std::map<void*, CRGBColour>` | tc_graphic_appearance.obj |
| 0x004C4490 | 0x004C53B0 | 0x004C5840 | `std::map<void*, NGraphicAppearance::CTCGraphicAppearance::CMeshEffectPriorityEntry>` | tc_graphic_appearance.obj |
| 0x005286D0 | 0x00529FB0 | 0x0052AF40 | `std::map<unsigned __int64, std::pair<CCharString, CWideString>>` | thing_manager.obj |
| 0x00553690 | 0x00553C00 | 0x00553F20 | `std::map<NUISystem::ETableSprites, CCountedPointer<NUISystem::CComponent>>` | ui_table.obj |
| 0x00567980 | 0x005689C0 | 0x00569260 | `std::map<long, CCountedPointer<CTexture>>` | tc_hero_online_scoreboard.obj |
| 0x0056D440 | 0x0056DD20 | 0x0056DE00 | `std::map<NUISystem::CMenuEntry*, CQuestManager::CBoast>` | tc_boast_ui.obj |
| 0x006196D0 | 0x00619D00 | 0x00619E70 | `std::map<long, CRegion>` | tc_inventory_map.obj |
| 0x00630A10 | 0x00630D00 | 0x00630F90 | `std::map<NUISystem::ETableSprites, long>` | ui_def1.obj |
| 0x00696970 | 0x00696D60 | 0x00696EB0 | `std::map<EActionRegisteredType, CCountedPointer<CCreatureActionBase>>` | creature_action_base.obj |
| 0x00755E80 | 0x00756720 | 0x00756AB0 | `std::map<CCharString, std::pair<long, long>>` | tc_hero_remember_crimes.obj |
| 0x00792300 | 0x00792880 | 0x00792B70 | `std::map<CThingCreatureBase*, CTCDivineWrath::PerCreatureInfo>` | tc_divine_wrath.obj |
| 0x00797840 | 0x00797C20 | 0x00797E70 | `std::map<CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo>` | tc_unholy_power.obj |
| 0x00527950 | 0x00528E90 | 0x00529EE0 | `std::map<unsigned __int64, unsigned __int64>` | thing_manager.obj |
| 0x007E8FE0 | 0x007E99A0 | 0x007E9D00 | `std::map<CThing*, float>` | tc_avoid_region_exit.obj |
| 0x00738EB0 | 0x00739910 | 0x00739AB0 | `std::multimap<ECombatAbilityDataType, std::pair<CCountedPointer<CCombatAbilityData>, CCombatAbility>>` | tc_combat.obj |
| 0x00869BB0 | 0x00869E70 | 0x00869F00 | `std::multimap<CDefPointer<CArmourDef const>, float>` | hit_parameters.obj |

**Where this kit differs from the research patches (RS5).** 0x00739AB0 and 0x00869F00 are `~multimap`, not `~map`: the constructor directly before each is multimap's, and FableWin.pdb has both ~multimap names (tc_combat.obj, hit_parameters.obj). Both use the opt-in FABLE_RETAIL_STLP_MULTIMAP_DTOR_DECL_ONLY and an empty body, as 0x00AD6650.
Pairs whose constructor does not stand directly before the higher body, or whose `_M_erase` still needs a name, are left out (0x004AA650, 0x006F4C20, 0x00824830; 0x0047C6A0, 0x004AE490, 0x00569A80, 0x0056DE50, 0x005E1F30, 0x00782FE0).

**Callers.** Two landed rows call these bodies, both the container's: 0x004AE3B0 (CSkeletalMorphResourceManager, member CachedMorphs; it had a local copy of the STL classes and uses stlport/fable_map.h now) and 0x00756CC0 (CTCHeroRememberCrimes, member RegionNamesToCrimeDurationAndFine). The other bodies have no reference in Fable.exe.

**~CTCGraphicAppearance 0x004C5DA0.** It destroys two of these maps inline and emitted their destructors under the old names from a local model; the orphan check of a first build found it. It now uses engine/NGraphicAppearance_CTCGraphicAppearance.h with its std::map and std::list members (the `novtable` stands on a forward declaration in the row, the header is unchanged). That also closes the three RS6 entries of group HT for this row: both `_M_erase` calls and `_List_base<CPrimitive>::clear` 0x004C5690.
Its sixth callee, 0x004C3550, had a generated name (RS6 G008). Its caller destroys the member Components with it (Ego_r.pdb: `list<CAGraphicAppearanceComponent*>`), and Fable.exe has `~list` separately at 0x004C3E60, one jump to 0x004C3550. So 0x004C3550 is `~_List_base`. RS6 would have given it the caller's local spelling `??1CComponentListObject@@`. 0x004C3E60 has no row yet.
All other landed sources and cached objects were searched for every name this kit retires: no further row uses one.

Homes: the 34 destructors and 0x004C3550 go from strong to pick-any (home change, rule 3): template instances from stlport headers.

**Tests.** The 34 destructor tests are unchanged: they check a copy of the algorithm, not the row's source. 0x004AE3B0's test follows the new class. 0x00756CC0's and 0x004C3550's tests only print PASS, as before. 0x004C5DA0's test checks its own copy of the old local model.

**Checks.** strict leaf and headers 38 of 38; pre-check passed, 45 naming moves as predicted; kit tests 38 of 38; call targets 84 references, 0 bad; slot names 0; class table of 0x004AE3B0 OK, also against its HEAD verdict; new selves: 80 landed or kit copies read, all identical; 0 strong/pick-any clashes; pk_all 0 differing; orphan check 0; ship dry rc 0. Two undefined names of 0x004AE3B0's object (`??_GCSkeletalMorphResourceManager@@`, `??_E` of its CTBaseSingleton) have no landed home; they were undefined at HEAD too.

## Landing
- Queue subject: `land: the destructors of 17 STLport trees get their own names (E1_RTREE_1)`
- Body: `Name-risk work, list RS5. The tree's and the container's destructor shared one stand-in name per tree; each has its own name now, and the callers follow, ~CTCGraphicAppearance with its real members. No function byte changes.`
