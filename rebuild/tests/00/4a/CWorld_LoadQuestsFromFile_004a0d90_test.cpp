// Behaviour test for 0x004A0D90 CWorld::LoadQuestsFromFile, linked with the row's object, on a text with all its forms: AddQuest puts the name among the registered quests (+0xb8), an active one also among the initial quests
// (+0xac), and tells the quest manager; AddTestQuest appends a record of seven values (+0xc4). Every string and the buffer are given back.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static bool g_testing = false; static char g_heap[1 << 19]; static unsigned int g_heapAt = 0; static int g_blocks = 0;            // memory without reuse: each block is given back once, and what is given back is spoiled
extern "C" void* __cdecl malloc(unsigned int n) { char* p = g_heap + g_heapAt + 16; g_heapAt += (n + 31) & ~15; if (g_heapAt > sizeof g_heap) exit(4); Put(p, -4, (long)n + 1); if (g_testing) { memset(p, 0x5a, n); ++g_blocks; } return p; }
extern "C" void __cdecl free(void* block) { char* p = (char*)block; if (!p || !g_testing) return; if (p < g_heap || p >= g_heap + g_heapAt || !AT(long, p, -4)) { Word("free?; "); return; } memset(p, 0x5b, AT(long, p, -4) - 1); Put(p, -4, 0L); --g_blocks; }
struct SBody { const char* Text; };                                                                          // a string points to what holds its characters
static SBody g_bodies[400]; static int g_bodyCount, g_alive; static char g_texts[8000]; static int g_textAt; static const char* g_at; static void* g_parser; static char g_world[0x100], g_file[4], g_quests[4]; static const char* g_source;
extern "C" { void* g_questManager = g_quests; char g_null[4] = ""; }
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_g_questManager")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_null")
static SBody* Body(const char* text, int n) { if (!n) return 0; SBody* b = g_bodies + g_bodyCount++; b->Text = g_texts + g_textAt; memcpy(g_texts + g_textAt, text, n); g_texts[g_textAt + n] = 0; g_textAt += n + 1; if (g_bodyCount > 390 || g_textAt > 7900) exit(5); return b; }
static const char* Text(SBody* const* s) { return *s ? (*s)->Text : ""; }
extern "C" void* __fastcall MakeText(SBody** self, int, const char* text, long n) { if (n != -1) Word("text?; "); *self = Body(text, strlen(text)); ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
extern "C" void* __fastcall MakeEmpty(SBody** self) { *self = 0; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@MakeEmpty@4")
extern "C" void* __fastcall CopyText(SBody** self, int, SBody* const* from) { *self = *from; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
extern "C" void* __fastcall Assign(SBody** self, int, SBody* const* from) { *self = *from; return self; }
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@Assign@12")
static SBody g_gone = { "gone" };
extern "C" void __fastcall DropText(SBody** self) { *self = &g_gone; --g_alive; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
struct SParser { long Table; long Pad[2]; SBody* Strings[2]; void** Comments; };
extern "C" void* __fastcall MakeParser(SParser* self, int, const char* text, void* error, SBody* const* name, long n)
{
    Word(!error && !*name && !n && strlen(text) == strlen(g_source) ? "" : "parser?; "); g_parser = self; g_at = text; self->Strings[0] = self->Strings[1] = 0; g_alive += 2; self->Comments = (void**)malloc(12); self->Comments[0] = self->Comments[1] = self->Comments; return self;
}
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@PBDP6IXABVCCharString@@@Z1J@Z=@MakeParser@24")
extern "C" void __fastcall DropBase(void* self) { Word(self == g_parser ? "end; " : "end?; "); }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@DropBase@4")
static void Space() { while (*g_at == ' ' || *g_at == '\n') ++g_at; }
extern "C" bool __fastcall NextItemExists(void* self) { if (self != g_parser) Word("next?; "); const char* p = g_at; while (*p == ' ' || *p == '\n') ++p; return *p != 0; }
#pragma comment(linker, "/alternatename:?NextItemExists@CStringParser@@QAE_NXZ=@NextItemExists@4")
extern "C" long __fastcall SkipSpace(void* self) { if (self != g_parser) Word("space?; "); Space(); return 0; }
#pragma comment(linker, "/alternatename:?SkipWhitespace@CStringParser@@QAEJXZ=@SkipSpace@4")
extern "C" bool __fastcall SkipIfIs(void* self, int, SBody* const* text) { if (self != g_parser) Word("skip?; "); if (strncmp(g_at, Text(text), strlen(Text(text)))) { Word("not "); Word(Text(text)); Word("; "); return false; } g_at += strlen(Text(text)); return true; }
#pragma comment(linker, "/alternatename:?SkipPastNextItemIfIs@CStringParser@@QAE_NABVCCharString@@@Z=@SkipIfIs@12")
extern "C" bool __fastcall SkipPast(void* self, int, SBody* const* text) { if (self != g_parser) Word("past?; "); const char* p = strstr(g_at, Text(text)); g_at = p ? p + strlen(Text(text)) : g_at + strlen(g_at); return p != 0; }
#pragma comment(linker, "/alternatename:?SkipPastString@CStringParser@@QAE_NABVCCharString@@@Z=@SkipPast@12")
extern "C" void* __fastcall ReadUntil(void* self, int, SBody** result, SBody* const* text) { if (self != g_parser) Word("read?; "); const char* p = strstr(g_at, Text(text)); if (!p) p = g_at + strlen(g_at); *result = Body(g_at, p - g_at); ++g_alive; g_at = p; return result; }
#pragma comment(linker, "/alternatename:?ReadAsStringUntilString@CStringParser@@QAE?AVCCharString@@ABV2@@Z=@ReadUntil@16")
extern "C" long __fastcall ReadInteger(void* self) { if (self != g_parser) Word("integer?; "); Space(); return strtol(g_at, (char**)&g_at, 10); }
#pragma comment(linker, "/alternatename:?ReadAsInteger@CStringParser@@QAEJXZ=@ReadInteger@4")
extern "C" int __cdecl CompareAnyCase(const char* a, const char* b) { for (;; ++a, ++b) { int x = *a >= 'a' && *a <= 'z' ? *a - 32 : *a, y = *b >= 'a' && *b <= 'z' ? *b - 32 : *b; if (x != y || !x) return x - y; } }
#pragma comment(linker, "/alternatename:__stricmp=_CompareAnyCase")
extern "C" void __fastcall Register(void* manager, int, SBody* const* name) { Word(manager == g_quests ? "register " : "register? "); Word(Text(name)); Word("; "); }
#pragma comment(linker, "/alternatename:?RegisterQuest@CQuestManager@@QAEXABVCCharString@@@Z=@Register@12")
extern "C" void __fastcall Clear(void* world) { Word(world == g_world ? "clear; " : "clear?; "); }
#pragma comment(linker, "/alternatename:?ClearRegisteredQuests@CWorld@@QAEXXZ=@Clear@4")
static long __fastcall Length(void* file) { Word(file == g_file ? "" : "file?; "); return g_source ? strlen(g_source) : 0; }
static long __fastcall Read(void* file, int, char* to, long n, long flags) { Word(file == g_file && !flags && n == (long)strlen(g_source) + 1 ? "read; " : "read?; "); for (long i = 0; i < n; ++i) if (to[i]) Word("buffer?; "); memcpy(to, g_source, n - 1); to[n - 1] = '#'; return 0; }
extern "C" void __fastcall Load(void* world, int, void* file, bool clear);
#pragma comment(linker, "/alternatename:@Load@16=?LoadQuestsFromFile@CWorld@@QAEXAAVCAFile@@_N@Z")
static bool Names(int at, const char* want) { char got[200] = ""; SBody** end = AT(SBody**, g_world, at + 4); for (SBody** s = AT(SBody**, g_world, at); s != end; ++s) { strcat(got, Text(s)); strcat(got, " "); } Word("["); Word(got); Word("]"); return !strcmp(got, want); }
struct STest { SBody* Quest; SBody* Place; long Colour; SBody* Name; SBody* First; SBody* Second; SBody* Card; };

int main()
{
    static void* table[0x10]; for (int t = 0; t < 0x10; ++t) table[t] = (void*)UnusedSlot; table[0x24 / 4] = (void*)Length; table[0xc / 4] = (void*)Read; Put(g_file, 0, (void*)table); g_testing = true;
    memset(g_world, 0x5a, sizeof g_world); Dirty(); Load(g_world, 0, g_file, true); CHECK(strcmp(g_words, "clear; ") == 0 && !g_blocks); g_words[0] = 0; Dirty(); Load(g_world, 0, g_file, false); CHECK(!g_words[0] && !g_blocks);
    g_source = "AddQuest(\"One\", TRUE);\nAddQuest(\"Two\",  FALSE);\nAddQuest(\"Three\", true); // rest;\nSetQuest(\"No\", TRUE);(;AddQuest2(\"No\", TRUE);\n"
        "AddTestQuest(\"T1\", \"H1\", 7, \"N1\", \"I1\", \"O1\", \"C1\");\nAddTestQuest(\"T2\", \"\", -12, \"N2\", \"I2\", \"O2\", \"C2\");\nAddQuest(\"Four\", TRUEX);\nAddTestQuest(\"T3\", \"H3\", 900, \"N3\", \"I3\", \"O3\", \"C3\") ;";
    for (int room = 0; room < 2; ++room) {
        int at; for (at = 0xac; at < 0xd0; at += 12) { char* v = room ? (char*)malloc(200) : 0; Put(g_world, at, (void*)v); Put(g_world, at + 4, (void*)v); Put(g_world, at + 8, (void*)(v ? v + 196 : v)); }
        g_blocks = room ? 3 : 0; g_alive = 0; g_bodyCount = g_textAt = 0; g_words[0] = 0; Dirty(); Load(g_world, 0, g_file, room == 0);
        CHECK(strcmp(g_words, room ? "read; register One; register Two; register Three; register Four; end; " : "clear; read; register One; register Two; register Three; register Four; end; ") == 0);
        CHECK(Names(0xb8, "One Two Three Four ") && Names(0xac, "One Three ") && g_blocks == 3 && g_alive == 6 + 18);                       // three vectors; the strings they keep
        STest* t = AT(STest*, g_world, 0xc4); CHECK(AT(STest*, g_world, 0xc8) == t + 3);
        for (int i = 0; i < 3; ++i) { char want[80], got[200]; static const long colours[3] = { 7, -12, 900 }; sprintf(want, "T%d %s%d N%d I%d O%d C%d", i + 1, "H", i + 1, i + 1, i + 1, i + 1, i + 1); if (i == 1) strcpy(want, "T2  N2 I2 O2 C2"); sprintf(got, "%s %s %s %s %s %s", Text(&t[i].Quest), Text(&t[i].Place), Text(&t[i].Name), Text(&t[i].First), Text(&t[i].Second), Text(&t[i].Card)); CHECK(!strcmp(got, want) && t[i].Colour == colours[i]); }
    }
    puts("004a0d90_TEST PASS");
    return 0;
}
