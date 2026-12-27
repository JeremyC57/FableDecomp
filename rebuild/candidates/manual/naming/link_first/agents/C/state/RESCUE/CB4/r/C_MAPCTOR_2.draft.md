# C_MAPCTOR_2: the constructors of 20 maps get their names, with their callers (77 rows)

NOTE 27 Dec: 00450ebb 00450f08 00451739 0045177a 0045324f 0045326d 0045368c 00453698 left this kit for C_HEROCOMBAT_1 (CB1); the other maps go with their families.

Account C kit (builder CB4), built from the edits of the lists of readers R2 and R3; the map types were read for this kit. Built at BASESHA. Gated at GATEDSHA. No shared header changes.

**Problem.** The constructors of `std::map` objects and of their trees had made-up names. All of them have nearly the same bytes, so a name was copied from one to the other. Callers used other names again, and a link left the references open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **20 chains of three functions.** Each default constructor of a `std::map` or `std::set` calls the constructor of its tree, and that calls the constructor of the tree base, which allocates the header node. At HEAD the first had a made-up class (`map_T_...`, or the name of a function of `CDisplayManager`), and the other two were free functions such as `ListNode_AllocateNode_Variant_C`, one name for several addresses. The type comes from the member that the caller constructs: the offset in Fable.exe was compared with the member list of Ego_r.pdb (there a map has 16 bytes, in Fable.exe 12). The node size is what the base passes to `malloc`: 0x10 bytes and the value.

