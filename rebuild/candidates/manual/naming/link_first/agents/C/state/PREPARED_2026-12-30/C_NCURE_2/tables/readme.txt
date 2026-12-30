[title]
speed copies called where Fable.exe has size copies (and the reverse), part 2: definitions, containers, in-game menu and inventory, 85 rows
[intro]
Account C link-first kit, from the order on called copies, part 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Measured against Fable.exe, on the objects of the trial:** `EXE C_NCURE_2 rows 85 equal to Fable.exe 85 other bytes 0 other target 0`; `RETAIL rows 85 EQUAL 85`.
- **Called copies that differ from Fable.exe: 116 at HEAD, 0 now. Unused ones: 29 at HEAD, 14 now, none of them new.**
- **0x0049C9B0 is not in the kit; HEAD's text stays.** As a thin row of 0x004A3740 its object would hold a copy of `CThing::GetTC(type, CTCBase**)` 0x005943A2 with other bytes, which nothing calls. Forms tried in 0x004A3740:
  - the switch FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE_HASTC: the function itself differs;
  - an inline specialisation with `UsingComponents.test`: 8908 bytes in place of 8948;
  - an inline specialisation with `HasTC`: the function is equal, the copy has the right length (73 bytes) but calls `LowerBound` 0x0040F020, where 0x005943A2 calls the const one 0x004365B0; through a const map the copy is equal, but two calls of the function go to 0x004365B0 then, where Fable.exe calls 0x0040F020;
  - size mode at the end of the file: 8968 bytes in place of 8948.
- **What this shows about 0x005943A2:** it calls the const `LowerBound`, so it is probably `CThing::PeekTC(type, const CTCBase**) const` (FableWin.pdb and Ego_d.pdb have the name). Then `GetTC` for CTCBase has no home, and 0x0049C9B0 can be a thin row. 0x005943A2 belongs to C_NCURE_5.
- **Six rows left the kit:** 0x009BA390 goes with C_STRPARSER_1, 0x005B425B (ResetMannequin) with C_NR402_1, 0x0049FFD0 with C_NTEXT_8, 0x00AB3B10 and 0x00AB4690 with C_NIPT2_4 (below), 0x0049C9B0 keeps the text of HEAD (above).
- **Names: eight rows get another name.** 0x00485EEE, 0x00580FB8 and 0x0058104F are the instances of `CThing::PeekTC` for `const CTCFishing`, `const CTCInventoryAbilities` and `const CTCHeroExperience` (FableWin.pdb and Ego_d.pdb; at HEAD `GetInterface_0xb1`, `_0x6f`, `_0x68` of made-up classes). 0x00455FF4, 0x004D7E90, 0x004D96B7, 0x00742910 and 0x0079A4B0 are the compiler's deleting destructors of their classes (at HEAD free functions with descriptive names).
- **Thin rows, new:** 0x00455FF4 of 0x00455FCA, 0x004D7E90 of 0x004D7E46, 0x004D96B7 of 0x004D966F, 0x00742910 of 0x00740640, 0x0079A4B0 of 0x00798E70, and the 11 rows of the four definition classes (next point). **As at HEAD:** 0x004A9260 of 0x004A6E30.
- **Four constructors are the compiler's own, and five rows joined for that:** the type records of Ego_r.pdb and FableWin.pdb mark the default constructors of CEnvironmentThemeDaySetDef 0x00455C43, CSpecialAbilitiesFireballSpellDef 0x00457B35, CSpecialAbilitiesBurntEffectDef 0x00457E3A and CAttackPatternDef 0x004584C7 compiler-generated. At HEAD each was written out, as a plain function, and the files of the destructors defined it a second time. Now no constructor is written by hand any more: the class declares none (rule R1), and the compiler writes it, as in the original, in the file of `Alloc`, which calls it; and the constructor and the destructors are thin rows of that file:
  - 0x0045C0E1: 0x00455C43, 0x00455C64
  - 0x00460289: 0x00457B35, 0x00457B56, 0x00457B72
  - 0x00460502: 0x00457E3A, 0x00457E5B, 0x00457E77
  - 0x004611C0: 0x004584C7, 0x004584E8, 0x00458504
  The four `Alloc` rows and the deleting destructor 0x00455C64 joined. 0x00460502 and 0x004611C0 had a class of their own at HEAD; they use the shared one now.
