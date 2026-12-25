# C_MAPCTOR_1: the constructors of 11 maps get their names, with their callers (61 rows)

Account C kit (builder CB4), built from the edits of the lists of readers R2 and R3; the map types were read for this kit. Built at 5156aeb505. Gated at 26d9e6b8f1. One new shared header; two shared headers get a switch each, off by default.

**Problem.** The constructors of `std::map` objects and of their trees had made-up names. All of them have nearly the same bytes, so a name was copied from one to the other. Callers used other names again, and a link left the references open.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables that led to wrong functions** (list `table_sweep_2026-12-24`). Five rows of this kit modelled their class with one virtual function of an invented name, or left out overrides that the PDB class record has. They use the shared headers now, and every table has all slots and the length of Fable.exe. Five slot functions of `CWorldMap`, the deleting destructors of the two definition classes and `~COpinionPersonalityDef` had made-up names; they take the names of the PDB, so that the slots lead to them.

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01233F8C `COpinionPersonalityDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00456F71 0x00456FBC 0x00456FD8 |
| 0x012352DC `CPlayerGuiDef` | 25 | 26 slots, 4 wrong, 1 unnamed | right | 0x00459BB6 0x00459E2A |
| 0x01244284 `CIDrawWorldMap` | 12 | 1 slot, 1 wrong | right | 0x005066E0 0x00506940 0x0051CDF0 0x0051D1E0 |
| 0x01244AB4 `CWorldMap{for `CIDrawWorldMap'}` | 12 | 12 slots, 11 wrong | right | 0x005066E0 0x00506940 0x0051CDF0 0x0051D1E0 |
| 0x01244AEC `CWorldMap{for `CBaseClassNonCopyable'}` | 31 | 1 slot | right | 0x005066E0 0x00506940 0x0051CDF0 0x0051D1E0 |

5 more tables have every slot right, as at HEAD.

These 5 tables stay as they are at HEAD: the rows model the class with fewer virtual functions than it has (or with one more), so the table in the object is not the one of Fable.exe. No table is worse than at HEAD, and none is new. "Unnamed" is a slot whose name leads to no landed function. They are open work of the kits that give each class its whole virtual list:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01230EEC `NUISystem::CUIMiscThingsDef` | 25 | 25 slots, 1 unnamed | 25 slots, 1 unnamed | 0x004304E0 0x004317D0 |
| 0x01232D84 `CTargetingDef` | 25 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x004538CB |
| 0x012336DC `CMaterialDef` | 25 | 25 slots, 3 wrong | 25 slots, 3 wrong | 0x00455CD1 |
| 0x01242C34 `CClockDef` | 25 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x004E380E |
| 0x01243054 `CTrapDef` | 25 | 1 slot, 1 unnamed | 1 slot, 1 unnamed | 0x004E3E2A |

Homes whose name changes, with their slot:

| Home | Table and slot | Name now | Evidence |
|---|---|---|---|
| 0x004FB2D0 | 0x01244AB4 slot 3 | `CWorldMap::DrawGetGranularity() const` | Ego_r.pdb, FableWin.pdb |
| 0x0051CE00 | 0x01244AEC slot 11 | `CWorldMap::IsMapUsed(long) const` | Ego_r.pdb, FableWin.pdb |
| 0x0051CDD0 | 0x01244AEC slot 12 | `CWorldMap::GetGranularity() const` | Ego_r.pdb, FableWin.pdb |
| 0x0051CE20 | 0x01244AEC slot 18 | `CWorldMap::GetMap(long)` | one PDB: FableWin.pdb |
| 0x0051CE40 | 0x01244AEC slot 19 | `CWorldMap::PeekMap(long) const` | Ego_r.pdb, FableWin.pdb; also called at 0x00481C9C, which is not landed |
| 0x00456FBC | 0x01233F8C slot 0 | deleting destructor of `COpinionPersonalityDef` | written by the compiler; thin row on 0x00456FD8 |
| 0x00456FD8 | called by 0x00456FBC | `~COpinionPersonalityDef` | Ego_r.pdb, FableWin.pdb |
| 0x00459E2A | 0x012352DC slot 0 | deleting destructor of `CPlayerGuiDef` | written by the compiler; thin row on 0x00459BB6 |

0x00506940 `~CWorldMap`, 0x005066E0 and 0x0051CDF0 keep the class `CWorldMap` of their own that they have at HEAD; it now declares all virtual functions of the two tables in the order of the PDB class record. 0x009F9160 keeps its own STL model too; it was not moved to stlport/fable_map.h. `CWorldMap` has two class tables, 0x01244AB4 for its base `CIDrawWorldMap` and 0x01244AEC for its own functions. engine/COpinionPersonalityDef.h and engine/CPlayerGuiDef.h get one switch each that declares the destructor; it is off by default. The tests of these homes hold their own copy of the body and stay as they are.

2. **0x00451A03 is the destructor of the tree of `std::map<EOpinionAttitudeType, bool>`.** It had a generated name (`dtor_00451a03`), because its element type was thought not to be determinable. `~COpinionPersonalityDef` 0x00456FD8 is its only typed caller: at 0x00456FF1 it calls it for the member at +0x44, which is `AttitudeEnabled`, a `std::map<EOpinionAttitudeType, bool>`, in the member record of Ego_r.pdb. `clear()` 0x004511A6, which it calls, is landed under the same tree. The line of the generated name in `descriptive_names.tsv` is replaced. The only other place that leads to it is the jump at 0x004534BF, which is not landed.

3. **11 chains of three functions.** Each default constructor of a `std::map` or `std::set` calls the constructor of its tree, and that calls the constructor of the tree base, which allocates the header node. At HEAD the first had a made-up class (`map_T_...`, or the name of a function of `CDisplayManager`), and the other two were free functions such as `ListNode_AllocateNode_Variant_C`, one name for several addresses. The type comes from the member that the caller constructs: the offset in Fable.exe was compared with the member list of Ego_r.pdb (there a map has 16 bytes, in Fable.exe 12). The node size is what the base passes to `malloc`: 0x10 bytes and the value.

| Constructor | Tree constructor | Tree base constructor | Type | Node | What proves the type (class, member and its offset in Fable.exe, caller) |
|---|---|---|---|---|---|
| 0x00430345 | 0x0043019F | 0x00430022 | `map<CCharString, long>` | 0x18 | Callers: CClockDef 0x004E380E and CTrapDef 0x004E3E2A (Sound), CPlayerGuiDef 0x00459BB6 (ScriptSprites, MiniMapGraphics), RunCutsceneMacro 0x00CBFB7D |
| 0x00453309 | 0x004517E5 | 0x00450F79 | `map<EWorldMapNameGraphic, unsigned long>` | 0x18 | Member: NUISystem::CUILocaleGraphicsDef::WorldMapRegionName +0x3C; caller 0x0045A0EE |
| 0x0045336D | 0x00451835 | 0x00450FD5 | `map<long, CBlendedParticleEffectSet>` | 0x24 | Member: CMaterialDef::BlendedSwordHitEffects +0x8C; caller 0x00455CD1 |
| 0x0045338B | 0x00451876 | 0x00451022 | `map<ECombatCreatureType, long>` | 0x18 | Member: CCombatTypeDef::AttackPatterns +0x84; caller 0x00455DA3 |
| 0x00453429 | 0x00451916 | 0x004510E8 | `map<ETargetingType, float>` | 0x18 | Member: CTargetingDef::TargetingRanges +0x74; caller 0x004538CB |
| 0x004534A6 | 0x004519D9 | 0x004511CF | `map<EOpinionAttitudeType, bool>` | 0x18 | Member: COpinionPersonalityDef::AttitudeEnabled +0x44; caller 0x00456F71 |
| 0x004534C4 | 0x00451A1A | 0x0045121C | `map<EOpinion, float>` | 0x18 | Member: COpinionSourceDef::ProducedOpinion +0x3C; caller 0x00456FFE |
| 0x00453536 | 0x00451A5B | 0x00451269 | `map<EObjectAugmentationType, float>` | 0x18 | Member: CArmourDef::AugmentationResponse +0x3C; caller 0x00458573 |
| 0x00453572 | 0x00451ADD | 0x00451303 | `set<EWeaponClass>` | 0x14 | Member: CCombatAbilityBlockingData::ValidBlockWeaponTypes +0x20; caller 0x00453DE0 |
| 0x00454AD1 | 0x0045170F | 0x00450E6E | `map<long, CCharString>` | 0x18 | Member: CGlobalDef::ConversationCameras +0xF4; caller 0x00458994 |
| 0x00454AEF | 0x004517BB | 0x00450F2C | `map<CCharString, EGameAction>` | 0x18 | Member: CPlayerGuiDef::GameActionValues +0x940; caller 0x00459BB6 |

4. **Names.** FableWin.pdb has the name of every one of these 11 constructors. The PDB builds use another STL, whose tree classes have other parameters, so no PDB can list the two inner functions; they are spelled as STLport 4.6 declares them (`_tree.h`), and each has a line in `DESCRIPTIVE.tsv`.

5. **Bodies.** All of them use stlport/fable_map.h with switches that exist already, as the landed chain 0x00453554, 0x00451A9C, 0x004512B6 does; each row instantiates its one member. The hand-written bodies go.

6. **0x0043019F has two callers with different containers**: `map<CCharString, long>` 0x00430345 and the landed `multimap<CCharString, long>` 0x0045433F. STLport builds both on the same tree type.

7. **0x004E3E2A `CTrapDef`: the member at +0x28 is the map `Sound` of 12 bytes**, not a class `CTrapTrigger` of 0x18 bytes, as Ego_r.pdb has it.

8. **New shared header engine/CBlendedParticleEffectSet.h**: the value type of `CMaterialDef::BlendedSwordHitEffects`, four members from Ego_r.pdb. engine/CMaterialDef.h only declares the class. 0x0045336D, 0x00451835 and 0x00450FD5 use it. Later work: these landed rows outside the kit still have a local class of this name: 0x0045185F 0x00450FAC 0x0045C212 0x0045C2A2 0x0045C19F 0x0046944C 0x00469345 0x00469381 0x00469309 0x00469639 0x004695B3 0x00469435 0x008EE790 0x008EE890.

9. **0x00455CD1, 0x00456F71 and 0x00459BB6** call their map constructors by the right name. Each class now declares its virtual destructor, as both PDBs have it (`??1CMaterialDef@@UAE@XZ` Ego_r 0x00470F4B, FableWin 0x01932E2C, here 0x00455D44; `??1COpinionPersonalityDef@@UAE@XZ` 0x0045F3D9, 0x0193E299, here 0x00456FD8; `??1CPlayerGuiDef@@UAE@XZ` 0x004757A2, 0x01926704, here 0x00459E46), so that the deleting destructor which the constructor emits stays equal to its home (0x00455D28, 0x00456FBC, 0x00459E2A); without that line the new map members would be destroyed inside it. The type records of both PDBs call `~CMaterialDef` and `~CPlayerGuiDef` compiler-generated and `~COpinionPersonalityDef` written by hand; for the first two the line is there because Fable.exe calls each of them out of line from its deleting destructor. The bodies of the destructors belong to another kit.

10. **0x00465C54 `CCombatAbilityBlockDefBase::Transfer`** calls the tree constructor 0x00451ADD of its `set<EWeaponClass>` and holds a copy of it. That copy differed from the home at HEAD (45 bytes against 42), because the base constructor was expanded in it. The row now gives the base constructor for `EWeaponClass` as a specialization that is not expanded, with the text of STLport, and sets the frame-pointer option back at its end. The copy equals 0x00451ADD now, and that of the base constructor equals 0x00451303.

11. **0x0045A0EE `CUILocaleGraphicsDef`** declares its virtual destructor (Ego_r.pdb 0x0046B9E8, FableWin.pdb 0x01926DC4, here 0x0045A133) and is compiled for size, so the deleting destructor that it writes equals its home 0x0045A117. Compiled for speed, that copy has 30 bytes and clears the stack after the free with `add esp, 4`; Fable.exe has 28 bytes and `pop ecx` at 0x0045A12C. The constructor itself is the same in both forms. At HEAD the copy had 30 bytes too. Both PDBs call this destructor compiler-generated as well; it is declared because 0x0045A117 calls 0x0045A133 (at 0x0045A11A).

12. **Nine rows whose copies of these constructors differed: 0x004304E0 0x004317D0 0x005066E0 0x0051CDF0 0x0062EE80 0x00738DC0 0x007808B0 0x009F9160 0x00B420F0.** Under their right names the constructors meet copies that other landed objects write too: STLport's text, expanded in the function itself, and the compiler leaves an unused copy behind. In these nine rows the copies were compiled for speed (27, 54 and 56 bytes against 22, 25 and 42). Declaring the constructors only, or an `extern template` for them, removes the copy but also the expansion: the own function of 0x004304E0 shrinks from 1039 to 968 bytes, that of 0x005066E0 from 601 to 568, and 0x00B420F0 differs. So each row now has STLport's bodies of these constructors as inline specializations that are compiled for size, as their homes are, marked as scaffolding; the own functions still expand them and are byte-equal. 20 copies of 6 homes differed; the 22 copies there are now, of 7 homes, all equal them, with the same callees:

| Home | Rows with a copy |
|---|---|
| 0x00430022 | 0x004304E0 0x004317D0 0x005066E0 0x0051CDF0 0x007808B0 0x009F9160 0x00B420F0 |
| 0x0043019F | 0x004304E0 0x004317D0 0x005066E0 0x0051CDF0 0x007808B0 0x009F9160 0x00B420F0 |
| 0x00430345 | 0x005066E0 0x0051CDF0 0x009F9160 |
| 0x00450E6E | 0x0062EE80 0x009F9160 |
| 0x0045170F 0x00454AD1 | 0x009F9160 |
| 0x00451303 | 0x00738DC0 |

0x009F9160 also gives its tree class the parameter `_KeyOfValue` that STLport has, so that the tree constructor has its right name, and forces `allocator::allocate`, which was a call in the size-compiled copies. 0x00738DC0 keeps its own STL model: stlport/fable_map.h only declares the copy constructor of a set. **0x0051D1E0** includes the source of 0x005066E0 and has the same three copies, so they are equal there too; only its comment changes.

13. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x00456FBC | 0x00456FD8 |
| 0x00459E2A | 0x00459BB6 |

14. **51 rows use more shared headers**, with switches that exist already, in place of declarations of their own:

| Headers | Rows |
|---|---|
| stlport/fable_map.h | 7: 0x00450F79 0x004517E5 0x00453309 0x00455CD1 0x0045A0EE 0x004E380E 0x004E3E2A |
| fable_string.h, rebuild_abi.h, stlport/fable_map.h | 6: 0x00430022 0x0043019F 0x00430345 0x00450E6E 0x0045170F 0x00454AD1 |
| engine/CMapInfo.h, engine/CWorldMap.h, fable_string.h | 5: 0x004FB2D0 0x0051CDD0 0x0051CE00 0x0051CE20 0x0051CE40 |
| engine/ETargetingType.h, stlport/fable_map.h | 4: 0x004510E8 0x00451916 0x00453429 0x004538CB |
| engine/EGameAction.h, fable_string.h, rebuild_abi.h, stlport/fable_map.h | 3: 0x00450F2C 0x004517BB 0x00454AEF |
| engine/CBlendedParticleEffectSet.h, stlport/fable_map.h | 3: 0x00450FD5 0x00451835 0x0045336D |
| engine/ECombatCreatureType.h, stlport/fable_map.h | 3: 0x00451022 0x00451876 0x0045338B |
| engine/EOpinionAttitudeType.h, stlport/fable_map.h | 3: 0x004511CF 0x004519D9 0x004534A6 |
| engine/EOpinion.h, stlport/fable_map.h | 3: 0x0045121C 0x00451A1A 0x004534C4 |
| engine/EObjectAugmentationType.h, stlport/fable_map.h | 3: 0x00451269 0x00451A5B 0x00453536 |
| engine/EWeaponClass.h, stlport/fable_map.h | 3: 0x00451303 0x00451ADD 0x00453572 |
| engine/COpinionPersonalityDef.h | 2: 0x00456F71 0x00456FD8 |
| engine/CIDrawWorldMap.h | 2: 0x005066E0 0x0051CDF0 |
| engine/EOpinionAttitudeType.h | 1: 0x00451A03 |
| engine/CPlayerGuiDef.h, fable_compiler.h | 1: 0x00459BB6 |
| engine/EWeaponClass.h | 1: 0x00465C54 |
| fable_compiler.h | 1: 0x009F9160 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No changed name goes from a PDB spelling to one that stands in no PDB.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. No name without a PDB entry has a PDB name of the same function and class with another signature.

**Rows (61)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x00430022 | `Queue_Initialize(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<CCharString const, long>>::_Rb_tree_base<std::pair<CCharString const, long>>(std::allocator<std::pair<CCharString const, long>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0043019F | `ListNodeOwner_0043019f::LinkedList_Initialize(unsigned long, unsigned long)` | `std::_Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long>>, std::less<CCharString>>::_Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long>>, std::less<CCharString>>(std::less<CCharString> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00430345 | `std::map_T_00430345::map(void)` | `std::map<CCharString, long, std::less<CCharString>>::map<CCharString, long, std::less<CCharString>>(void)` | FableWin.pdb |
| 0x004304E0 | (caller) | own name unchanged; new callee names: none | |
| 0x004317D0 | (caller) | own name unchanged; new callee names: none | |
| 0x00450E6E | `ListNode_AllocateNode(void **, void *, void const *)` | `std::_Rb_tree_base<std::pair<long const, CCharString>>::_Rb_tree_base<std::pair<long const, CCharString>>(std::allocator<std::pair<long const, CCharString>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00450F2C | `ListNode_AllocateNode_Variant_D(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<CCharString const, EGameAction>>::_Rb_tree_base<std::pair<CCharString const, EGameAction>>(std::allocator<std::pair<CCharString const, EGameAction>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00450F79 | `ListNode_AllocateNode_Variant_E(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<EWorldMapNameGraphic const, unsigned long>>::_Rb_tree_base<std::pair<EWorldMapNameGraphic const, unsigned long>>(std::allocator<std::pair<EWorldMapNameGraphic const, unsigned long>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00450FD5 | `ListNode_AllocateNode_Variant_F(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<long const, CBlendedParticleEffectSet>>::_Rb_tree_base<std::pair<long const, CBlendedParticleEffectSet>>(std::allocator<std::pair<long const, CBlendedParticleEffectSet>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00451022 | `ListNode_AllocateNode_Variant_G(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<ECombatCreatureType const, long>>::_Rb_tree_base<std::pair<ECombatCreatureType const, long>>(std::allocator<std::pair<ECombatCreatureType const, long>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004510E8 | `ListNode_AllocateNode_Variant_I(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<ETargetingType const, float>>::_Rb_tree_base<std::pair<ETargetingType const, float>>(std::allocator<std::pair<ETargetingType const, float>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004511CF | `ListNode_AllocateNode_Variant_L(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<EOpinionAttitudeType const, bool>>::_Rb_tree_base<std::pair<EOpinionAttitudeType const, bool>>(std::allocator<std::pair<EOpinionAttitudeType const, bool>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0045121C | `ListNode_AllocateNode_Variant_M(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<EOpinion const, float>>::_Rb_tree_base<std::pair<EOpinion const, float>>(std::allocator<std::pair<EOpinion const, float>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00451269 | `ListNode_AllocateNode_Variant_N(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<EObjectAugmentationType const, float>>::_Rb_tree_base<std::pair<EObjectAugmentationType const, float>>(std::allocator<std::pair<EObjectAugmentationType const, float>> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00451303 | `Construct_00451303(void **, void *, void *)` | `std::_Rb_tree_base<EWeaponClass>::_Rb_tree_base<EWeaponClass>(std::allocator<EWeaponClass> const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x0045170F | `ListNodeOwner_0045170f::ListNode_Init(unsigned long, unsigned long)` | `std::_Rb_tree<long, std::pair<long const, CCharString>, std::_Select1st<std::pair<long const, CCharString>>, std::less<long>>::_Rb_tree<long, std::pair<long const, CCharString>, std::_Select1st<std::pair<long const, CCharString>>, std::less<long>>(std::less<long> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004517BB | `ListNodeOwner_004517bb::ListNode_Init_D(unsigned long, unsigned long)` | `std::_Rb_tree<CCharString, std::pair<CCharString const, EGameAction>, std::_Select1st<std::pair<CCharString const, EGameAction>>, std::less<CCharString>>::_Rb_tree<CCharString, std::pair<CCharString const, EGameAction>, std::_Select1st<std::pair<CCharString const, EGameAction>>, std::less<CCharString>>(std::less<CCharString> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004517E5 | `ListNodeOwner_004517e5::ListNode_Init_E(unsigned long, unsigned long)` | `std::_Rb_tree<EWorldMapNameGraphic, std::pair<EWorldMapNameGraphic const, unsigned long>, std::_Select1st<std::pair<EWorldMapNameGraphic const, unsigned long>>, std::less<EWorldMapNameGraphic>>::_Rb_tree<EWorldMapNameGraphic, std::pair<EWorldMapNameGraphic const, unsigned long>, std::_Select1st<std::pair<EWorldMapNameGraphic const, unsigned long>>, std::less<EWorldMapNameGraphic>>(std::less<EWorldMapNameGraphic> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00451835 | `ListNodeOwner_00451835::ListNode_Init_F(unsigned long, unsigned long)` | `std::_Rb_tree<long, std::pair<long const, CBlendedParticleEffectSet>, std::_Select1st<std::pair<long const, CBlendedParticleEffectSet>>, std::less<long>>::_Rb_tree<long, std::pair<long const, CBlendedParticleEffectSet>, std::_Select1st<std::pair<long const, CBlendedParticleEffectSet>>, std::less<long>>(std::less<long> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00451876 | `ListNodeOwner_00451876::ListNode_Init_G(unsigned long, unsigned long)` | `std::_Rb_tree<ECombatCreatureType, std::pair<ECombatCreatureType const, long>, std::_Select1st<std::pair<ECombatCreatureType const, long>>, std::less<ECombatCreatureType>>::_Rb_tree<ECombatCreatureType, std::pair<ECombatCreatureType const, long>, std::_Select1st<std::pair<ECombatCreatureType const, long>>, std::less<ECombatCreatureType>>(std::less<ECombatCreatureType> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00451916 | `ListNodeOwner_00451916::ListNode_Init_I(unsigned long, unsigned long)` | `std::_Rb_tree<ETargetingType, std::pair<ETargetingType const, float>, std::_Select1st<std::pair<ETargetingType const, float>>, std::less<ETargetingType>>::_Rb_tree<ETargetingType, std::pair<ETargetingType const, float>, std::_Select1st<std::pair<ETargetingType const, float>>, std::less<ETargetingType>>(std::less<ETargetingType> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x004519D9 | `ListNodeOwner_004519d9::ListNode_Init_L(unsigned long, unsigned long)` | `std::_Rb_tree<EOpinionAttitudeType, std::pair<EOpinionAttitudeType const, bool>, std::_Select1st<std::pair<EOpinionAttitudeType const, bool>>, std::less<EOpinionAttitudeType>>::_Rb_tree<EOpinionAttitudeType, std::pair<EOpinionAttitudeType const, bool>, std::_Select1st<std::pair<EOpinionAttitudeType const, bool>>, std::less<EOpinionAttitudeType>>(std::less<EOpinionAttitudeType> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00451A03 | `dtor_00451a03(CActiveFile *)` | `std::_Rb_tree<EOpinionAttitudeType, std::pair<EOpinionAttitudeType const, bool>, std::_Select1st<std::pair<EOpinionAttitudeType const, bool>>, std::less<EOpinionAttitudeType>>::~_Rb_tree<EOpinionAttitudeType, std::pair<EOpinionAttitudeType const, bool>, std::_Select1st<std::pair<EOpinionAttitudeType const, bool>>, std::less<EOpinionAttitudeType>>(void)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00451A1A | `ListNodeOwner_00451a1a::ListNode_Init_M(unsigned long, unsigned long)` | `std::_Rb_tree<EOpinion, std::pair<EOpinion const, float>, std::_Select1st<std::pair<EOpinion const, float>>, std::less<EOpinion>>::_Rb_tree<EOpinion, std::pair<EOpinion const, float>, std::_Select1st<std::pair<EOpinion const, float>>, std::less<EOpinion>>(std::less<EOpinion> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00451A5B | `ListNodeOwner_00451a5b::ListNode_Init_N(unsigned long, unsigned long)` | `std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, float>, std::_Select1st<std::pair<EObjectAugmentationType const, float>>, std::less<EObjectAugmentationType>>::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, float>, std::_Select1st<std::pair<EObjectAugmentationType const, float>>, std::less<EObjectAugmentationType>>(std::less<EObjectAugmentationType> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00451ADD | `ListNodeOwner_00451add::CList_Initialize(unsigned long, unsigned long)` | `std::_Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>, std::less<EWeaponClass>>::_Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>, std::less<EWeaponClass>>(std::less<EWeaponClass> const & const &)` | no PDB; see `DESCRIPTIVE.tsv` |
| 0x00453309 | `std::map_T_00453309::map(void)` | `std::map<EWorldMapNameGraphic, unsigned long, std::less<EWorldMapNameGraphic>>::map<EWorldMapNameGraphic, unsigned long, std::less<EWorldMapNameGraphic>>(void)` | FableWin.pdb |
| 0x0045336D | `std::map_T_0045336d::map(void)` | `std::map<long, CBlendedParticleEffectSet, std::less<long>>::map<long, CBlendedParticleEffectSet, std::less<long>>(void)` | FableWin.pdb |
| 0x0045338B | `std::map_T_0045338b::map(void)` | `std::map<ECombatCreatureType, long, std::less<ECombatCreatureType>>::map<ECombatCreatureType, long, std::less<ECombatCreatureType>>(void)` | FableWin.pdb |
| 0x00453429 | `std::map_T_00453429::map(void)` | `std::map<ETargetingType, float, std::less<ETargetingType>>::map<ETargetingType, float, std::less<ETargetingType>>(void)` | FableWin.pdb |
| 0x004534A6 | `std::map_T_004534a6::map(void)` | `std::map<EOpinionAttitudeType, bool, std::less<EOpinionAttitudeType>>::map<EOpinionAttitudeType, bool, std::less<EOpinionAttitudeType>>(void)` | FableWin.pdb |
| 0x004534C4 | `std::map_T_004534c4::map(void)` | `std::map<EOpinion, float, std::less<EOpinion>>::map<EOpinion, float, std::less<EOpinion>>(void)` | FableWin.pdb |
| 0x00453536 | `std::map_T_00453536::map(void)` | `std::map<EObjectAugmentationType, float, std::less<EObjectAugmentationType>>::map<EObjectAugmentationType, float, std::less<EObjectAugmentationType>>(void)` | FableWin.pdb |
| 0x00453572 | `std::map_T_00453572::map(void)` | `std::set<EWeaponClass, std::less<EWeaponClass>>::set<EWeaponClass, std::less<EWeaponClass>>(void)` | FableWin.pdb |
| 0x004538CB | (caller) | own name unchanged; new callee names: 0x00453429 | |
| 0x00454AD1 | `std::map_T_00454ad1::map(void)` | `std::map<long, CCharString, std::less<long>>::map<long, CCharString, std::less<long>>(void)` | FableWin.pdb |
| 0x00454AEF | `std::map_T_00454aef::map(void)` | `std::map<CCharString, EGameAction, std::less<CCharString>>::map<CCharString, EGameAction, std::less<CCharString>>(void)` | FableWin.pdb |
| 0x00455CD1 | (caller) | own name unchanged; new callee names: 0x0045336D | |
| 0x00456F71 | (caller) | own name unchanged; new callee names: 0x004534A6 | |
| 0x00456FBC | `COpinionPersonalityDef_scalar_deleting_destructor(COpinionPersonalityDef *, int, unsigned int)` | `COpinionPersonalityDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x00456FD8 | `COpinionPersonalityDef_dtor(COpinionPersonalityDef *)` | `COpinionPersonalityDef::~COpinionPersonalityDef(void)` | Ego_r.pdb and FableWin.pdb |
| 0x00459BB6 | (caller) | own name unchanged; new callee names: 0x00430345, 0x00454AEF | |
| 0x00459E2A | `CPlayerGuiDef_ScalarDeletingDestructor(void *, int, unsigned int)` | `CPlayerGuiDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x0045A0EE | (caller) | own name unchanged; new callee names: 0x00453309 | |
| 0x00465C54 | (caller) | own name unchanged; new callee names: none | |
| 0x004E380E | (caller) | own name unchanged; new callee names: 0x00430345 | |
| 0x004E3E2A | (caller) | own name unchanged; new callee names: 0x00430345 | |
| 0x004FB2D0 | `CWorldMap_DrawGetGranularity(unsigned char const *)` | `CWorldMap::DrawGetGranularity(void) const` | Ego_r.pdb and FableWin.pdb |
| 0x005066E0 | (caller) | own name unchanged; new callee names: none | |
| 0x00506940 | (caller) | own name unchanged; new callee names: none | |
| 0x0051CDD0 | `CWorldMap_GetGranularity(unsigned char const *)` | `CWorldMap::GetGranularity(void) const` | Ego_r.pdb and FableWin.pdb |
| 0x0051CDF0 | (caller) | own name unchanged; new callee names: none | |
| 0x0051CE00 | `CWorldMap_IsMapUsed(CWorldMap *, int, int)` | `CWorldMap::IsMapUsed(long) const` | Ego_r.pdb and FableWin.pdb |
| 0x0051CE20 | `CWorldMap_GetMap(CWorldMap *, void *, int)` | `CWorldMap::GetMap(long)` | FableWin.pdb |
| 0x0051CE40 | `CWorldMap_PeekMap(CWorldMap *, void *, int)` | `CWorldMap::PeekMap(long) const` | Ego_r.pdb and FableWin.pdb |
| 0x0051D1E0 | (caller) | own name unchanged; new callee names: none | |
| 0x0062EE80 | (caller) | own name unchanged; new callee names: none | |
| 0x00738DC0 | (caller) | own name unchanged; new callee names: none | |
| 0x007808B0 | (caller) | own name unchanged; new callee names: none | |
| 0x009F9160 | (caller) | own name unchanged; new callee names: none | |
| 0x00B420F0 | (caller) | own name unchanged; new callee names: none | |

A name with "no PDB" is a tree constructor of STLport 4.6; `DESCRIPTIVE.tsv` names the map and the caller for each.

**Own functions.** All 61 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at 388d89af7c: pre-check PASS; step 4: 62 of 62 rows; step 4c: 383 references, 0 BAD, 13 stand-in names as at HEAD; step 4d: 61 rows, 0 differ; step 6b: exit code 0, 0 clashes, 8 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 57 OK, 4 BETTER. Behaviour tests, `logs/kit_tests.log`: 61 rows, 0 not PASS.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

| Rows | Predicted | Now | Cause |
|---|---|---|---|
| 0x00430022 0x0043019F 0x00450E6E 0x00450F2C 0x00450F79 0x00450FD5 0x00451022 0x004510E8 0x004511CF 0x0045121C 0x00451269 0x00451303 0x0045170F 0x004517BB 0x004517E5 0x00451835 0x00451876 0x00451916 0x004519D9 0x00451A03 0x00451A1A 0x00451A5B 0x00451ADD | split_unknown->agree_std | split_unknown->agree_descriptive | the new name stands in no PDB; it has a line in `DESCRIPTIVE.tsv` or in the registry |

**Eight moves that the build listed as a mismatch.** The build compares with the catalog at HEAD, whose `Module` for these eight constructors is a generated class (`std::map<T_00430345>` and so on), and shows `catalog_standin`. `CATALOG_EDITS.tsv` replaces that entry with the type of the map. With the kit applied, the pre-check shows `agree_pdb` for all eight, as predicted:

| Constructor | Status at HEAD | Status with the kit | Evidence for the name | Evidence for the type (member) |
|---|---|---|---|---|
| 0x00430345 | split_fixable | agree_pdb | `map<CCharString, long>`; FableWin.pdb 0x018EFA80 | CPlayerGuiDef, CClockDef, CTrapDef |
| 0x00453309 | split_unknown | agree_pdb | `map<EWorldMapNameGraphic, unsigned long>`; FableWin.pdb 0x01953078 | CUILocaleGraphicsDef +0x3C |
| 0x0045336D | split_unknown | agree_pdb | `map<long, CBlendedParticleEffectSet>`; FableWin.pdb 0x019537A6 | CMaterialDef +0x8C |
| 0x00453429 | split_unknown | agree_pdb | `map<ETargetingType, float>`; FableWin.pdb 0x01954FA6 | CTargetingDef +0x74 |
| 0x004534A6 | split_unknown | agree_pdb | `map<EOpinionAttitudeType, bool>`; FableWin.pdb 0x01956361 | COpinionPersonalityDef +0x44 |
| 0x00453572 | split_fixable | agree_pdb | `set<EWeaponClass>`; FableWin.pdb 0x0195761C | CCombatAbilityBlockingData +0x20 |
| 0x00454AD1 | split_fixable | agree_pdb | `map<long, CCharString>`; FableWin.pdb 0x01951349 | CGlobalDef +0xF4 |
| 0x00454AEF | split_unknown | agree_pdb | `map<CCharString, EGameAction>`; FableWin.pdb 0x01952F46 | CPlayerGuiDef +0x940 |

**Open, as at HEAD.** 0x004304E0 and 0x004317D0 keep a used copy of `_M_erase` 0x0043020A of `map<CCharString, long>` that is compiled for speed: 59 bytes, the home has 53. It is the same at HEAD and a kit of its own has to cure it. 0x00CBFB7D `RunCutsceneMacro` calls 0x00430345 by its real name already. 0x005066E0, 0x0051CDF0 and 0x0051D1E0 keep an unused copy of the `CPlayerPositionInfo` vector constructor 0x00515720 that differs, as at HEAD. The copy of the array constructor helper `??_H` in 0x00456F71 equals its home 0x004038C0 now (48 bytes; 34 at HEAD).

**Copies and the names they call.** All 61 rows were compiled from the stage and every copy with a home was read against Fable.exe: 0 copies that differ are new. Nine copies call a function by a name that HEAD does not have at that address: 0x00430022, 0x00451303 and 0x00456FD8. These are homes that this kit renames, and the names are the new ones.

**Not checked.** The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 10 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 2 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 8.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE@XZ` | 0x004302CD | 2: 0x004304E0 0x004317D0 | none |
| `?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@J@std@@@2@@Z` | 0x0043020A | 2: 0x004304E0 0x004317D0 | 0x004304E0 0x004317D0 |
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEXXZ` | 0x0043027A | 2: 0x004304E0 0x004317D0 | none |
| `?IsSaving@CPersistContext@@QBE_NXZ` | 0x004AEF50 | 1: 0x00465C54 | none |
| `??0?$vector@VCPlayerPositionInfo@CWorldMap@@V?$allocator@VCPlayerPositionInfo@CWorldMap@@@std@@@std@@QAE@I@Z` | 0x00515720 | 3: 0x005066E0 0x0051CDF0 0x0051D1E0 | none |

## Landing

- Queue subject: `land: the constructors of 11 maps get their names, with their callers (C_MAPCTOR_1)`
- Body: `The default constructors of ten maps and one set, with the tree constructors they call, had made-up names, and the callers used others. They take the names of FableWin.pdb and of STLport 4.6; the type of each comes from the member that its caller constructs. One new shared header holds the value type of one map.`