| Constructor | Tree constructor | Tree base constructor | Type | Node | What proves the type (class, member and its offset in Fable.exe, caller) |
|---|---|---|---|---|---|
| 0x0045324F | 0x00451739 | 0x00450EBB | `map<EHeroTrainableStatType, long>` | 0x18 | Member: CHeroAbilityStatPackage::StatThresholds; callers CHeroCombatDef 0x00458AA7 (HeavyWeapons +0x13C) and CMeleeCombatAbilityDef 0x00458C19 (StatsNeeded +0x68) |
| 0x0045326D | 0x0045177A | 0x00450F08 | `map<EHeroTrainableStatType, float>` | 0x18 | Member: CHeroAbilityStatWeight::StatWeights; caller CHeroCombatDef 0x00458AA7, seven weightings from +0x54 to +0xF8 |
| 0x00486055 | 0x00485AC5 | 0x004857BC | `map<CWideString, bool>` | 0x18 | Members: CTCInGameMenu::Signatures +0xE0 and NUISystem::CFrontEndManager::Signatures +0xC4; callers 0x0047DF8A and 0x005953E2 |
| 0x004DF7D3 | 0x004DD0EE | 0x004DB771 | `map<EQuestCardPrerequisite, long>` | 0x18 | Member: CQuestCardDef::Prerequisites +0x5C; caller 0x004E00BC |
| 0x004DF7FF | 0x004DD12F | 0x004DB7BE | `map<EClothingSuitPart, long>` | 0x18 | Members: CHeroSuitDef::SuitParts +0x28 and CTCInventoryClothing::CurrentClothingSelected +0x140; callers 0x004E0900 and 0x004E7CC3 |
| 0x004DF8AD | 0x004DD301 | 0x004DB9C8 | `map<EObjectAugmentationType, CDefString>` | 0x18 | Members: CObjectAugmentationsDef::InitSounds +0x58 and LoopingSounds +0x64; caller 0x004EBBA3 |
| 0x004DF92A | 0x004DD3C4 | 0x004DBAAF | `map<EOpinionAttitudeType, float>` | 0x18 | Members: CShopDef::AttitudeBuyPriceMultiplier +0x64 and AttitudeSellPriceMultiplier +0x74; caller 0x004E06C3 |
| 0x004DF9A0 | 0x004DD4B1 | 0x004DBBBA | `map<void*, float>` | 0x18 | Member: CTCHaste::Multipliers +0x18; caller 0x004E0C61 |
| 0x004DFAC5 | 0x004DD583 | 0x004DBCB0 | `map<EQuakeStrength, float>` | 0x18 | Member: CRumbleDef::QuakeIntensities +0x28; caller 0x004E1722 |
| 0x004DFAE3 | 0x004DD5C4 | 0x004DBCFD | `map<EQuakeLength, float>` | 0x18 | Member: CRumbleDef::QuakeDurations +0x34; caller 0x004E1722 |
| 0x004EB953 | 0x004DD233 | 0x004DB8D7 | `map<long, CComboMultiplierData>` | 0x28 | Member: CHeroExperienceDef::ComboMultiplierMap +0x58; caller 0x004EB9E8 |
| 0x004EB971 | 0x004DD25D | 0x004DB8FB | `map<EDamageAttribute, CHeroStatIncreaseData>` | 0x20 | Member: CHeroExperienceDef::StatIncreasePerHitType +0x9C; caller 0x004EB9E8 |
| 0x004EBAB0 | 0x004DD2D7 | 0x004DB97B | `map<EObjectAugmentationType, CObjectAugmentationParticleSet>` | 0x40 | Member: CObjectAugmentationsDef::AugmentationParticles +0x30; caller 0x004EBBA3 |
| 0x0059B32A | 0x0059B06E | 0x0059AF5F | `map<FRONTEND_SCREEN, CComponent*>` | 0x18 | Member: NUISystem::CFrontEndManager::m_mapScreens +0x54; caller 0x005953E2 |
| 0x005B2706 | 0x005B20F5 | 0x005B1C79 | `map<CComponent*, pair<long, long>>` | 0x1c | Members: CTCInventoryTrade::ItemsToBuy +0x144 and ItemsToSell +0x150; caller 0x0059EB0C |
| 0x005B2724 | 0x005B2136 | 0x005B1C9D | `map<CComponent*, CList*>` | 0x18 | Members: CTCInventoryTrade::SellListsByCategory +0x180, BuyListsByCategory +0x18C and WantedListsByCategory +0x198; caller 0x0059EB0C |
| 0x005B2747 | 0x005B21CA | 0x005B1CE5 | `map<CComponent*, CComponent*>` | 0x18 | Members: CTCInventoryTrade::ItemBuyLists +0x200 and ItemSellLists +0x20C; caller 0x0059EB0C |
| 0x005B2E6C | 0x005B2177 | 0x005B1CC1 | `map<CComponent*, pair<CWideString, long>>` | 0x1c | Members: CTCInventoryTrade::NumBuyableThings +0x1B0, NumSellableThings +0x1BC and NumWantedThings +0x1C8; caller 0x0059EB0C |
| 0x00CD3640 | 0x00CD2D37 | 0x00CD283C | `map<CCharString, EScriptActiveStatus>` | 0x18 | Object: the global ScriptActiveStatuses; its initialiser 0x01224C6D calls this |
| 0x00CD365E | 0x00CD2D61 | 0x00CD2860 | `map<int, CCharString>` | 0x18 | Caller: RunCutsceneMacro 0x00CBFB7D, a local map |

2. **Names.** FableWin.pdb has the name of every one of these 20 constructors. The PDB builds use another STL, whose tree classes have other parameters, so no PDB can list the two inner functions; they are spelled as STLport 4.6 declares them (`_tree.h`), and each has a line in `DESCRIPTIVE.tsv`.

3. **Bodies.** All of them use stlport/fable_map.h with switches that exist already, as the landed chain 0x00453554, 0x00451A9C, 0x004512B6 does; each row instantiates its one member. The hand-written bodies go.

4. **0x0045368C is `CHeroAbilityStatWeight::CHeroAbilityStatWeight()`, 0x00453698 is `CHeroAbilityStatPackage::CHeroAbilityStatPackage()`.** At HEAD they were `CStringOwner_...`, owner not known. Each constructs one map at +0x0, and Ego_r.pdb gives each class that one member (`StatWeights`, `StatThresholds`). FableWin.pdb has the two names one after the other (0x0191ADE2, 0x0191ADFB), in the order of Fable.exe. The callers 0x00458AA7 and 0x00458C19 had these two names on the map constructors 0x0045326D and 0x0045324F; that was wrong by one function.