- **Compiler flags:** 0x0047C8C0, 0x0049B5A0, 0x0049B6B0, 0x009AE390 and 0x00A5B650 get /Gr, because the copies in them are `__fastcall` in Fable.exe. 0x00EDA8C0 loses /d2inlT59 and has `inline_depth(0)` round the second and third string instead: the inlining limit cut a copy of another function short (0x00433530).
- **Helpers and specialisations this kit adds:**
  - Two helpers that nothing calls, scaffolding, not in Fable.exe, named so in the files. Both stand in the unnamed namespace of their file.
    - `ReferenceDestructor<CStringParser>` in 0x00485C90: without it the called copy of 0x004047D0 has 30 bytes in place of 56. Tried without a helper: `std::_Destroy<CStringParser>` instantiated before and after, more switches of the header; the copy stays wrong.
    - `EmitCScriptThing` in 0x006E7B40 (HEAD has a helper for the constructor alone): writes the constructor, and the called copy of 0x004AB170 has 87 bytes as in Fable.exe; if the helper only constructs, it has 46.
  - Taken away: 0x005C155B, 0x005C15F1, 0x005C1688 and 0x006565E0 had a specialisation with the text of the shared header and a helper that nothing calls. They are plain instances of the member template in engine/CThing.h now (`PeekTC`, `GetTC`), as 0x00485EEE, 0x00580FB8 and 0x0058104F.
  - STLport's own bodies as specialisations with the size or speed setting of their homes: four helpers for CDateAndTime in 0x0048608C, `_M_insert_overflow` of `vector<unsigned char>` in 0x00A5B650 (`noinline`, "Inline-budget" line with the lengths), three of `CPersistContext` for the string classes in 0x0047F58B. No two rows of the kit repeat the same specialisation. 0x009AE390 takes the byte vector's bodies through switches of the shared header.
  - Specialisations that are only declared, so that the row calls the function at its address: `erase` in 0x0047042A, 0x0047652B, 0x004769D0, 0x00476E3E, 0x00479466, 0x004798AB, 0x00479EF4, 0x0047A2F5 and 0x004A3740, `resize` in 0x0047F58B and 0x00A3AD20, `push_back` in 0x0047F58B, `~vector<CAttackHistoryCombo>` in 0x004EBB1C.
  - The empty inline destructor of CActionParamCCountedPointer in 0x004854DF. The one of CGameJoystickManager stands in the shared header, behind the switch that 0x0049BB60 and 0x0049BB90 set; the one of CScriptThing is there already.
  - `#pragma optimize`, counted against HEAD: 13 rows have one `("", on)` more, 11 of them at the end of the file for the template instances, 0x0047F58B and 0x00A5B650 in front of code; 4 rows have one `("s", on)` more, 0x00A3AD20 at the end of the file, 0x00455FCA, 0x0047F58B and 0x00A5B650 in front of code. Ten deleting destructors and destructors that include another file now lose their `("s", on)`; that file has it. 0x009AE390 loses its `("s", on)` and `("", on)`. 20 rows lose their `("y", off)`.
  - Each of them, and each switch of a shared header, was taken out alone (logs/devices.tsv); the ones that no part of the object needs are gone. The pragmas, specialisations and helpers:

