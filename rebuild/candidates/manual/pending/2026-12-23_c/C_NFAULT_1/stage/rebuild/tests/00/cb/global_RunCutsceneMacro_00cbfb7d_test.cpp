// Behaviour test for 0x00CBFB7D: RunCutsceneMacro(name, actors, flags, substitutions, setup, skippable) -- plays the lines of a cutscene definition
// Drawn cases: an unknown name; the setup lines before the macro; the skip at any line, with and without lines for it; followers; the lamp; six verbs (GiveHeroMorality, SetFlag, WaitFlag, TeleportToHSP, the fade line, an unknown one); a wait
// ended by the flag, the skip or the running process. The copies of the lookup and of the list reader ("a,b" gives two entries) are called alone, too. Links the row's object. The other verbs, actors and sound cues are not run.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[8192]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { if (++g_fails < 20) printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CScriptGameResourceObjectScriptedThingBase@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CScriptGameResourceObjectScriptedThingBase@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CSFindThing@@YI?AVCScriptThing@@ABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CutsceneMacro_ReadLightScene@@YIXAAVCCharString@@0PAE11@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsNull@@YI_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@UCScreenFilterSThingByPass@@V?$allocator@UCScreenFilterSThingByPass@@@std@@@std@@IAEXPAUCScreenFilterSThingByPass@@ABU3@ABU__false_type@2@I_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@IAEXPAVCScriptGameResourceObjectScriptedThingBase@@ABV3@ABU__false_type@2@I_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?clear@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@QAEPAVCScriptGameResourceObjectScriptedThingBase@@PAV3@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?find@?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?find@?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@_N@std@@@2@@2@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?push_back@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXABVC3DVector@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=_Unused")
#pragma comment(linker, "/alternatename:??1?$vector@UCScreenFilterSThingByPass@@V?$allocator@UCScreenFilterSThingByPass@@@std@@@std@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??4CScriptThing@@QAEAAV0@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??9CWideString@@QBE_NPBG@Z=_Unused")
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEAAJABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=_Unused")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:?Append@CCharString@@QAEXDK@Z=_Unused")
#pragma comment(linker, "/alternatename:?AtmosMusicType@@3PAVCSymbolMap@@A=_Unused")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GDefaultToUsingPhysicsInCutsceneAnimations@NGlobalConsole@@3_NA=_Unused")
#pragma comment(linker, "/alternatename:?GFCharStringToInt@@YIJABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=_Unused")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GFStringToFloat@@YIMPBD@Z=_Unused")
#pragma comment(linker, "/alternatename:?GFStringToInt@@YIJPBD@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetBestThingFromMarkerList@@YI?AVCScriptThing@@ABV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@ABV1@1_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetSymbolSLONG@CSymbolMap@@QBEJABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HACK_GameInfoString@@3VCWideString@@A=_Unused")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_Unused")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?RemoveWhiteSpaceBeginEnd@CCharString@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@HU?$pair@$$CBHVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBHVCCharString@@@std@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHVCCharString@@@std@@@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@J@std@@@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@QAEXPAVCScriptGameResourceObjectScriptedThingBase@@IABV3@@Z=_Unused")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@AAE?AU?$_Rb_tree_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@2@PAU_Rb_tree_node_base@2@0ABVCCharString@@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@HU?$pair@$$CBHVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBHVCCharString@@@std@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBHVCCharString@@@std@@U?$_Nonconst_traits@U?$pair@$$CBHVCCharString@@@std@@@2@@2@U32@ABU?$pair@$$CBHVCCharString@@@2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@2@@Z=_Unused")
extern "C" void __fastcall Function(const void* name, void* actors, void* flags, void* substitutions, bool setup, bool skippable);
#pragma comment(linker, "/alternatename:@Function@24=?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@PAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@3@PAV?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@3@_N4@Z")
static void LogF(const char* format, ...) { char line[400]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); if (strlen(g_log) + strlen(line) + 2 < sizeof g_log) Log(line); }
static char g_want[8192]; static void Want(const char* format, ...) { char line[400]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); strcat(g_want, line); strcat(g_want, " "); }

