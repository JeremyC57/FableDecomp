// Links the row's object: CQ_FireHeartScript::Init(). The quest's region is told to the game, every flag, counter and list of the quest gets its first value: the numbers of the script definition (the first number of suns by the hero's morality,
// below 0.5 the evil one), lists of that many empty entries, the flag OPENCAGE off. The game interface, the things, the strings and the
// thread's end question are the test's: every call is written down as text and answered by chance, the thread ends at each question in turn. The same story told by the test (Told) must give the same text, and no string or thing may be
// left over.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Text { const char* Chars; };                                                    // a CCharString
struct Info { long Refs; void (__fastcall* Gone)(void*); void* Object; bool Shared, Deleted; };  // the count block of a thing's object
struct Thing { const void* Table; struct Body* Object; Info* Count; };                 // a CScriptThing
struct Body { void* const* Table; Body* Self; Info* None; float Pos[3]; };              // the object behind it; its own Self makes both answer the same way
struct Things { Thing *first, *last, *end; };
enum { BODIES = 24, INFOS = 512, LOG = 60000 };
static Body g_bodies[BODIES]; static Info g_infos[INFOS]; static int g_info = 0, g_gone_things = 0, g_texts = 0, g_ends = 0, g_end_at = 0, g_log = 0, g_found[8], g_word = 0; static char g_logs[2][LOG], *g_out = g_logs[0], g_words[256][200]; static bool g_model = false; static unsigned long g_random = 1;
static void Say(const char* form, ...) { if (g_log > LOG - 600) { CHECK(!"log too long"); return; } va_list v; va_start(v, form); g_log += std::vsprintf(g_out + g_log, form, v); va_end(v); g_out[g_log++] = '\n'; g_out[g_log] = 0; }
static int Any(int n) { g_random = g_random * 1103515245 + 12345; return (int)((g_random >> 16) % (unsigned)n); }
static long Reply(const char* name);                                                    // the test's answers, the same ones in both tellings
static bool End() { return ++g_ends >= g_end_at; }                                      // IsActiveThreadTerminating: from the wanted question on
static int g_me = 0; static float* g_vector = 0;                                       // for Reply: the thing asked, the place to fill
static int Id(const Thing* t) { return t->Object ? (int)(t->Object->Self - g_bodies) : -1; }
static void __fastcall BodyGone(void* object) { CHECK(object >= g_bodies && object < g_bodies + BODIES); ++g_gone_things; }
static void Make(Thing* to, int id);
static void Drop(const Thing* t) { Info* c = t->Count; if (c) { CHECK(!c->Deleted && c->Refs > 0); if (--c->Refs == 0) { c->Gone(c->Object); c->Deleted = true; } } }
static void DropText(const Text* t) { CHECK(t->Chars != 0); --g_texts; }
static void PutText(Text* to, const char* chars) { if (chars < g_words[0] || chars >= g_words[256]) to->Chars = chars; else { char* w = g_words[g_word++ % 256]; std::strcpy(w, chars); to->Chars = w; } ++g_texts; }
static const char* Join(const char* a, const char* b) { char* w = g_words[g_word++ % 256]; CHECK(std::strlen(a) + std::strlen(b) < 200); std::strcpy(w, a); std::strcat(w, b); return w; }
static void PutThings(Things* to, int n);
static void* const* ThingTable();
static void Make(Thing* to, int id)
{
    to->Table = ThingTable(); to->Object = id < 0 ? 0 : &g_bodies[id]; to->Count = 0; if (id < 0) return; CHECK(g_info < INFOS); Info* c = &g_infos[g_info++ % INFOS]; c->Shared = !g_model && g_info % 3 == 0; c->Refs = 1 + c->Shared; c->Gone = BodyGone; c->Object = to->Object; c->Deleted = false; to->Count = c;
}
struct Game { void* const* Table; }; extern Game g_game;
static void AddQuestRegion(const char* a0, const char* a1) { Say("AddQuestRegion(%s, %s)", a0, a1); (void)Reply("AddQuestRegion"); }
static void __fastcall sAddQuestRegion(void* self, int, const Text* a0, const Text* a1) { CHECK(self == &g_game); AddQuestRegion(a0->Chars, a1->Chars); }
static const char* GetActiveQuestName() { Say("GetActiveQuestName()"); return (const char*)Reply("GetActiveQuestName"); }
static Text* __fastcall sGetActiveQuestName(void* self, int, Text* to) { CHECK(self == &g_game); PutText(to, GetActiveQuestName()); return to; }
static float GetHeroMorality() { Say("GetHeroMorality()"); return Reply("GetHeroMorality") / 4.0f; }
static float __fastcall sGetHeroMorality(void* self, int) { CHECK(self == &g_game); float r = GetHeroMorality(); return r; }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); std::exit(1); }
static void* g_thing_table[79];
static void* g_game_table[900];
Game g_game = { g_game_table }; static void* const* ThingTable() { return g_thing_table; }
static Thing* __fastcall EndThing(Thing* self, int, unsigned int flags) { CHECK(flags == 0); Drop(self); self->Object = 0; self->Count = 0; return self; }
static void More();
static void Tables() { int i; for (i = 0; i < 79; ++i) g_thing_table[i] = (void*)Wrong; g_thing_table[0] = (void*)EndThing; for (i = 0; i < 900; ++i) g_game_table[i] = (void*)Wrong; g_game_table[157] = (void*)sGetHeroMorality; g_game_table[271] = (void*)sAddQuestRegion; g_game_table[655] = (void*)sGetActiveQuestName; for (i = 0; i < BODIES; ++i) { g_bodies[i].Table = g_thing_table; g_bodies[i].Self = &g_bodies[i]; g_bodies[i].Pos[0] = (float)i; g_bodies[i].Pos[1] = i * 2.0f; g_bodies[i].Pos[2] = i + 0.5f; } More(); }
static void PutThings(Things* to, int n) { int i; CHECK(to->first == 0 && n <= 8); if (n) { to->first = (Thing*)malloc(n * sizeof(Thing)); to->last = to->end = to->first + n; for (i = 0; i < n; ++i) Make(&to->first[i], g_found[i]); } }
static void Begin(bool model, int end_at, unsigned long seed) {  g_model = model; g_out = g_logs[model]; g_out[0] = 0; g_log = g_ends = g_info = g_gone_things = g_texts = 0; g_end_at = end_at; g_random = seed; }
static void Same() { int i, gone = 0; CHECK(g_texts == 0); for (i = 0; i < g_info; ++i) { CHECK(g_infos[i].Shared ? g_infos[i].Refs == 1 && !g_infos[i].Deleted : g_infos[i].Refs == 0 && g_infos[i].Deleted); gone += g_infos[i].Deleted; } CHECK(gone == g_gone_things); }   // after the row: nothing is left alive
static void Compare() { CHECK(std::strcmp(g_logs[0], g_logs[1]) == 0); static bool told = false; if (!told && std::strcmp(g_logs[0], g_logs[1])) { told = true; std::printf("--- row\n%.900s\n--- test\n%.900s\n", g_logs[0], g_logs[1]); } }
extern "C" bool __fastcall ThreadEnds(void*, int) { return End(); }
extern "C" Text* __fastcall TextMake(Text* self, int, const char* chars, long length) { CHECK(length == -1); PutText(self, chars); return self; }
extern "C" Text* __fastcall TextCopy(Text* self, int, const Text* other) { PutText(self, other->Chars); return self; }
extern "C" void __fastcall TextGone(Text* self, int) { DropText(self); }
extern "C" const Text* __fastcall TextSet(Text* self, int, const Text* other) { DropText(self); PutText(self, other->Chars); return self; }
extern "C" void __fastcall ThingGone(Thing* self, int) { Drop(self); self->Object = 0; self->Count = 0; }
extern "C" Thing* __fastcall ThingEmpty(Thing* self, int) { Make(self, -1); return self; }
extern "C" unsigned char* ScriptDef = 0;
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@ThreadEnds@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@TextCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@TextSet@12")
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=@ThingGone@8")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@XZ=@ThingEmpty@8")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_ScriptDef")
#define IS(s) (std::strcmp(name, s) == 0)
static struct { unsigned long a[16]; Game* TheGame; unsigned char Bytes[0x200]; } g_script; static unsigned char g_def[0x1000]; static float g_morality = 0;
static unsigned char* At(int offset) { return (unsigned char*)&g_script + offset; } static int Off(const void* p) { return (int)((const unsigned char*)p - (const unsigned char*)&g_script); }
static void More() { }
struct Node { unsigned long a[4]; Text Key; bool Value; }; static Node g_head, g_node;
extern "C" Node* __fastcall Find(void* self, int, const Text* key) { Say("flag %x %s", Off(self), key->Chars); return &g_head; }
extern "C" Node** __fastcall Insert(void* self, int, Node** to, Node* at, const Text* value) { CHECK(at == &g_head && std::strcmp(value->Chars, "OPENCAGE") == 0 && *(const bool*)(value + 1) == false && Off(self) == 0x4C); g_node.Value = true; *to = &g_node; return to; }
extern "C" void __fastcall ResizeFlags(void* self, int, unsigned int n, const bool* value) { Say("flags %x %u %d", Off(self), n, *value); }
extern "C" void __fastcall ResizeThings(void* self, int, unsigned int n, const Thing* value) { CHECK(value->Object == 0); Say("things %x %u", Off(self), n); }
struct Handle { unsigned long a[4]; }; extern "C" void __fastcall ResizeHandles(void* self, int, unsigned int n, const Handle* value) { CHECK(value->a[0] == 0x1234); Say("handles %x %u", Off(self), n); } extern "C" Handle* __fastcall HandleMake(Handle* self, int) { self->a[0] = 0x1234; ++g_texts; return self; } extern "C" void __fastcall HandleGone(Handle* self, int) { CHECK(self->a[0] == 0x1234); --g_texts; }
extern "C" void* __fastcall Patterns(void* self, int, const void* from) { Say("patterns %x %x", Off(self), (int)((const unsigned char*)from - g_def)); return self; }
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@_N@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@_N@std@@@2@ABVCCharString@@@Z=@Find@12")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@_N@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@_N@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@_N@2@@Z=@Insert@20")
extern "C" bool __fastcall BlockLess(const char* self, int, const char* other) { return std::strcmp(self, other) < 0; }   // CBasicString<char>::operator<
#pragma comment(linker, "/alternatename:??M?$CBasicString@D@@QBE_NABV0@@Z=@BlockLess@12")
#pragma comment(linker, "/alternatename:?resize@?$vector@_NV?$allocator@_N@std@@@std@@QAEXIAB_N@Z=@ResizeFlags@16")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXIABVCScriptThing@@@Z=@ResizeThings@16")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@QAEXIABVCScriptGameResourceObjectScriptedThingBase@@@Z=@ResizeHandles@16")
#pragma comment(linker, "/alternatename:??0CScriptGameResourceObjectScriptedThingBase@@QAE@XZ=@HandleMake@8")
#pragma comment(linker, "/alternatename:??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ=@HandleGone@8")
#pragma comment(linker, "/alternatename:??4?$vector@VCFireHeartPatternDef@@V?$allocator@VCFireHeartPatternDef@@@std@@@std@@QAEAAV01@ABV01@@Z=@Patterns@12")
extern "C" void __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?Init@CQ_FireHeartScript@NScript@@UAEXXZ")
static long Reply(const char* name) { if (IS("GetActiveQuestName")) return (long)"QUEST"; if (IS("GetHeroMorality")) return (long)(g_morality * 4); return 0; }
static unsigned char g_want[0x240]; static void Byte(int offset, int value) { g_want[offset] = (unsigned char)value; } static void Long(int offset, long value) { std::memcpy(g_want + offset, &value, 4); } static long Def(int offset) { return *(long*)(g_def + offset); }
static void Told()
{
    static const int off[10] = { 0x48, 0x49, 0x4A, 0x8C, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99 }; int i; std::memset(g_want, 0x5A, sizeof(g_want)); AddQuestRegion(GetActiveQuestName(), "DemonDoor_LookoutPoint"); for (i = 0; i < 10; ++i) Byte(off[i], 0); CHECK(std::strcmp(((Text*)At(0xB4))->Chars, "sun") == 0 && std::strcmp(((Text*)At(0xB8))->Chars, "moon") == 0); std::memcpy(g_want + 0xB4, At(0xB4), 8); GetHeroMorality(); if (End()) return;
    Long(0x6C, Def(g_morality < 0.5f ? 0xC24 : 0xC28)); Say("patterns 134 c2c"); Long(0xA4, Def(0xC10)); Long(0x70, Def(0xC20)); Long(0x74, Def(0xC1C)); Long(0x7C, Def(0xC14)); Long(0x80, 0); Long(0x88, 0); Say("flag 4c OPENCAGE"); Long(0x64, 0); Long(0x68, 0); Long(0x78, Def(0xC18)); Long(0x84, Def(0xC48));
    Say("flags bc %ld 0", Def(0xC14)); Say("flags c8 %ld 0", Def(0xC18)); Say("flags d4 %ld 0", Def(0xC18)); Say("flags e0 %ld 0", Def(0xC18)); Say("flags ec %ld 0", Def(0xC48)); Say("things 104 %ld", Def(0xC18)); Say("things 110 %ld", Def(0xC48)); Say("flags f8 5 0"); Long(0x140, 0); Long(0x144, 0); Say("handles 148 5");
    Long(0x184, 0); Long(0x198, Def(0xC50)); Long(0x19C, Def(0xC54)); Byte(0x1A0, 0); Byte(0x1A1, 0); Byte(0x1A2, 1); Byte(0x1A3, 1); Long(0x9C, 0); Long(0xA0, 0);
}
static void Real() { int i; for (i = 0; i < 0x1000; i += 4) *(long*)(g_def + i) = i * 3; *(const char**)(g_def + 0xC04) = "sun"; *(const char**)(g_def + 0xC08) = "moon"; ScriptDef = g_def; std::memset(&g_script, 0x5A, sizeof(g_script)); g_script.TheGame = &g_game; ((Text*)At(0xB4))->Chars = ((Text*)At(0xB8))->Chars = ""; g_texts += 2; *(Node**)At(0x4C) = &g_head; Row(&g_script, 0); CHECK(!g_node.Value); *(long*)At(0x4C) = 0x5A5A5A5A; g_texts -= 2; }
int main() { int i, end_at; Tables(); for (i = 0; i < 8; ++i) for (end_at = 1; end_at < 3; ++end_at) { g_morality = i * 0.25f - 0.75f; Begin(false, end_at, 1); Real(); Same(); Begin(true, end_at, 1); Told(); Compare(); Game* game = &g_game; std::memcpy(g_want + 0x40, &game, 4); for (int k = 0; k < 0x240; ++k) CHECK(*At(k) == g_want[k]); } if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00d347b0_TEST PASS\n");
    return 0; }