| Device | Row | Without it |
|---|---|---|
| `#pragma inline_depth()` | 0x00EDA8C0 | only names, tables or unused parts of the object change |
| `#pragma inline_depth()` | 0x00EDA8C0 | own function 172 bytes in place of 236 |
| `#pragma inline_depth(0)` | 0x00EDA8C0 | own function 226 bytes in place of 236 |
| `#pragma inline_depth(0)` | 0x00EDA8C0 | own function 229 bytes in place of 236 |
| `#pragma optimize("", on)` | 0x0047F58B | called copies differ: 0x0040E1E0 0x00411010 0x00411060 |
| `#pragma optimize("", on)` | 0x005EE6BF | called copies differ: 0x0040F020 0x00410DE0 |
| `#pragma optimize("", on)` | 0x00583BD5 | called copies differ: 0x0040F020 0x00410DE0 0x004365B0 |
| `#pragma optimize("", on)` | 0x0064A060, 0x0065196C | called copies differ: 0x00410DE0 |
| `#pragma optimize("", on)` | 0x00490927, 0x005BE284, 0x005C3A95 | called copies differ: 0x00410DE0 0x004365B0 |
| `#pragma optimize("", on)` | 0x005C19A3 | called copies differ: 0x00440590 0x004428F0 |
| `#pragma optimize("", on)` | 0x004D966F | called copies differ: 0x0048A4F0 |
| `#pragma optimize("", on)` | 0x004D7E46, 0x005BFCD9 | called copies differ: 0x004A9710 |
| `#pragma optimize("", on)` | 0x00A5B650 | own function 113 bytes in place of 184 |
| `#pragma optimize("s", on)` | 0x00455FCA | called copies differ: 0x00455FF4 0x00456010 |
| `#pragma optimize("s", on)` | 0x00A5B650 | called copies differ: 0x00485B6C |
| `#pragma optimize("s", on)` | 0x0047F58B | own function 2925 bytes in place of 2296 |
| `#pragma optimize("s", on)` | 0x00A3AD20 | unused copies differ: 0x004861DF |
| `inline CActionParamCCountedPointer<T>::~CActionParamCCountedPointer() { }` | 0x004854DF | called copies differ: 0x00485524 |
| `inline CGameJoystickManager::CGameJoystickManager() : MainPlayerJoystickDeviceNumber(0), MainPlayerJ..` | 0x0049BB90 | own function 66 bytes in place of 88 |
| `namespace std { template<> vector<CAttackHistoryCombo>::~vector(); }` | 0x004EBB1C | called copies differ: 0x004E81C1 |
| `namespace std { template<> void vector<unsigned char>::resize(size_type, const unsigned char&); }` | 0x00A3AD20 | own function 305 bytes in place of 166 |
| `template <class T> void ReferenceDestructor(T& object) { object.T::~T(); }` | 0x00485C90 | called copies differ: 0x004047D0 (with its instance line) |
| `template<> inline #ifdef _MSC_VER __declspec(noinline) #endif void vector<unsigned char>::_M_insert_..` | 0x00A5B650 | called copies differ: 0x00485B6C |
| `template<> inline CCharString FABLE_FASTCALL CPersistContext::GetDefaultVal<CCharString>() { CPersis..` | 0x0047F58B | unused copies differ: 0x0040E1E0 |
| `template<> inline CDateAndTime* __fastcall __copy_backward(CDateAndTime* first, CDateAndTime* last, ..` | 0x0048608C | own function 223 bytes in place of 224 |
| `template<> inline CDateAndTime* __fastcall __uninitialized_copy(CDateAndTime* first, CDateAndTime* l..` | 0x0048608C | own function 228 bytes in place of 224 |
| `template<> inline CDateAndTime* __fastcall __uninitialized_fill_n(CDateAndTime* first, unsigned int ..` | 0x0048608C | own function 225 bytes in place of 224 |
| `template<> inline void CPersistContext::Transfer<CCharString>(const char* name, CCharString& value) ..` | 0x0047F58B | called copies differ: 0x00411010 |
| `template<> inline void CPersistContext::Transfer<CWideString>(const char* name, CWideString& value) ..` | 0x0047F58B | called copies differ: 0x00411060 |
| `template<> inline void __fastcall fill(CDateAndTime* first, CDateAndTime* last, const CDateAndTime& ..` | 0x0048608C | own function 230 bytes in place of 224 |
| `template<> vector<CAbilityButtonGuiDef>::iterator vector<CAbilityButtonGuiDef>::erase(iterator first..` | 0x0047652B | called copies differ: 0x00476672 |
| `template<> vector<CAbilityTrackDef>::iterator vector<CAbilityTrackDef>::erase(iterator first, iterat..` | 0x0047A2F5 | called copies differ: 0x0047889D 0x0047A452 |
| `template<> vector<CAppearanceModifierScalingDef>::iterator vector<CAppearanceModifierScalingDef>::er..` | 0x00479EF4 | called copies differ: 0x0047A03C |
| `template<> vector<CEngineLocalDetailLayerDef>::iterator vector<CEngineLocalDetailLayerDef>::erase(it..` | 0x004798AB | called copies differ: 0x00477A8A 0x00479A0E |
| `template<> vector<CEnginePrimitiveHandle>::iterator vector<CEnginePrimitiveHandle>::erase(iterator, ..` | 0x004A3740 | called copies differ: 0x00440D70 |
| `template<> vector<CEnvironmentThemeDef>::iterator vector<CEnvironmentThemeDef>::erase(iterator first..` | 0x00476E3E | called copies differ: 0x00476F9B |
| `template<> vector<CLensFlareElementDef>::iterator vector<CLensFlareElementDef>::erase(iterator first..` | 0x004769D0 | called copies differ: 0x00476B17 |
| `template<> vector<COpinionDeedReactionDef>::iterator vector<COpinionDeedReactionDef>::erase(iterator..` | 0x00479466 | called copies differ: 0x00471E17 0x004795E0 |
| `template<> vector<pair<unsigned long, CDefString> >::iterator vector<pair<unsigned long, CDefString>..` | 0x0047042A | called copies differ: 0x00470A66 |
| `template<> vector<pair<unsigned long, CSoundPair> >::iterator vector<pair<unsigned long, CSoundPair>..` | 0x0047042A | called copies differ: 0x0047073F |
| `template<> void vector<CCharString>::push_back(const CCharString&);` | 0x0047F58B | called copies differ: 0x00433040 0x00433530 0x0044BFF0 |
| `template<> void vector<long>::push_back(const long&);` | 0x0047F58B | called copies differ: 0x00440990 |
| `template<> void vector<unsigned char>::resize(unsigned int);` | 0x0047F58B | called copies differ: 0x00485B18 |
| `void EmitCScriptThing() { CScriptThing thing; }` | 0x006E7B40 | the object does not hold the own function |

