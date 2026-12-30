// Behaviour test for 0x005B3D7A CTCInventoryClothing::SetThingAsWearingClothingSuit(CThing&, long), linked with the row's own object: all clothing comes
// off, then every part of the suit that the inventory holds goes on, then the graphics follow. The two def lookups run from the same object.
#pragma comment(linker, "/alternatename:@Row@16=?SetThingAsWearingClothingSuit@CTCInventoryClothing@@AAEXAAVCThing@@J@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringText@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@Has@12")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@FromIndex@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@SubFromIndex@16")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@Manager@8")
#pragma comment(linker, "/alternatename:?GetNumberOfItemsOfTypeInInventory@CTCInventoryBase@NInventory@@QBEJJ@Z=@Owned@12")
#pragma comment(linker, "/alternatename:?RemoveAllAppearanceModifiers@CTCHeroAttachableAppearanceModifiers@@QAEXW4EHeroAttachableAppearanceModifierType@@@Z=@TakeOff@12")
#pragma comment(linker, "/alternatename:?AddAppearanceModifierWithReplace@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z=@PutOn@12")
#pragma comment(linker, "/alternatename:?UploadChangesToGraphics@CTCHeroAttachableAppearanceModifiers@@QAEXXZ=@Upload@8")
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
struct SRow { long Type; void* Part; };
struct SHero { char Pad[0x20]; char Bits[0x24]; SRow* First; SRow* Last; SRow* End; };   // CThing: the parts it has +0x20, their map +0x44
struct SItem { bool Black; SItem* Parent; SItem* Left; SItem* Right; long Part; long Def; };
struct SDef { void** Slots; long Refs; char Pad[0x14]; void* Manager; char Pad20[8]; SItem* Header; unsigned long Count; };   // CDefClassBase: manager +0x1C; CHeroSuitDef: SuitParts +0x28
static SHero g_hero; static bool g_has; static int g_manager, g_look, g_self; static SDef g_thing, g_suit; static long g_subIndex; static int g_deleted;
static void Say(const char* what, long n) { char b[40]; sprintf(b, "%s%ld ", what, n); Log(b); }
extern "C" bool __fastcall Has(void* bits, int, unsigned int type) { NEED(bits == g_hero.Bits && type == 0x5e); return g_has; }              // 0x00410DE0
extern "C" void* __fastcall Manager(void* self, int) { NEED(self == &g_self); return &g_manager; }                                        // 0x006869D0
extern "C" SDef** __fastcall FromIndex(void* self, int, SDef** result, long index) { NEED(self == &g_manager); Say("def", index); ++g_thing.Refs; *result = &g_thing; return result; }
extern "C" SDef** __fastcall SubFromIndex(void* self, int, SDef** result, long index) { NEED(self == &g_manager); Say("sub", index); ++g_suit.Refs; *result = &g_suit; return result; }
static long* __fastcall SubDef(SDef* self, int, SText* const* type) { NEED(self == &g_thing && strcmp(Chars(*type), "CHeroSuitDef") == 0); return &g_subIndex; }   // slot 14
static void __fastcall Delete(SDef* self, int) { ++g_deleted; }
extern "C" long __fastcall Owned(void* self, int, long def) { NEED(self == &g_self); return def == 20 ? 1 : def == 40 ? 3 : def == 50 ? -1 : 0; }   // 0x005BDF08
extern "C" void __fastcall TakeOff(void* self, int, long kind) { NEED(self == &g_look); Say("off", kind); }                              // 0x00706640
extern "C" void __fastcall PutOn(void* self, int, long def) { NEED(self == &g_look); Say("on", def); }                                   // 0x00706950
extern "C" void __fastcall Upload(void* self, int) { NEED(self == &g_look); Log("show"); }                                               // 0x00707930
extern "C" void __fastcall Row(void* self, int, SHero* thing, long suit);
static void Hang(SItem& i, SItem* parent, SItem* left, SItem* right, long part, long def) { i.Black = true; i.Parent = parent; i.Left = left; i.Right = right; i.Part = part; i.Def = def; }
int main()
{
    static void* slots[20]; for (int i = 0; i < 20; ++i) slots[i] = (void*)Unexpected; slots[1] = (void*)Delete; slots[14] = (void*)SubDef;
    static int other; static SRow rows[3] = { { 3, &other }, { 0x5e, &g_look }, { 0x70, &other } }; g_hero.First = rows; g_hero.Last = g_hero.End = rows + 3;
    static SItem h, i[5]; Hang(h, &i[3], &i[0], &i[4], 0, 40); Hang(i[3], &h, &i[1], &i[4], 60, 40); Hang(i[1], &i[3], &i[0], &i[2], 20, 20); Hang(i[0], &i[1], 0, 0, 40, 10); Hang(i[2], &i[1], 0, 0, 20, 50); Hang(i[4], &i[3], 0, 0, 7, 20); h.Black = false;
    g_thing.Slots = g_suit.Slots = slots; g_thing.Refs = g_suit.Refs = 1; g_thing.Manager = &g_manager; g_suit.Header = &h; g_suit.Count = 5; g_subIndex = 321;
    g_has = true; Row(&g_self, 0, &g_hero, 77);
    Expect("off2 def77 sub321 on20 on40 on20 show", __LINE__); NEED(g_thing.Refs == 1 && g_suit.Refs == 1 && g_deleted == 0);
    h.Left = h.Right = &h; h.Parent = 0; g_suit.Count = 0; Row(&g_self, 0, &g_hero, 5);                  // a suit without parts
    Expect("off2 def5 sub321 show", __LINE__); NEED(g_thing.Refs == 1 && g_suit.Refs == 1 && g_deleted == 0);
    g_thing.Refs = g_suit.Refs = 0; Row(&g_self, 0, &g_hero, 5); g_log[0] = 0; NEED(g_deleted == 2 && g_thing.Refs == 0 && g_suit.Refs == 0);   // the last handles delete the defs
    g_has = false; Row(&g_self, 0, &g_hero, 77); Expect("", __LINE__);                                    // a thing without the component
    return Done("005b3d7a_TEST PASS");
}
