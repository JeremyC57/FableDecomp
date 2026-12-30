# C_NCURE_2: speed copies called where Fable.exe has size copies (and the reverse), part 2: definitions, containers, in-game menu and inventory, 85 rows

Account C link-first kit, from the order on called copies, part 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Measured against Fable.exe, on the objects of the trial:** `EXE C_NCURE_2 rows 85 equal to Fable.exe 85 other bytes 0 other target 0`; `RETAIL rows 85 EQUAL 85`.
- **Called copies that differ from Fable.exe: 116 at HEAD, 0 now. Unused ones: 29 at HEAD, 14 now, none of them new.**
- **37 unused copies in rows OUTSIDE the kit differ from their homes, as at HEAD** (DIFFCOPY_OK.txt has every one with its evidence; the pre-check stops at step 6b only for this list). The kit changes none of these rows. The list appears now because the homes get their own names or their first line in the table of own names here: 24 copies of `CThing::PeekTC<const CTCInventoryAbilities>` 0x00580FB8, 11 of `PeekTC<const CTCHeroExperience>` 0x0058104F, one of `PeekTC<const CTCFishing>` 0x00485EEE and one of `std::vector<unsigned char>::resize` 0x004861DF (in 0x009D87F0; the copies in 0x004A21F0, 0x009A3640 and 0x009FED30 have the home's bytes since C_NCURE_18). The homes are size copies, the 37 are speed copies; nothing in their objects refers to them. Each does the same as its home on all runs. The general program (emu_valid.py) leaves one to three planted mistakes unfound in each `PeekTC` copy; a second one written for this function (peek.py, 28 prepared cases) finds 7 of 7.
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
- **One caller without a row:** `callkit.py` (section 4, "to look at 1") gives the call at 0x008776BE of 0x00878390 to 0x008771A0. It is not in that function, which ends at 0x00877690; it stands in the next one, which is not landed yet.
- **Classes of their own that stay:** CThingFilter_IsRegionEntranceActive in 0x004A3740, CThingFilter_IsMySleepPoint in 0x00969E70 and CCompressionInfo in 0x00A3AD20. No shared header has them (LOCAL_KEPT.tsv).
- **Shared headers:** fifteen get a switch that is off by default. engine/CTCHeroExperience.h is changed by C_NHARD_2 too, at another place; both apply in either order.

## 1. What changes

85 rows. 8 functions take another name; the others keep theirs and only call by better names. Shared headers: 15 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NCURE_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00455FF4 | `void * CCreatureGenerationFamilyDef_scalar_deleting_destructor(CCreatureGenerationFamil...` | `void * CCreatureGenerationFamilyDef::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00485EEE | `bool CTCInterface::GetInterface_0xb1(CTCBase **)` | `bool CThing::PeekTC<CTCFishing const>(CTCFishing const **) const` | FableWin.pdb, Ego_d.pdb |
| 0x004D7E90 | `void * CTCOwnedEntity_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCOwnedEntity::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D96B7 | `void * CTCFlourishTarget_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCFlourishTarget::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00580FB8 | `bool CTCShop::GetInterface_0x6f(CTCBase **)` | `bool CThing::PeekTC<CTCInventoryAbilities const>(CTCInventoryAbilities const **) const` | FableWin.pdb, Ego_d.pdb |
| 0x0058104F | `bool CTCShop::GetInterface_0x68(CTCBase **)` | `bool CThing::PeekTC<CTCHeroExperience const>(CTCHeroExperience const **) const` | FableWin.pdb, Ego_d.pdb |
| 0x00742910 | `void * CModeThunderLightningStorm_scalar_deleting_destructor(CModeThunderLightningStorm...` | `void * NCreatureMode::CModeThunderLightningStorm::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0079A4B0 | `void * CTCShopKeeper_scalar_deleting_destructor(CTCShopKeeper *, int, unsigned int)` | `void * CTCShopKeeper::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00456010 | `CCreatureGenerationFamilyDef::~CCreatureGenerationFamilyDef(void)` | 0x00455FF4 |
| 0x00742930 | `NCreatureMode::CModeThunderLightningStorm::~CModeThunderLightningStorm(void)` | 0x00742910 |
| 0x0079A4D0 | `CTCShopKeeper::~CTCShopKeeper(void)` | 0x0079A4B0 |
| 0x0129CB44 | `unsigned long const NAVIGATOR_TYPE_FLYER` | 0x004A6E30 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x0047C8C0 - -> /O2 /Oy /W3 /Gr, 0x0049B5A0 - -> /O2 /Oy /W3 /Gr, 0x0049B6B0 - -> /O2 /Oy /W3 /Gr, 0x009AE390 - -> /O2 /Oy /W3 /Gr, 0x00A5B650 - -> /O2 /Oy /W3 /Gr, 0x00EDA8C0 /O2 /Oy /W3 /d2inlT59 -> /O2 /Oy /W3.

**Not a plain rename.** The objects of these rows held copies of functions of other addresses that the row calls and that differ from Fable.exe (116 at HEAD, 0 now), so that a program linked from them would call code Fable.exe does not have. The kit has 85 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122D874 | `CStringParser` | 1 | 1 | 1 | 1 | 0 | 0x00485C90 |
| 0x0122E0FC | `CMemoryFile` | 16 | 16 | 1 | 16 | 0 | 0x004FE2A0 |
| 0x0122FFCC | `CAnimFilterBase` | 3 | 3 | 1 | 3 | 0 | 0x00740640 0x00742910 |
| 0x01230BA0 | `CDefPointeeBase` | 10 | 10 | 1 | 10 | 0 | 0x004EBB1C |
| 0x01231710 | `CBaseClass` | 1 | - | - | 1 | 0 | 0x004ABF40 0x004ABF80 |
| 0x0123360C | `CEnvironmentThemeDaySetDef` | 25 | 25 | 0, 1 | 25 | 0 | 0x00455C43 0x00455C64 0x0045C0E1 |
| 0x0123390C | `CCreatureGenerationFamilyDef` | 25 | 25 | 1 | 25 | 0 | 0x00455FCA 0x00455FF4 |
| 0x012345A4 | `CSpecialAbilitiesFireballSpellDef` | 25 | 25 | 0, 1 | 25 | 0 | 0x00457B35 0x00457B56 0x00457B72 0x00460289 |
| 0x012346DC | `CSpecialAbilitiesBurntEffectDef` | 25 | 25 | 0, 1 | 25 | 0 | 0x00457E3A 0x00457E5B 0x00457E77 0x00460502 |
| 0x01234A1C | `CAttackPatternDef` | 25 | 25 | 0, 1 | 25 | 0 | 0x004584C7 0x004584E8 0x00458504 0x004611C0 |
| 0x0123610C | `CAbilityButtonGuiDef` | 25 | 25 | 1 | 25 | 0 | 0x0047652B |
| 0x01236174 | `CLensFlareElementDef` | 25 | 25 | 1 | 25 | 0 | 0x004769D0 |
| 0x01236434 | `CAppearanceModifierScalingDef` | 25 | 25 | 1 | 25 | 0 | 0x00479EF4 |
| 0x01237F1C | `CIntelligentPointer<const CThing>` | 1 | 1 | 0 | 1 | 0 | 0x004D966F 0x004D96B7 |
| 0x01238B54 | `CGameJoystickManager` | 1 | 1 | 1 | 1 | 0 | 0x0049BB60 0x0049BB90 |
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1 | 0 | 1 | 0 | 10 rows |
| 0x01238C8C | `CScriptThing` | 79 | 79 | 1 | 79 | 0 | 0x004ABF40 0x004ABF80 0x006E7B40 |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 1 | 0 | 1 | 0 | 0x00798E70 0x0079A4B0 |
| 0x0123EB4C | `CTCOwnedEntity` | 28 | 28 | 0 | 28 | 0 | 0x004D7E46 0x004D7E90 |
| 0x0123EF34 | `CTCFlourishTarget` | 28 | 28 | 0 | 28 | 0 | 0x004D966F 0x004D96B7 |
| 0x01267568 | `CAnimFilterOfGroup` | 3 | 3 | 0 | 3 | 0 | 0x00740640 0x00742910 |
| 0x01267DF4 | `NCreatureMode::CModeThunderLightningStorm` | 12 | 12 | 0 | 12 | 0 | 0x00740640 0x00742910 |
| 0x0126C154 | `CTCShopKeeper` | 28 | 28 | 0 | 28 | 0 | 0x00798E70 0x0079A4B0 |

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

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00455FCA | CCreatureGenerationFamilyDef | none |
| 0x00455FF4 | CCreatureGenerationFamilyDef | none |
| 0x00460502 | CSpecialAbilitiesBurntEffectDef | none |
| 0x004611C0 | CAttackPatternDef | none |
| 0x0047C8C0 | CHeroLogBook CHeroLogBookEntry CWideString _Const_traits _Identity _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less pair vector | none |
| 0x004804DE | CTCFishing | none |
| 0x004830A1 | CTCFishing | none |
| 0x00485C90 | CCharString CStringParser CTokenList SNode | none |
| 0x00485EEE | CTCInterface | none |
| 0x0048608C | CDateAndTime __false_type random_access_iterator_tag vector | none |
| 0x00490927 | CFrontEnd CMainGameComponent CPlayer CPlayerGui CSubtitleRenderer CTBaseSingletonNoDefaultAlloc CTCActiveStateA CTCActiveStateB CThing CThingCreatureBase CThingPlayerCreature CWorld | none |
| 0x0049B5A0 | _STLP_alloc_proxy _Vector_base __false_type allocator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag output_iterator_tag random_access_iterator_tag vector | none |
| 0x0049BB60 | CBaseClassNonCopyable CGameJoystickManager | none |
| 0x0049BB90 | CBaseClassNonCopyable CGameJoystickManager | none |
| 0x0049BE90 | CParticleEnvironmentInteraction CThingFilter_HasPhysicsMesh | none |
| 0x004A3740 | CThingFilter_InRegion | CThingFilter_IsRegionEntranceActive |
| 0x004ABF40 | CBase CCPPointerInfo CCountedPointer_CScriptThing CScriptThing | none |
| 0x004ABF80 | CBase CCPPointerInfo CCountedPointer_CScriptThing CScriptThing | none |
| 0x004D7E46 | CTCOwnedEntity | none |
| 0x004D7E90 | CTCBase | none |
| 0x004D966F | CTCFlourishTarget | none |
| 0x004D96B7 | CTCBase | none |
| 0x00580FB8 | CTCShop | none |
| 0x0058104F | CTCShop | none |
| 0x00583BD5 | CManager CPlayerGui CTBaseSingletonNoDefaultAlloc CTCInGameMenu CTCInventory CTCQuestStartTarget CThing | none |
| 0x005BE284 | CCategory | none |
| 0x005BEB57 | CPlayer CPlayerGui CPlayerGuiDef CRegion CTCBase CTCInventoryBase CThingPlayerCreature | none |
| 0x005C19A3 | CDataInputStream CItem CMemoryDataInputStream CMemoryDataInputStreamReader CPerItemData | none |
| 0x005C3A95 | CCharString CDefString CDefinitionManager CGameDefinitionManager CPersistContext CTCCarrying CTCInventoryBase CTCInventoryWeapons CThing CThingBase | none |
| 0x005EE6BF | CTCHeroStats CTCInventoryAbilities CThing | none |
| 0x0064A060 | CDrawBase CDrawStatUpdates CKeyPairCompareLess CMultiStatBar CPlayer CPlayerGui CTCBase CTCHeroExperience CThing CThingPlayerCreature CVectorMap allocator bitset pair vector | none |
| 0x0065196C | CCharString CDisplayLink CDrawGuildSeal CGuiDef CMessageQueue CPlayer CPlayerGui CScreen CScreenOwner CTCHeroExperience CThing CThingCreatureBase CThingPlayerCreature CWorld SDequeIterator | none |
| 0x00742910 | CModeThunderLightningStorm | none |
| 0x00798E70 | CCustomerVector CEngineGraphic CTCShopKeeper SCustomerAllocProxy | none |
| 0x0079A4B0 | CTCShopKeeper | none |
| 0x00969E70 | CThingFilter_IsOccupiableOccupied unary_negate | CThingFilter_IsMySleepPoint |
| 0x00A3AD20 | CACompressor CCompressorZlib | CCompressionInfo |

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

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00455C43, 0x00455FCA, 0x00457B35, 0x00457E3A, 0x004584C7, 0x0047652B, 0x004769D0, 0x00479EF4, 0x00485C90, 0x0049BB60, 0x0049BB90, 0x004A3740, 0x004ABF40, 0x004ABF80, 0x004EBB1C, 0x004FE2A0, 0x006E7B40, 0x00740640.
- Slot names against the homes: all 1088 slots of the 36 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?size@?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@QBEIXZ` (home 0x0043CAC0) in 0x0047652B
  - `??$Transfer@J@CPersistContext@@QAEXPBDAAJ@Z` (home 0x004110B0) in 0x0047F58B
  - `??$Transfer@_N@CPersistContext@@QAEXPBDAA_N@Z` (home 0x004107C0) in 0x0047F58B
  - `??$Transfer@M@CPersistContext@@QAEXPBDAAM@Z` (home 0x004107E0) in 0x0047F58B
  - `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` (home 0x004118C0) in 0x004804DE, 0x004830A1
  - `?Release@?$CDefPointer@$$CBVCUILocaleGraphicsDef@NUISystem@@@@QAEXXZ` (home 0x00415830) in 0x004830A1
  - `??$GetTC@VCTCBase@@@CThing@@QAE_NW4ETCInterfaceType@@PAPAVCTCBase@@@Z` (home 0x005943A2) in 0x004A3740
  - `??1?$CCountedPointer@VCMeshDataBank@@@@QAE@XZ` (home 0x00429BF9) in 0x004A6E30, 0x004A9260
  - `?push_back@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEXABQAVCComponent@NUISystem@@@Z` (home 0x00486024) in 0x00545370
  - `??0C2DBoxI@@QAE@ABVC2DCoordI@@J@Z` (home 0x00434740) in 0x0095B820
  - `?ReleaseData@?$CCountedPointer@VCAFile@@@@QAEXXZ` (home 0x0050D5B0) in 0x00A5B650
  - `?erase@?$vector@EV?$allocator@E@std@@@std@@QAEPAEPAE0@Z` (home 0x00485B18) in 0x00A5B650

## 3. Open work

- Tests on the row's own object for 0x0047F58B, 0x004804DE, 0x004830A1, 0x004A3740 and 0x004A6E30.
- The unused copy of 0x005943A2 in the file of 0x004A3740, and with it 0x0049C9B0 as a thin row: after the name of 0x005943A2 is settled in C_NCURE_5.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 85.
- Behaviour tests (`logs/kit_tests.log`): 85 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 85 rows pass, 0 stop.
- Call targets (step 4c): C_NCURE_2: 2756 references, 0 BAD, 0 BAD VALUE, 9 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NCURE_2: 85 rows read, 390 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 85 row objects, 0 clashes; 62 new self names, 35 identical pick-any copies elsewhere, 37 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NCURE_2 renamed homes 51 call sites 81 groups to look at 1
- Local classes (`local_models.py`): 84 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 2223 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): **stopped at step 6b**, which lists the 37 unused outside copies (`logs/precheck.log`, last line; DIFFCOPY_OK.txt). Every other step passed on this build.
- **Selection change (step 7d).** 12 homes, 0x00455C43, 0x00455FF4, 0x00457B35, 0x00457E3A, 0x004584C7, 0x00485EEE, 0x004D7E90, 0x004D96B7, 0x00580FB8, 0x0058104F, 0x00742910, 0x0079A4B0, go from strong to pick-any: 5 deleting destructors, 3 template functions and members of class templates (0x00485EEE, 0x00580FB8, 0x0058104F), 4 with the reason in HOME_CHANGE.tsv (0x00455C43, 0x00457B35, 0x00457E3A, 0x004584C7).
- Full gate, all steps, on this stage: GATES_PASS on d2ffdb3981 (`logs/land_check.log`).

- **Joint headers.** C_NTEXT_2 landed first and changed engine/CTCQuestCompletionUI.h and engine/NInventory_CTCInventoryBase.h too; both files are now the landed text with the lines of this kit added, and FILES.tsv has the landed files as their base. No other file changed after the build.

## Landing

- Queue subject: land: copies that the rows of the definitions, containers, in-game menu and inventory call have the bytes of their homes in Fable.exe now (85 rows)
- Body: Part 2 of the order on called copies. The objects of these rows held inline copies of template and class functions that the row calls and that had other bytes than the function at that address of Fable.exe, mostly because one was built for speed and the other for size. The rows use the shared headers and their switches now, and five deleting destructors are thin rows of the file that writes the class table. No function changes its own bytes.