- **Two rows moved to C_NIPT2_4:** 0x00AB3B10 and 0x00AB4690 (CVertexShaderInput). With the class of the shared header their objects write `~CVertexShaderInput` as a pick-any copy, while the file of 0x00A5EB70 still writes it as a plain function, and the files of 0x00A98760 and 0x00A987B0 hold a deleting destructor of that name with other bytes and use it. All three files belong to C_NIPT2_4. HEAD's texts stay here.
- **Functions that more than one file defines, all as at HEAD:**

| Function | Plain definition in the row | Also in the file or object of |
|---|---|---|
| `CTCFadeOutAndIn::IsFading() const` | 0x0049D310 (not in the kit) | 0x004A3740, as a pick-any copy |

- **Constants:** the empty wide string in 0x004804DE and 0x004830A1 stands at 0x0122D70C in Fable.exe; the tables give 0x0129A8E0 as its home. Same value, as at HEAD.
- **One class table leaves 0x004A3740:** 0x0129C95C, `CBaseIntelligentPointer`. HEAD's object wrote it there; the new one does not. The file of its deleting destructor 0x00A01C50 writes it, equal to Fable.exe (VT_GONE.tsv).
- **Known fault of 0x004A3740:** the name `CWorld::Frame` comes from engine/CWorld.h as C_NHARD_16 changes it; nothing to do in this kit.
- **Classes of their own that stay:** CThingFilter_IsRegionEntranceActive in 0x004A3740, CThingFilter_IsMySleepPoint in 0x00969E70 and CCompressionInfo in 0x00A3AD20. No shared header has them (LOCAL_KEPT.tsv).
- **Shared headers:** fifteen get a switch that is off by default. engine/CTCHeroExperience.h is changed by C_NHARD_2 too, at another place; both apply in either order.

[more]
**Not a plain rename.** The objects of these rows held copies of functions of other addresses that the row calls and that differ from Fable.exe (116 at HEAD, 0 now), so that a program linked from them would call code Fable.exe does not have. The kit has 85 rows.

