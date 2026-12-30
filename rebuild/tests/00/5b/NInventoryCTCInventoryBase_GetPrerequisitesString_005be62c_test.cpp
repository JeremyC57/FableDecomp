// Behaviour test for 0x005BE62C NInventory::CTCInventoryBase::GetPrerequisitesString(CDefPointer<const CQuestCardDef>), linked with the row's own object:
// the text built from the def's prerequisites and the hero's renown; the handle passed by value is given back.
#pragma comment(linker, "/alternatename:@Row@16=?GetPrerequisitesString@CTCInventoryBase@NInventory@@IAE?AVCWideString@@V?$CDefPointer@$$CBVCQuestCardDef@@@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:?CreateFromCharString@CWideString@@SI?AV1@ABVCCharString@@@Z=@WideFrom@8")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@WideText@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@WideCopy@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@WideEnd@8")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@WideAdd@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@WideSum@12")
#pragma comment(linker, "/alternatename:?GFIntToWideString@@YI?AVCWideString@@J@Z=@WideInt@8")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@Symbol@16")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@Has@12")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_main")
#pragma comment(linker, "/alternatename:?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z=_NextNeed")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@PBG@Z=@WideSumText@12")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
static char g_log[4000]; static int g_live = 0;                             // the order of the calls, and the strings that are alive
static void Log(const char* what) { if (strlen(g_log) + strlen(what) < sizeof(g_log) - 2) strcat(g_log, what); }
static SText g_pool[400]; static int g_used = 0;
static SText* Make(const char* chars) { SText* t = &g_pool[g_used < 399 ? g_used++ : 399]; Text(*t, chars); return t; }
extern "C" SText** __fastcall StringNew(SText** self, int) { ++g_live; *self = 0; return self; }                                  // 0x0099E4B0
extern "C" SText** __fastcall StringText(SText** self, int, const char* chars, long length) { NEED(length == -1); ++g_live; *self = Make(chars); return self; }   // 0x0099EBF0
extern "C" SText** __fastcall StringCopy(SText** self, int, SText* const* other) { ++g_live; *self = *other; return self; }       // 0x0099EC30
extern "C" SText** __fastcall StringAssign(SText** self, int, SText* const* other) { *self = *other; return self; }               // 0x0099EFB0
extern "C" void __fastcall StringEnd(SText** self, int) { --g_live; *self = 0; }                                                 // 0x0099EAE0
static const char* Chars(SText* t) { return t ? t->Chars : "(none)"; }
static void Expect(const char* log, int line) { if (strcmp(g_log, log) != 0 && !g_line) { printf("log %s\nnot %s\n", g_log, log); g_line = line; } if (g_live != 0 && !g_line) { printf("live %d\n", g_live); g_line = line; } g_log[0] = 0; g_live = 0; }
struct SWide { char Chars[300]; };                                            // a wide string of the game, kept here as plain characters
static SWide g_wide[200]; static int g_wides = 0, g_wlive = 0;
static SWide* W(const char* a, const char* b = "", const char* c = "", const char* d = "") { SWide* w = &g_wide[g_wides < 199 ? g_wides++ : 199]; sprintf(w->Chars, "%s%s%s%s", a, b, c, d); return w; }
static const char* Of(SWide* const* s) { return *s ? (*s)->Chars : "(ended)"; }
static const char* Narrow(const wchar_t* text) { char* b = (char*)malloc(80); int i = 0; for (; text[i]; ++i) b[i] = (char)text[i]; b[i] = 0; return b; }
extern "C" SWide** __fastcall WideFrom(SWide** result, SText* const* text) { ++g_wlive; *result = W(Chars(*text)); return result; }                          // 0x0099B6A0
extern "C" SWide** __fastcall WideText(SWide** self, int, const wchar_t* text) { ++g_wlive; *self = W(Narrow(text)); return self; }                         // 0x0099B6B0
extern "C" SWide** __fastcall WideCopy(SWide** self, int, SWide* const* other) { ++g_wlive; *self = W(Of(other)); return self; }                            // 0x0099B720
extern "C" void __fastcall WideEnd(SWide** self, int) { --g_wlive; *self = 0; }                                                                            // 0x0099B510
extern "C" SWide** __fastcall WideAdd(SWide** self, int, SWide* const* other) { *self = W(Of(self), Of(other)); return self; }                              // 0x0099B8D0
extern "C" SWide** __fastcall WideSum(SWide** result, SWide* const* a, SWide* const* b) { ++g_wlive; *result = W(Of(a), Of(b)); return result; }             // 0x0099BE70
extern "C" SWide** __fastcall WideInt(SWide** result, long value) { char b[20]; sprintf(b, "%ld", value); ++g_wlive; *result = W(b); return result; }        // 0x00405F00
static int g_bank_;
extern "C" SWide** __fastcall Symbol(void* self, int, SWide** result, SText* const* symbol) { NEED(self == &g_bank_); ++g_wlive; *result = W("<", Chars(*symbol), ">"); return result; }   // 0x009C95E0
struct SMain { char Pad[0x14]; void* TextBank; char Pad18[0x0c]; void* World; };                                                                                 // CMainGameComponent
static SMain g_mainGame = { {0}, &g_bank_, {0}, 0 };
extern "C" { SMain* g_main = &g_mainGame; }
struct SStats { char Pad[0x70]; long Renown; };                               // CTCHeroStats
struct SRow { long Type; void* Part; };
struct SHero { char Pad[0x20]; char Bits[0x24]; SRow* First; SRow* Last; SRow* End; };   // CThing: the parts it has +0x20, their map +0x44
static bool g_has; static SHero g_hero;
extern "C" bool __fastcall Has(void* bits, int, unsigned int type) { NEED(bits == g_hero.Bits && type == 4); return g_has; }                                  // 0x00410DE0, TCI_HERO_STATS
struct SNeed { bool Black; SNeed* Parent; SNeed* Left; SNeed* Right; long Kind; long Number; };
extern "C" SNeed* __cdecl NextNeed(SNeed* at) { return at->Right; }           // 0x004292C0: here the entries hang in a row
struct SDef { void** Slots; long Refs; char Pad[0x54]; SNeed* Header; unsigned long Count; };   // CQuestCardDef: Prerequisites +0x5C
static int g_deleted; static void __fastcall Delete(SDef* self, int) { ++g_deleted; NEED(self->Refs == 0); }
static void* g_defSlots[2] = { (void*)Unexpected, (void*)Delete };
struct SPart { void* Slots; SHero* Thing; };                                  // CTCBase: ParentThing +4
static SNeed g_head, g_need[3]; static SDef g_def = { g_defSlots, 1, {0}, &g_head, 0 };
static void Needs(int count, long k0, long v0, long k1 = 0, long v1 = 0, long k2 = 0, long v2 = 0)
{
    long k[3] = { k0, k1, k2 }, v[3] = { v0, v1, v2 }; g_head.Left = count ? &g_need[0] : &g_head; g_def.Count = count;
    for (int i = 0; i < 3; ++i) { g_need[i].Kind = k[i]; g_need[i].Number = v[i]; g_need[i].Right = i + 1 < count ? &g_need[i + 1] : &g_head; }
}
extern "C" SWide** __fastcall WideSumText(SWide** result, SWide* const* a, const wchar_t* b) { ++g_wlive; *result = W(Of(a), Narrow(b)); return result; }   // 0x0099BF30
extern "C" SWide** __fastcall Row(SPart* self, int, SWide** result, SDef* def);
static bool Is(const char* want)
{
    static SPart part = { 0, &g_hero }; SWide* got = 0; g_live = g_wlive = g_deleted = 0; g_def.Refs = 3;
    bool good = Row(&part, 0, &got, &g_def) == &got && g_live == 0 && g_wlive == 1 && g_def.Refs == 2 && g_deleted == 0;
    if (strcmp(Of(&got), want) != 0) printf("got %s\nnot %s\n", Of(&got), want);
    return good && strcmp(Of(&got), want) == 0;
}
int main()
{
    static SStats stats, other; stats.Renown = 57; other.Renown = 99; static SRow rows[3] = { { 3, &other }, { 4, &stats }, { 9, &other } };
    g_hero.First = rows; g_hero.Last = g_hero.End = rows + 3; g_has = true;
    Needs(0, 0, 0);             NEED(Is(""));
    Needs(1, 3, 9);             NEED(Is("<TEXT_GUI_MENU_PREREQUISITES>:"));
    Needs(1, 0, 120);           NEED(Is("<TEXT_GUI_MENU_PREREQUISITES>:<TEXT_GUI_MENU_RENOWN>:120(57)\n\n"));
    Needs(3, 0, 10, 2, 20, 0, 30); NEED(Is("<TEXT_GUI_MENU_PREREQUISITES>:<TEXT_GUI_MENU_RENOWN>:10(57)\n\n<TEXT_GUI_MENU_RENOWN>:30(57)\n\n"));
    Needs(1, 0, 120); g_has = false; NEED(Is("<TEXT_GUI_MENU_PREREQUISITES>:<TEXT_GUI_MENU_RENOWN>:120"));
    g_has = true; rows[1].Part = 0;  NEED(Is("<TEXT_GUI_MENU_PREREQUISITES>:<TEXT_GUI_MENU_RENOWN>:120"));
    static SPart part = { 0, &g_hero }; SWide* got = 0; Needs(0, 0, 0); g_def.Refs = 1; g_deleted = 0;
    Row(&part, 0, &got, &g_def); NEED(g_deleted == 1 && g_def.Refs == 0);                          // the last handle deletes the def
    return Done("005be62c_TEST PASS");
}