5. **These two homes change from a strong to a pick-any function** (`HOME_CHANGE.tsv`). Both are the compiler's own: the class records of Ego_r.pdb and FableWin.pdb mark them as compiler-generated. Nothing calls, jumps to or points at either in Fable.exe; `CHeroCombatDef` 0x00458AA7 (eight members) and `CMeleeCombatAbilityDef` 0x00458C19 (one) have them expanded and call the map constructors. For 0x00453698 inline_places.py says MISSING, because it reads past the 12 bytes into the jump at 0x004536A4; the calls themselves are there. The rows are thin rows of 0x00458AA7, whose unit takes both classes from their shared headers and emits both functions with the bytes of Fable.exe.

6. **0x00458C19 `CMeleeCombatAbilityDef`**: the package has 12 bytes, not 16, so the two combo bounds stand at +0x74 and +0x78. `GetSizeofClass` 0x00458C46 returns 0x7C. The constructor does not touch them. The class now declares its virtual destructor, as both PDBs have it (Ego_r.pdb 0x00468542, FableWin.pdb 0x0191B372, here 0x00458C66), so that the deleting destructor which the constructor emits stays equal to its home 0x00458C4A. Both PDBs call it compiler-generated; the line is there because Fable.exe calls it out of line (0x00458C4D calls 0x00458C66). The body of the destructor belongs to another kit.

7. **0x00458B9D `CHeroCombatDef::~CHeroCombatDef`** called the two tree destructors 0x004517A4 and 0x00451763 as `~CHeroAbilityStatWeight` and `~CHeroAbilityStatPackage`, and no other landed row did. With the classes of the shared headers it calls them by their landed names. The implicit destructors of the two classes are jumps of 5 bytes: 0x004536A4 (to 0x00451763) stands directly behind the constructor of the package, 0x00453687 (to 0x004517A4) directly before that of the weight. 0x00453286 is the same jump. It belongs to the map: FableWin.pdb has the constructor of the `long` map, its tree destructor, the constructor of the `float` map and its tree destructor in this order (0x019515D6, 0x0195161F, 0x0195166F, 0x019516B8), and Fable.exe has the constructors 0x0045324F and 0x0045326D with the jumps 0x00453268 and 0x00453286 behind them in the same order. So 0x00453687 is left for the class. Neither of the two is a landed row; `NOHOME_BOOK.tsv` books them for the unused copies that 0x00458AA7, 0x00458B9D and 0x00458C19 now write.

8. **Two constructors take a reference.** 0x0047DF8A is `??0CTCInGameMenu@@QAE@AAVCThing@@@Z`, 0x0059EB0C is `??0CTCInventoryTrade@@QAE@AAVCThing@@@Z` in Ego_r.pdb and FableWin.pdb; both had a pointer. The own names of all rows of this kit, kept ones too, were compared with the PDB name sets; these two were the only ones that differed.

9. **0x004D559D is the static member `CTCInGameMenu::Alloc`**, `?Alloc@CTCInGameMenu@@SIPAVCTCBase@@AAVCThing@@@Z` in both PDBs; `CTCBase::RegisterTCs` 0x004EE23F has that name already. It was a free function `CTCInGameMenu_Alloc`, and it called the constructor as a function `Ctor`. **0x004D3075 is `CTCInventoryTrade::Alloc`** in the same way (Ego_r.pdb 0x004F1403, FableWin.pdb 0x01B9C444); it was `CTCInventoryTrade_Alloc` and is the only landed caller of 0x0059EB0C.

10. **0x004EB9E8 `CHeroExperienceDef`** also names the constructor 0x004DF84E of its four `map<long, CDefString>` members as its landed home does.

11. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x0045368C | 0x00458AA7 |
| 0x00453698 | 0x00458AA7 |