**Renamed homes.** 8 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00455FF4 | `?CCreatureGenerationFamilyDef_scalar_deleting_destructor@@YIPAXPAVCCreatureGenerationFamilyDef@@HI@Z` | `??_GCCreatureGenerationFamilyDef@@UAEPAXI@Z` |
| 0x00485EEE | `?GetInterface_0xb1@CTCInterface@@QAE_NPAPAVCTCBase@@@Z` | `??$PeekTC@$$CBVCTCFishing@@@CThing@@QBE_NPAPBVCTCFishing@@@Z` |
| 0x004D7E90 | `?CTCOwnedEntity_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCOwnedEntity@@UAEPAXI@Z` |
| 0x004D96B7 | `?CTCFlourishTarget_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCFlourishTarget@@UAEPAXI@Z` |
| 0x00580FB8 | `?GetInterface_0x6f@CTCShop@@QAE_NPAPAVCTCBase@@@Z` | `??$PeekTC@$$CBVCTCInventoryAbilities@@@CThing@@QBE_NPAPBVCTCInventoryAbilities@@@Z` |
| 0x0058104F | `?GetInterface_0x68@CTCShop@@QAE_NPAPAVCTCBase@@@Z` | `??$PeekTC@$$CBVCTCHeroExperience@@@CThing@@QBE_NPAPBVCTCHeroExperience@@@Z` |
| 0x00742910 | `?CModeThunderLightningStorm_scalar_deleting_destructor@@YIPAXPAUCModeThunderLightningStorm@@HI@Z` | `??_GCModeThunderLightningStorm@NCreatureMode@@UAEPAXI@Z` |
| 0x0079A4B0 | `?CTCShopKeeper_scalar_deleting_destructor@@YIPAXPAVCTCShopKeeper@@HI@Z` | `??_GCTCShopKeeper@@UAEPAXI@Z` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x00456010 | `?CCreatureGenerationFamilyDef_dtor@@YIXPAVCCreatureGenerationFamilyDef@@@Z` | `??1CCreatureGenerationFamilyDef@@UAE@XZ` | 0x00455FF4 |
| 0x00742930 | `?CModeThunderLightningStorm_dtor@@YIXPAUCModeThunderLightningStorm@@@Z` | `??1CModeThunderLightningStorm@NCreatureMode@@UAE@XZ` | 0x00742910 |
| 0x0079A4D0 | `?CTCShopKeeper_dtor@@YIXPAVCTCShopKeeper@@@Z` | `??1CTCShopKeeper@@UAE@XZ` | 0x0079A4B0 |
| 0x0129CB44 | `?g_NavigatorTypeHover@@3JA` | `?NAVIGATOR_TYPE_FLYER@@3KB` | 0x004A6E30 |

