// Behaviour test for 0x00757B30: CTCWound::AddWound(location) -- a wound of the creature definition for the place: one that is there starts again, a new one goes to the front, 15 at the most
// Lists of 0 to 17 wounds; no wound for the place, a new one, and each one that is there already.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CCreatureDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the creature's definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

extern "C" void __fastcall Function(void* self, void* edx, long location);
#pragma comment(linker, "/alternatename:@Function@12=?AddWound@CTCWound@@QAEXW4EBodyLocation@@@Z")
struct Entry { long Words[10]; }; struct Wound { Entry Desc; unsigned long Duration; long Decals[4]; long MorphIndex; bool Dead, HadUpdate; }; struct Node { Node* Next; Node* Prev; Wound Value; };
static char g_self[0x20], g_thing[0x80], g_morphs[4]; static Node g_head; static Entry g_entries[20];
static void Clear() { while (g_head.Next != &g_head) { Node* n = g_head.Next; g_head.Next = n->Next; free(n); } g_head.Prev = &g_head; }
static Node* Append(const Entry& e, unsigned long duration, long index) { Node* n = (Node*)malloc(sizeof(Node)); memset(n, 0x33, sizeof *n); n->Value.Desc = e; n->Value.Duration = duration; n->Value.MorphIndex = index; n->Next = &g_head; n->Prev = g_head.Prev; g_head.Prev->Next = n; g_head.Prev = n; return n; }
static int Count() { int n = 0; for (Node* p = g_head.Next; p != &g_head; p = p->Next) { ++n; CHECK(p->Next->Prev == p && p->Prev->Next == p); } return n; }
static void Start(int count) { SetLookup(true, count); At<void*>(g_def[0], 0x28) = g_morphs; At<void*>(g_self, 4) = g_thing; At<void*>(g_thing, 0x70) = g_base[0]; At<void*>(g_self, 0x10) = &g_head; if (!g_head.Next) g_head.Next = g_head.Prev = &g_head; for (int i = 0; i < 20; ++i) for (int k = 0; k < 10; ++k) g_entries[i].Words[k] = 10 + (k == i % 10 ? i + 1 : 0); }
static bool Fresh(const Wound& w, const Entry& e, unsigned long duration, long index) { return !memcmp(&w.Desc, &e, sizeof e) && w.Duration == duration && w.MorphIndex == index && !w.Decals[0] && !w.Decals[1] && !w.Decals[2] && !w.Decals[3] && !w.Dead && !w.HadUpdate; }

static char g_world[4]; static unsigned long g_seed; static const Entry* g_pick;
extern "C" void* __fastcall PeekWorld(const void* self) { CHECK(self == g_self); return g_world; }
extern "C" unsigned long* __fastcall GetSeed(const void* world) { CHECK(world == g_world); return &g_seed; }
extern "C" long __fastcall GetFrame() { Log("frame"); return 777; }
extern "C" const Entry* __fastcall GetWound(const void* morphs, void*, long location, unsigned long* seed, long* index) { CHECK(morphs == g_morphs && location == 3 && seed == &g_seed && *index == -1); *index = 42; Log("wound"); return g_pick; }
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=@GetSeed@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?GetPRandomWoundForLocation@CWoundMorphs@@QBEPBVCEntry@1@W4EBodyLocation@@AAKAAJ@Z=@GetWound@20")
int main()
{
    for (int n = 0; n <= 17; ++n) for (int pick = -1; pick <= n; ++pick) for (int count = 0; count < 2; ++count) {
        Start(count); Clear(); int i; Node* nodes[20]; for (i = 0; i < n; ++i) nodes[i] = Append(g_entries[i], 100 + i, i); g_pick = pick < 0 ? 0 : &g_entries[pick]; At<long>(g_self, 0xC) = 1;
        Function(g_self, 0, 3); char want[60]; sprintf(want, "wound %s%s", pick < 0 ? "" : "frame ", count ? "" : "def-gone "); EXPECT(want); LOOKED(1, count); CHECK(At<long>(g_self, 0xC) == (pick < 0 ? 1 : 777));
        bool adds = pick == n; int now = Count(); CHECK(now == (adds ? (n + 1 > 15 ? 15 : n + 1) : n)); Node* p = g_head.Next; if (adds) { CHECK(Fresh(p->Value, g_entries[n], 0, 42)); p = p->Next; }
        for (i = 0; i < now - (adds ? 1 : 0); ++i, p = p->Next) CHECK(p == nodes[i] && p->Value.Duration == (i == pick ? 0ul : 100ul + i) && p->Value.MorphIndex == i);
    }
    Clear();
    printf(g_fails ? "00757b30_TEST FAIL\n" : "00757b30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