12. **73 rows use more shared headers**, with switches that exist already, in place of declarations of their own:

| Headers | Rows |
|---|---|
| stlport/fable_map.h | 25: 0x0047DF8A 0x004DB771 0x004DBBBA 0x004DBCB0 0x004DBCFD 0x004DD0EE 0x004DD4B1 0x004DD583 0x004DD5C4 0x004DF7D3 0x004DF9A0 0x004DFAC5 0x004DFAE3 0x004E00BC 0x004E0C61 0x004E1722 0x005B1C79 0x005B1C9D 0x005B1CE5 0x005B20F5 0x005B2136 0x005B21CA 0x005B2706 0x005B2724 0x005B2747 |
| fable_string.h, rebuild_abi.h, stlport/fable_map.h | 9: 0x004857BC 0x00485AC5 0x00486055 0x005B1CC1 0x005B2177 0x005B2E6C 0x00CD2860 0x00CD2D61 0x00CD365E |
| engine/EHeroTrainableStatType.h, stlport/fable_map.h | 6: 0x00450EBB 0x00450F08 0x00451739 0x0045177A 0x0045324F 0x0045326D |
| engine/EClothingSuitPart.h, stlport/fable_map.h | 4: 0x004DB7BE 0x004DD12F 0x004DF7FF 0x004E0900 |
| engine/EOpinionAttitudeType.h, stlport/fable_map.h | 4: 0x004DBAAF 0x004DD3C4 0x004DF92A 0x004E06C3 |
| engine/CComboMultiplierData.h, stlport/fable_map.h | 3: 0x004DB8D7 0x004DD233 0x004EB953 |
| engine/CHeroStatIncreaseData.h, engine/EDamageAttribute.h, stlport/fable_map.h | 3: 0x004DB8FB 0x004DD25D 0x004EB971 |
| engine/CDefString.h, engine/CObjectAugmentationParticleSet.h, engine/EObjectAugmentationType.h, stlport/fable_map.h | 3: 0x004DB97B 0x004DD2D7 0x004EBAB0 |
| engine/CDefString.h, engine/EObjectAugmentationType.h, stlport/fable_map.h | 3: 0x004DB9C8 0x004DD301 0x004DF8AD |
| engine/FRONTEND_SCREEN.h, stlport/fable_map.h | 3: 0x0059AF5F 0x0059B06E 0x0059B32A |
| engine/EScriptActiveStatus.h, fable_string.h, rebuild_abi.h, stlport/fable_map.h | 3: 0x00CD283C 0x00CD2D37 0x00CD3640 |
| engine/CHeroAbilityStatPackage.h, engine/CHeroAbilityStatWeight.h, stlport/fable_map.h | 2: 0x00458AA7 0x00458B9D |
| engine/CHeroAbilityStatPackage.h, stlport/fable_map.h | 1: 0x00458C19 |
| engine/EClothingSuitPart.h | 1: 0x004E7CC3 |
| engine/CComboMultiplierData.h, engine/CHeroStatIncreaseData.h, stlport/fable_map.h | 1: 0x004EB9E8 |
| engine/FRONTEND_SCREEN.h | 1: 0x005953E2 |
| stlport/fable_containers.h, stlport/fable_map.h | 1: 0x0059EB0C |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Two callee names go from one PDB name to another: 0x00458AA7 and 0x00458C19 (item 4).

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. No name without a PDB entry has a PDB name of the same function and class with another signature.

**Rows (77)**


**Own functions.** All 77 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Open, as at HEAD.** 0x00CBFB7D `RunCutsceneMacro` calls 0x00CD365E; it is no landed row.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: the constructors of 20 maps get their names, with their callers (C_MAPCTOR_2)`
- Body: `The default constructors of twenty maps, with the tree constructors they call, had made-up names, and the callers used others. They take the names of FableWin.pdb and of STLport 4.6; the type of each comes from the member that its caller constructs. Two class constructors beside them get their names from the same evidence. No shared header changes.`