**Deleting destructors.** 5 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00455FF4 0x004D7E90 0x004D96B7 0x00742910 0x0079A4B0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCompressorZlib.h | FABLE_RETAIL_CCOMPRESSORZLIB_COMPRESS_ELEMENTS | declares Compress 0x00A3AD20 (Ego_r.pdb, FableWin.pdb, Ego_d.pdb) | 0x00A3AD20 |
| engine/CEnvironmentThemeDaySetDef.h | FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF_IMPLICIT_CTOR | takes the declaration of the constructor away, which both PDBs mark compiler-generated; for 0x0045C0E1 | 0x0045C0E1 |
| engine/CGameJoystickManager.h | FABLE_RETAIL_CGAMEJOYSTICKMANAGER_BASE | the class derives from CBaseClassNonCopyable (RTTI), declares its constructor 0x0049BB60 and has the empty inline destructor; for 0x0049BB60 and 0x0049BB90 | 0x0049BB60 0x0049BB90 |
| engine/CMainGameComponent.h | FABLE_RETAIL_CMAINGAMECOMPONENT_HASRENDERED | HasRendered, inline in Fable.exe (FableWin.pdb, Ego_d.pdb); for 0x00490927 | 0x00490927 |
| engine/CPlayerGui.h | FABLE_RETAIL_CPLAYERGUI_GETSTATUPDATES | GetStatUpdates, inline in Fable.exe (FableWin.pdb, Ego_d.pdb); for 0x0064A060 | 0x0064A060 |
| engine/CSpecialAbilitiesFireballSpellDef.h | FABLE_RETAIL_CSPECIALABILITIESFIREBALLSPELLDEF_IMPLICIT_CTOR | the same; for 0x00460289 | 0x00460289 |
| engine/CSubtitleRenderer.h | FABLE_RETAIL_CSUBTITLERENDERER_ISALLOWEDTOSETTEXT | declares IsAllowedToSetText 0x00490927 | 0x00490927 |
| engine/CTCBurntEffect.h | FABLE_RETAIL_CSPECIALABILITIESBURNTEFFECTDEF_IMPLICIT_CTOR | the same; for 0x00460502 | 0x00460502 |
| engine/CTCFishing.h | FABLE_RETAIL_CTCFISHING_ISACTIVE | IsActive, inline in Fable.exe (FableWin.pdb, Ego_d.pdb); for 0x004804DE and 0x004830A1 | 0x004804DE 0x004830A1 |
| engine/CTCHeroExperience.h | FABLE_RETAIL_CTCHEROEXPERIENCE_ISREADYTOLEVELUP | declares IsReadyToLevelUp 0x006D7CB0 (Ego_r.pdb, FableWin.pdb, Ego_d.pdb); for 0x0065196C | 0x0065196C |
| engine/CTCOwnedEntity.h | FABLE_RETAIL_CTCOWNEDENTITY_CTOR | declares the constructor 0x004D7E46 (Ego_r.pdb, FableWin.pdb) | 0x004D7E46 |
| engine/CTCQuestCompletionUI.h | FABLE_RETAIL_CTCQUESTCOMPLETIONUI_ISOPEN | a second switch for the IsOpen that is there; for 0x00490927 | 0x00490927 |
| engine/CTCShopKeeper.h | FABLE_RETAIL_CTCSHOPKEEPER_VSLOTS_REST | declares the other virtual functions of the class (FableWin.pdb); for 0x00798E70 | 0x00798E70 |
| engine/CWorld.h | FABLE_RETAIL_CWORLD_EXPERIENCESPENDINGENABLED | IsExperienceSpendingEnabled, inline in Fable.exe (FableWin.pdb, Ego_d.pdb); for 0x0065196C | 0x0065196C |
| engine/NInventory_CTCInventoryBase.h | FABLE_RETAIL_NINVENTORY_CCATEGORY_HIGHLIGHTEDITEMMAX | declares GetHighlightedItemMaxInCategory 0x005BD993 (Ego_r.pdb, FableWin.pdb, Ego_d.pdb); for 0x005BE284 | 0x005BE284 |

**Selection change (step 7d).** 4 homes go from strong to pick-any: the implicit constructors 0x00455C43, 0x00457B35, 0x00457E3A and 0x004584C7 (above; HOME_CHANGE.tsv).

**Tests.** 73 rows have a new test that links the object of the row; none of these links without it. Each was run again with one error at a time in the machine code of the row: the opposite condition, another number, another place, a removed store, a removed call. 2479 errors, 2292 caught; the other 187 stand with their reason in logs/control/missed.tsv: nearly all change nothing that the function does, three are pops of the x87 stack that no test sees. Twelve rows keep the test of HEAD (MODEL_TESTS.tsv). In 0x00457B56, 0x00457B72, 0x00457E5B, 0x00457E77, 0x004584E8 and 0x00458504 the object has no difference to the one of HEAD but names, in 0x004FE2A0 only copies of other functions changed; their own bytes and call targets equal Fable.exe. The other five are functions of 2259 to 11203 bytes (0x0047F58B, 0x004804DE, 0x004830A1, 0x004A3740, 0x004A6E30), whose tests check a model and do not link the row. This is open work.

**Comments.** Head comments that named a stand-in body or class say what stands there now.
[open]
- Tests on the row's own object for 0x0047F58B, 0x004804DE, 0x004830A1, 0x004A3740 and 0x004A6E30.
- The unused copy of 0x005943A2 in the file of 0x004A3740, and with it 0x0049C9B0 as a thin row: after the name of 0x005943A2 is settled in C_NCURE_5.
[subject]
copies that the rows of the definitions, containers, in-game menu and inventory call have the bytes of their homes in Fable.exe now (85 rows)
[body]
Part 2 of the order on called copies. The objects of these rows held inline copies of template and class functions that the row calls and that had other bytes than the function at that address of Fable.exe, mostly because one was built for speed and the other for size. The rows use the shared headers and their switches now, and five deleting destructors are thin rows of the file that writes the class table. No function changes its own bytes.
[checks]