// CCharString is a pointer to its text object, 0 for the empty text; the function reads the length itself
struct Text { char* Chars; long Length, None; char Buffer[120]; }; static int g_strings; extern "C" { char g_empty; }
static Text* NewText(const char* text) { ++g_strings; if (!*text) return 0; Text* t = (Text*)malloc(sizeof(Text)); t->Chars = t->Buffer; strcpy(t->Buffer, text); t->Length = strlen(text); t->None = 0; return t; }
static const char* S(Text* const* self) { return *self ? (*self)->Chars : ""; }
static void Set(Text** self, const char* text) { Text* t = NewText(text); free(*self); *self = t; --g_strings; }
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); *self = NewText(text); return self; }
extern "C" void* __fastcall EmptyString(Text** self) { *self = NewText(""); return self; }
extern "C" void* __fastcall CopyString(Text** self, void*, Text** from) { *self = NewText(S(from)); return self; }
extern "C" void __fastcall FreeString(Text** self) { free(*self); *self = (Text*)1; --g_strings; }
extern "C" void* __fastcall AssignString(Text** self, void*, Text** from) { Set(self, S(from)); return self; }
extern "C" void* __fastcall AssignText(Text** self, void*, const char* text) { Set(self, text); return self; }
extern "C" void* __fastcall AddChar(Text** self, void*, char c) { char t[120]; sprintf(t, "%s%c", S(self), c); Set(self, t); return self; }
extern "C" const char* __fastcall GetChars(Text** self) { return S(self); }
extern "C" bool __fastcall Differs(Text** self, void*, const char* text) { return strcmp(S(self), text) != 0; }
extern "C" bool __fastcall SameData(const Text* self, void*, const Text* other) { return !strcmp(self->Chars, other->Chars); }
extern "C" long __fastcall FindChar(Text** self, void*, char c) { const char* p = strchr(S(self), c); return p ? p - S(self) : -1; }
extern "C" void* __fastcall SubString(Text** self, void*, Text** result, unsigned long first, unsigned long count) { char t[120]; strcpy(t, S(self) + first); if (count < strlen(t)) t[count] = 0; *result = NewText(t); return result; }
extern "C" void* __fastcall AddToString(Text** result, Text** a, char c) { char t[120]; sprintf(t, "%s%c", S(a), c); *result = NewText(t); return result; }
extern "C" bool __fastcall SaysTrue(Text** self) { return !stricmp(S(self), "true"); }
extern "C" bool __fastcall SaysFalse(Text** self) { return !stricmp(S(self), "false"); }
extern "C" float __fastcall ToFloat(Text** self) { return (float)atof(S(self)); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@EmptyString@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignString@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@AssignText@12")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@D@Z=@AddChar@12")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=@GetChars@4")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=@Differs@12")
#pragma comment(linker, "/alternatename:??8?$CBasicString@D@@QBE_NABV0@@Z=@SameData@12")
#pragma comment(linker, "/alternatename:?FindCharPos@CCharString@@QBEJD@Z=@FindChar@12")
#pragma comment(linker, "/alternatename:?GetSubString@CCharString@@QBE?AV1@KK@Z=@SubString@20")
#pragma comment(linker, "/alternatename:?GFCharStringToFloat@@YIMABVCCharString@@@Z=@ToFloat@4")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@D@Z=@AddToString@12")
#pragma comment(linker, "/alternatename:?IsTrue@@YI_NABVCCharString@@@Z=@SaysTrue@4")
#pragma comment(linker, "/alternatename:?IsFalse@@YI_NABVCCharString@@@Z=@SaysFalse@4")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_empty")
// the definition: eight lists of lines
static void* g_defTable[8]; static char g_def[0x9C]; static char g_manager[8]; static bool g_known; static void* g_name; struct Lines { Text **First, **Last, **End; };
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void __fastcall DeleteDefinition(void* d) { CHECK(d == g_def); Log("gone"); }
static void* g_other; static void __fastcall DeleteOther(void* d) { CHECK(d == g_other); Log("other"); }
extern "C" void* __fastcall GetManager() { return g_manager; }
extern "C" void** __fastcall FindDefinition(void* manager, void*, void** result, const void* name) { CHECK(manager == g_manager && name == g_name); Log("find"); *result = g_known ? g_def : 0; if (g_known) ++At<long>(g_def, 4); return result; }
static void SetLines(Lines* lines, const char* text)                        // one line for each part between bars
{
    lines->First = lines->Last = (Text**)malloc(64); lines->End = lines->First + 16; char t[400]; strcpy(t, text); for (char* p = strtok(t, "|"); p; p = strtok(0, "|")) *lines->Last++ = NewText(p);
}
static void FreeLines(Lines* lines) { for (Text** p = lines->First; p != lines->Last; ++p) FreeString(p); free(lines->First); lines->First = lines->Last = lines->End = 0; }
class CCharString { public: Text* Data; }; namespace std { template<class T> class allocator { }; template<class T, class A> class vector { public: vector& operator=(const vector& from); Lines Data; }; }
template<> std::vector<CCharString, std::allocator<CCharString> >& std::vector<CCharString, std::allocator<CCharString> >::operator=(const vector& from)
{
    FreeLines(&Data); Data.First = Data.Last = (Text**)malloc(64); Data.End = Data.First + 16; for (Text** p = from.Data.First; p != from.Data.Last; ++p) *Data.Last++ = NewText(S(p)); return *this;
}
extern "C" void __fastcall CutLines(Lines* lines, void*, unsigned count) { CHECK(count == 0); while (lines->Last != lines->First) FreeString(--lines->Last); }
#pragma comment(linker, "/alternatename:?resize@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXI@Z=@CutLines@12")
extern "C" { long g_cue; bool g_byButton; char g_override; void* g_runner; void* g_gui; void* g_game; }
extern "C" void __fastcall PlaySound(void* sounds, long cue) { CHECK(At<long>(sounds, 4) == 0); LogF("cue%d", cue); }
extern "C" void __fastcall MusicTypes() { Log("music"); }
extern "C" void __fastcall InCutscene(void* renderer, void*, bool on) { CHECK(renderer == (char*)g_gui + 0x18); LogF("subtitles%d", on); }
bool __fastcall CutsceneCameraPreloader(std::vector<CCharString, std::allocator<CCharString> >& lines, bool on, long* cue) { CHECK(on && cue == &g_cue); LogF("preload%d", lines.Data.Last - lines.Data.First); *cue = 5; return true; }
#pragma comment(linker, "/alternatename:?Get@CScriptDefinitionManager@@SIAAV1@XZ=@GetManager@0")
#pragma comment(linker, "/alternatename:?PActiveProcess@CASuspendableProcess@@1PAV1@A=_g_runner")
#pragma comment(linker, "/alternatename:?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z=@FindDefinition@16")
#pragma comment(linker, "/alternatename:?PlayCutsceneSound@@YIXAAV?$map@HVCCharString@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@3@@std@@H@Z=@PlaySound@8")
#pragma comment(linker, "/alternatename:?InitializeMusicTypes@@YIXXZ=@MusicTypes@0")
#pragma comment(linker, "/alternatename:?SetAsInCutscene@CSubtitleRenderer@@QAEX_N@Z=@InCutscene@12")
#pragma comment(linker, "/alternatename:?g_CutsceneSoundFrame@@3JA=_g_cue")
#pragma comment(linker, "/alternatename:?g_bSkipCutsceneWithActionButton@@3_NA=_g_byButton")
#pragma comment(linker, "/alternatename:?GlobalCutsceneOverridingMusic@@3_NA=_g_override")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_gui")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_g_game")
template<class T> class CDefPointer; class CDefinitionManager { public: template<class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const; };
class CCutsceneDef; static void Lookup()                                   // the row's own copy of GetDef<CCutsceneDef>(name, out), with an empty handle, one of another definition, one of the same
{
    static char other[8]; Text* name = 0; g_name = &name; g_defTable[1] = (void*)DeleteOther;
    for (int i = 0; i < 12; ++i) {
        long others = i & 1; g_known = (i & 2) != 0; int kind = (i >> 2) % 3; At<void*>(g_def, 0) = At<void*>(other, 0) = g_defTable; At<long>(g_def, 4) = At<long>(other, 4) = others; char* before = kind == 0 ? 0 : kind == 1 ? other : g_def; if (before) ++At<long>(before, 4); void* out = before; g_other = other;
        CHECK(((CDefinitionManager*)g_manager)->GetDef(*(const CCharString*)&name, (CDefPointer<const CCutsceneDef>*)&out) == g_known); CHECK(out == (g_known ? g_def : before)); EXPECT(g_known && kind == 1 && !others ? "find other " : "find "); if (out) --At<long>(out, 4); CHECK(At<long>(g_def, 4) == others && At<long>(other, 4) == others);
    }
}
// the row's own copy of CSExtractParameterList(text, list): the parts between the commas are added to the list, an empty last part is not
extern "C" int __fastcall Extract(Text** text, Lines* list);
#pragma comment(linker, "/alternatename:@Extract@8=?CSExtractParameterList@@YIHAAVCCharString@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z")
static void Split()
{
    static const char* const texts[] = { "a,b", "", "a", ",", "a,", ",b", "a,,b", "12.5,-3,0.25", " x y, z,", "one,two,three,four,five,six" };
    for (int i = 0; i < 20; ++i) {
        const char* part[12]; int count = 0, held = i / 10; char t[80]; strcpy(t, texts[i % 10]); char* p = t; for (;;) { char* comma = strchr(p, ','); if (comma) *comma = 0; if (comma || *p) part[count++] = p; if (!comma) break; p = comma + 1; }
        if (i % 10 == 0) CHECK(count == 2 && !strcmp(part[0], "a") && !strcmp(part[1], "b"));
        Text* text = NewText(texts[i % 10]); Lines list = { 0, 0, 0 }; if (held) { SetLines(&list, "before"); list.End = list.Last; } int strings = g_strings;
        CHECK(Extract(&text, &list) == held + count); CHECK(list.Last - list.First == held + count); CHECK(g_strings == strings + count); CHECK(!strcmp(S(&text), texts[i % 10])); if (held) CHECK(!strcmp(S(list.First), "before"));
        for (int k = 0; k < count && list.First + held + k < list.Last; ++k) { if (strcmp(S(list.First + held + k), part[k])) { ++g_fails; printf("part %d of '%s' is '%s'\n", k, texts[i % 10], S(list.First + held + k)); } }
        FreeLines(&list); FreeString(&text);
    }
}
// things: 12 bytes, the first word is the class table
struct Thing { void** Table; long Number, Rest; }; static void* g_thingTable[80]; static int g_things; static const long HERO = 100;
extern "C" void* __fastcall MakeThing(Thing* self) { self->Table = g_thingTable; self->Number = 0; self->Rest = 0; ++g_things; return self; }
extern "C" void* __fastcall CopyThing(Thing* self, void*, const Thing* from) { *self = *from; ++g_things; return self; }
extern "C" void __fastcall FreeThing(Thing* self) { self->Table = 0; --g_things; }
extern "C" void __fastcall AddThing(Lines* things, void*, const Thing* thing)
{
    int count = (Thing*)things->Last - (Thing*)things->First; Thing* t = (Thing*)malloc(12 * (count + 1)); memcpy(t, things->First, 12 * count); CopyThing(t + count, 0, thing); free(things->First); things->First = (Text**)t; things->Last = things->End = (Text**)(t + count + 1);
}
extern "C" void __fastcall FreeThings(Lines* things) { for (Thing* t = (Thing*)things->First; t != (Thing*)things->Last; ++t) FreeThing(t); free(things->First); }
#pragma comment(linker, "/alternatename:?push_back@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXABVCScriptThing@@@Z=@AddThing@12")
#pragma comment(linker, "/alternatename:??1?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAE@XZ=@FreeThings@4")
static void* __fastcall DeleteThing(Thing* self, void*, unsigned flags) { CHECK(!(flags & 1)); FreeThing(self); return self; }
static bool __fastcall IsAlive(const Thing* self) { return self->Number != 11; }
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@XZ=@MakeThing@4")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@CopyThing@12")
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=@FreeThing@4")
// the script interface: only what these macros may call
static void* g_gameTable[0x360]; static void* g_gameObject[1]; static int g_asked, g_skipAt, g_followers; static bool g_lit, g_talking, g_fading; static Thing g_hero;
#define FLAG(name, text) static void __fastcall name(void*, void*, bool on) { LogF(text "%d", on); }
FLAG(DangerMusic, "danger") FLAG(AllowFading, "fading") FLAG(HideDead, "hide") FLAG(LightLamp, "lamp") FLAG(EnableSounds, "sounds")
static void __fastcall CutsceneMode(void*, void*, bool on, bool skippable) { LogF("mode%d%d", on, skippable); }
static void __fastcall FadeOut(void*, void*, float time, float hold) { LogF("dark%d/%d", (int)(time * 10), (int)(hold * 10)); }
static bool __fastcall IsFading(void*) { return g_fading; }
static void __fastcall FadeIn(void*) { Log("light"); }
static void* __fastcall GetHero(void* game) { CHECK(game == g_gameObject); return &g_hero; }
static void __fastcall GetFollowers(void*, void*, const Thing* hero, Lines* things) { CHECK(hero == &g_hero && !things->First); if (g_followers) { Thing* t = (Thing*)malloc(12 * g_followers); things->First = (Text**)t; things->Last = things->End = (Text**)(t + g_followers); for (int i = 0; i < g_followers; ++i) { MakeThing(t + i); t[i].Number = 10 + i; } } }
static void __fastcall CancelTeleport(void*) { Log("cancel"); }
static bool __fastcall IsScripted(void*, void*, const Thing* thing) { return thing->Number == 12; }
static void __fastcall ThingOut(void*, void*, const Thing* thing, float time) { CHECK(time == 0.5f); LogF("out%d", thing->Number); }
static void __fastcall ThingIn(void*, void*, const Thing* thing, float time) { CHECK(time == 0.5f); LogF("in%d", thing->Number); }
static bool __fastcall LampLit(void*) { return g_lit; }
static bool __fastcall Talking(void*, void*, long conversation) { CHECK(conversation == -1); return g_talking; }
static void __fastcall StopTalk(void*, void*, long conversation, bool now) { CHECK(conversation == -1 && now); Log("quiet"); }
struct Node; static Node* g_waitFlag; static void ChangeFlag(); static char g_process[0x20]; static int g_frames, g_every, g_stopAt;   // the flag A changes in every g_every-th frame; the process is told to stop in frame g_stopAt
static void __fastcall NewFrame(void* game) { CHECK(game == g_gameObject); Log("frame"); if (++g_frames == g_stopAt) g_process[5] = 1; if (g_frames % g_every == 0) ChangeFlag(); }
static bool __fastcall Skipped(void*) { CHECK(!g_byButton); return ++g_asked == g_skipAt; }
static bool __fastcall SkippedByButton(void*) { CHECK(g_byButton); return ++g_asked == g_skipAt; }
static void __fastcall Morality(void* game, void*, float value) { CHECK(game == g_gameObject); LogF("morality%d", (int)(value * 10)); }
static void* __fastcall ThingByName(void* game, void*, Thing* result, Text** name) { CHECK(game == g_gameObject); LogF("thing-%s", S(name)); MakeThing(result); result->Number = 50; return result; }
static void __fastcall Teleport(void* game, void*, const Thing* thing, const Thing* to, bool face) { CHECK(game == g_gameObject); CHECK(thing->Number == HERO && !face); LogF("teleport%d", to->Number); }
struct Node { long Colour; Node *Parent, *Left, *Right; Text* Key; Text* Value; };   // a node of the map of flags or of texts; a flag is the first byte of Value
static void ChangeFlag() { At<bool>(&g_waitFlag->Value, 0) = !At<bool>(&g_waitFlag->Value, 0); }
static void SetMap(Node* n, const char* a, const char* b, const char* c)    // the head and three nodes, b on top
{
    memset(n, 0, 4 * sizeof(Node)); n[1].Key = NewText(a); n[2].Key = NewText(b); n[3].Key = NewText(c); n[0].Parent = n + 2; n[0].Left = n + 1; n[0].Right = n + 3; n[2].Parent = n; n[2].Left = n + 1; n[2].Right = n + 3; n[1].Parent = n[3].Parent = n + 2; n[2].Colour = 1;
}
struct Map { Node* Head; long Count; long Rest; }; static int g_maps;
static Node* Find(Map* self, Text* const* key) { Node* head = self->Head; for (int i = 1; i <= self->Count; ++i) if (!strcmp(S(&head[i].Key), S(key))) return head + i; return head; }
class CScriptGameResourceObjectScriptedThingBase; namespace std { template<class A, class B> struct pair; template<class P> struct _Select1st { }; template<class T> struct less { }; template<class T> struct _Identity { }; template<class V> struct _Rb_tree_node; }
namespace std { template<class K, class V, class S, class C, class A> class _Rb_tree { template<class T> _Rb_tree_node<V>* _M_find(const T& key) const { return (_Rb_tree_node<V>*)Find((Map*)this, (Text* const*)&key); } }; }
typedef std::pair<const CCharString, CScriptGameResourceObjectScriptedThingBase> Actor; typedef std::_Rb_tree<CCharString, Actor, std::_Select1st<Actor>, std::less<CCharString>, std::allocator<Actor> > Actors;
template std::_Rb_tree_node<Actor>* Actors::_M_find<CCharString>(const CCharString& key) const;   // the linker's /alternatename does not reach function templates
typedef std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCharString>, std::allocator<CCharString> > Names;
template<> template<> std::_Rb_tree_node<CCharString>* Names::_M_find<CCharString>(const CCharString&) const { Unused(); return 0; }
class CScriptThing; namespace std { struct random_access_iterator_tag; template<class I, class O, class D> O __fastcall __copy(I first, I last, O result, const random_access_iterator_tag&, D*); }
template<> CScriptThing* __fastcall std::__copy<CScriptThing*, CScriptThing*, int>(CScriptThing*, CScriptThing*, CScriptThing*, const std::random_access_iterator_tag&, int*) { Unused(); return 0; }
extern "C" void* __fastcall FindText(Map* self, void*, Node** result, Text** name) { *result = Find(self, name); return result; }
extern "C" void* __fastcall FlagOf(Map* self, void*, Text** name) { Node* n = Find(self, name); CHECK(n != self->Head); return &n->Value; }
extern "C" void* __fastcall MakeFlags(Map* self) { Node* n = (Node*)calloc(1, sizeof(Node)); n->Left = n->Right = n; self->Head = n; self->Count = 0; ++g_maps; return self; }
extern "C" void __fastcall FreeFlags(Map* self) { CHECK(self->Count == 0); free(self->Head); --g_maps; }
#pragma comment(linker, "/alternatename:?find@?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V1@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V1@@std@@@2@@2@ABVCCharString@@@Z=@FindText@16")
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAEAA_NABVCCharString@@@Z=@FlagOf@12")
#pragma comment(linker, "/alternatename:??0?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAE@XZ=@MakeFlags@4")
#pragma comment(linker, "/alternatename:??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@_N@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAE@XZ=@FreeFlags@4")
// what has to happen
static int g_wantAsked, g_wantCue; static bool WantSkip() { return ++g_wantAsked == g_skipAt; }
static int g_wantFrames; static void WantNewFrame() { Want("frame"); if (++g_wantFrames % g_every == 0) ChangeFlag(); }
static void WantFrame() { WantNewFrame(); Want("cue%d", g_wantCue); if (g_wantCue != -1) ++g_wantCue; }
static const char* const g_macros[5] = { "GiveHeroMorality 12.5|SetFlag A,true|WaitFlag A,true|TeleportToHSP Marker", "FadeOut 0.5,0|SetFlag 'B', false |TeleportToHSP HERO", "SetFlag $x,false|WaitFlag B,false|TeleportToHSP $none|GiveHeroMorality -2", "Unknown 1|SetFlag A,false|SetFlag A,true,true|TeleportToHSP", "SetFlag A,true,true|WaitFlag A,false|TeleportToHSP HERO|WaitFlag A,true" };
static void WantLine(const char* line, Node* flags, bool replace, bool& wasSet)
{
    int target = 0; const char* place = 0; bool value = true; int which = -1;
    if (!strcmp(line, "GiveHeroMorality 12.5")) Want("morality125"); else if (!strcmp(line, "GiveHeroMorality -2")) Want("morality-20");
    else if (!strcmp(line, "TeleportToHSP HERO")) target = HERO; else if (!strcmp(line, "TeleportToHSP Marker")) { target = 50; place = "Marker"; } else if (!strcmp(line, "TeleportToHSP $none")) { target = 50; place = replace ? "NULL" : "$none"; }
    else if (!strcmp(line, "SetFlag A,true")) which = 2; else if (!strcmp(line, "SetFlag A,false")) { which = 2; value = false; } else if (!strcmp(line, "SetFlag A,true,true")) which = wasSet ? -2 : 2; else if (!strcmp(line, "SetFlag 'B', false ")) { which = 3; value = false; }
    else if (!strcmp(line, "SetFlag $x,false")) { which = replace ? 3 : 1; value = false; }
    else if (!strcmp(line, "FadeOut 0.5,0") && !g_fading) Want("dark5/0");
    else if (!strncmp(line, "WaitFlag ", 9) && flags) {
        Node* node = &flags[line[9] == 'A' ? 2 : 3]; value = strstr(line, "true") != 0; while (At<bool>(&node->Value, 0) != value) { if (WantSkip()) break; WantFrame(); if (g_runner && g_stopAt && g_wantFrames >= g_stopAt) break; }
    }
    if (target) { if (place) Want("thing-%s", place); Want("teleport%d", target); WantFrame(); }
    if (which != -1 && flags) { if (which > 0) { At<bool>(&flags[which].Value, 0) = value; wasSet = true; } WantFrame(); }
}
static void WantRun(const char* first, const char* second, const char* skip, int preload, Node* flags, bool replace)
{
    const char* lists[3] = { first, second, skip }; char text[400]; const char* line[16]; int count, at = 0; bool wasSet = false, skipping = false; int list = 0;
    #define LOAD(k) { count = 0; strcpy(text, lists[k] ? lists[k] : ""); for (char* p = strtok(text, "|"); p; p = strtok(0, "|")) line[count++] = p; }
    LOAD(0)
    for (; at < count; ++at) {
        if (WantSkip() && !skipping) { if (g_talking) Want("quiet"); WantNewFrame(); at = 0; LOAD(2) skipping = true; if (!count) break; }
        WantLine(line[at], flags, replace, wasSet);
        if (lists[1] && at == count - 1) { LOAD(1) Want("preload%d", preload); g_wantCue = 5; lists[1] = 0; at = -1; }
    }
    Want("subtitles0"); if (skipping) Want("light");
}
static int Count(const char* list) { int n = *list != 0; for (; *list; ++list) n += *list == '|'; return n; }
static unsigned g_seed = 99; static int Draw(int count) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16 & 0x7FFF) % count); }
int main()
{
    int i, k; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong; Lookup(); Split(); g_defTable[1] = (void*)DeleteDefinition; for (i = 0; i < 80; ++i) g_thingTable[i] = (void*)Wrong; g_thingTable[0] = (void*)DeleteThing; g_thingTable[75] = (void*)IsAlive;
    for (i = 0; i < 0x360; ++i) g_gameTable[i] = (void*)Wrong; g_gameObject[0] = g_gameTable; g_game = g_gameObject;
    #define GAME(offset, name) g_gameTable[offset / 4] = (void*)name;
    GAME(0x1C, NewFrame) GAME(0x24, IsScripted) GAME(0xA8, SkippedByButton) GAME(0xB0, Skipped) GAME(0x118, GetHero) GAME(0x120, ThingByName) GAME(0x270, Morality) GAME(0x2E4, LampLit) GAME(0x2E8, LightLamp) GAME(0x364, CancelTeleport) GAME(0x39C, GetFollowers) GAME(0x5BC, StopTalk)
    GAME(0x5C0, Talking) GAME(0x5D0, FadeOut) GAME(0x5D8, FadeIn) GAME(0x5DC, IsFading) GAME(0x5F8, AllowFading) GAME(0x604, CutsceneMode) GAME(0x644, HideDead) GAME(0x858, ThingOut) GAME(0x760, Teleport) GAME(0x85C, ThingIn) GAME(0xAD8, EnableSounds) GAME(0xAEC, DangerMusic)
    g_hero.Table = g_thingTable; g_hero.Number = HERO; static char gui[0x100]; g_gui = gui;
    for (k = 0; k < 3000; ++k) {
        memset(g_def, 0, sizeof g_def); At<void*>(g_def, 0) = g_defTable; long others = Draw(2); At<long>(g_def, 4) = others; g_known = Draw(12) != 0;
        const char* macro = g_macros[Draw(5)]; const char* skip = Draw(3) ? g_macros[Draw(5)] : ""; const char* before = g_macros[Draw(5)]; bool setup = Draw(3) == 0, skippable = Draw(2) != 0, replace = Draw(2) != 0, hasFlags = Draw(5) != 0;
        SetLines(&At<Lines>(g_def, 0x3C), macro); SetLines(&At<Lines>(g_def, 0x48), skip); SetLines(&At<Lines>(g_def, 0x6C), before); int held = g_strings;
        Node flags[4], texts[4], none; memset(&none, 0, sizeof none); none.Left = none.Right = &none; SetMap(flags, "$x", "A", "B"); SetMap(texts, "$x", "$y", "$z"); texts[1].Value = NewText("B"); texts[2].Value = NewText(""); texts[3].Value = NewText("A");
        Map actors = { &none, 0, 0 }, flagMap = { flags, 3, 0 }, textMap = { texts, 3, 0 }; g_lit = Draw(2) != 0; g_talking = Draw(2) != 0; g_fading = Draw(3) == 0; g_followers = Draw(4); g_byButton = Draw(2) != 0; g_skipAt = Draw(3) ? 1 + Draw(8) : 0; g_asked = g_wantAsked = 0; g_cue = 77; g_override = 1; gui[0xF8] = 0;
        bool start[4] = { false, Draw(2) != 0, Draw(2) != 0, replace && Draw(2) }; for (i = 1; i < 4; ++i) At<bool>(&flags[i].Value, 0) = start[i];
        g_waitFlag = flags + 2; g_every = 1 + Draw(4); g_stopAt = Draw(3) ? 1 + Draw(6) : 0; g_runner = Draw(4) ? g_process : 0; g_frames = g_wantFrames = 0; memset(g_process, 0, sizeof g_process); if (g_runner && Draw(6) == 0) g_process[4] = g_process[6] = 1;
        g_want[0] = 0; Want("find"); Text* name = NewText("CS"); g_name = &name;
        if (g_known) {
            Want("mode1%d fading1 danger0", skippable); g_wantCue = -1; if (!setup) { if (!strncmp(macro, "FadeOut", 7)) Want("dark5/0"); Want("preload%d", Count(macro)); g_wantCue = 5; }
            Want("hide1 cancel"); for (i = 0; i < g_followers; ++i) if (i == 0) Want("out10"); if (g_lit) Want("lamp0"); Want("music");
            WantRun(setup ? before : macro, setup ? macro : 0, skip, Count(macro), hasFlags ? flags : 0, replace);
            if (g_followers) Want("in10"); Want("hide0"); if (g_lit) Want("lamp1"); Want("sounds1 fading0"); if (!others) Want("gone");
        }
        bool wanted[4]; for (i = 1; i < 4; ++i) { wanted[i] = At<bool>(&flags[i].Value, 0); At<bool>(&flags[i].Value, 0) = start[i]; }
        Function(&name, &actors, hasFlags ? &flagMap : 0, replace ? &textMap : 0, setup, skippable); EXPECT(g_want);
        for (i = 1; i < 4; ++i) { CHECK(At<bool>(&flags[i].Value, 0) == wanted[i]); FreeString(&flags[i].Key); FreeString(&texts[i].Key); FreeString(&texts[i].Value); }
        FreeString(&name); CHECK(g_strings == held && g_things == 0 && g_maps == 0 && g_frames == g_wantFrames && At<long>(g_def, 4) == others && g_asked == g_wantAsked && gui[0xF8] == (g_known ? 1 : 0) && g_override == (g_known ? 0 : 1)); FreeLines(&At<Lines>(g_def, 0x3C)); FreeLines(&At<Lines>(g_def, 0x48)); FreeLines(&At<Lines>(g_def, 0x6C)); if (g_fails > 6) break;
    }
    printf(g_fails ? "00cbfb7d_TEST FAIL\n" : "00cbfb7d_TEST PASS\n");
    return g_fails ? 1 : 0;
}
