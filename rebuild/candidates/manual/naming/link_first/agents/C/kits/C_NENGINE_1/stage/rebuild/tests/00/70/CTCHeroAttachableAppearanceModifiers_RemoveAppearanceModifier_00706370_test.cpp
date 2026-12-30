// Behaviour test for 0x00706370: CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifier
// Every entry of the definition leaves the list of its type, neighbours too; an index that is no thing or has no appearance definition only stamps the frame. With and without other holders of the definitions.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x20000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };
struct Text { const char* Chars; };
struct Thing_ { void** Table; long Refs; char Rest[0x14]; void* Manager; int Index; }; struct Def { void** Table; long Refs; char A[0x38]; long Covers; char B[0xC]; long Type; int Index; };
struct Entry { long DefIndex; bool Flag; }; static char g_self[0x50]; static Entry g_entries[3][8]; static Vec g_lists[3]; static int g_manager[2], g_world[0x40], g_strings;
static Thing_ g_things[6]; static Def g_defs[6]; static void* g_thingTable[32]; static void* g_defTable[8]; static long g_info[6][2]; static bool g_plain[6];
extern "C" void* __fastcall Manager(void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void* __fastcall World(void* self) { CHECK(self == g_self); return g_world; }
extern "C" long __cdecl Frame() { return 0x123456; }
extern "C" Thing_** __fastcall GetThingDef(void* manager, void*, Thing_** result, long index) { CHECK(manager == g_manager && index > 0); int k = index - 100; if (k < 0 || k > 5) *result = 0; else { *result = &g_things[k]; ++g_things[k].Refs; } return result; }
extern "C" Def** __fastcall GetDefinition(void* manager, void*, Def** result, long index) { CHECK(manager == g_manager + 1 && index >= 200 && index < 206); *result = &g_defs[index - 200]; ++(*result)->Refs; return result; }
extern "C" Text* __fastcall MakeString(Text* self, void*, const char* text, long length) { CHECK(length == -1); self->Chars = text; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text* self) { CHECK(self->Chars != 0); self->Chars = 0; --g_strings; }
static long* __fastcall GetInfo(Thing_* t, void*, const Text* name) { CHECK(!strcmp(name->Chars, "CAppearanceModifierDef")); return g_plain[t->Index] ? 0 : g_info[t->Index]; }
static void __fastcall GoneThing(Thing_* t) { char b[20]; sprintf(b, "thing%d-gone", t->Index); Log(b); }
static void __fastcall GoneDef(Def* d) { char b[20]; sprintf(b, "def%d-gone", d->Index); Log(b); }
static void Wrong() { ++g_fails; printf("wrong slot\n"); exit(1); }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@Manager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetThingDef@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=_Frame")
static void Setup(long refs)                                     // refs: what others hold of every definition; 0 = the row's handles are the last
{
    int i; for (i = 0; i < 32; ++i) g_thingTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong; g_thingTable[1] = (void*)GoneThing; g_thingTable[14] = (void*)GetInfo; g_defTable[1] = (void*)GoneDef;
    for (i = 0; i < 6; ++i) { g_things[i].Table = g_thingTable; g_things[i].Refs = refs; g_things[i].Manager = g_manager + 1; g_things[i].Index = i; g_defs[i].Table = g_defTable; g_defs[i].Refs = refs; g_defs[i].Index = i; g_defs[i].Type = 1; g_defs[i].Covers = 0; g_info[i][0] = 200 + i; g_info[i][1] = -1; g_plain[i] = false; }
    memset(g_self, 0x40, sizeof g_self); At<long>(g_self, 0x10) = 7; g_self[0x14] = 0x40; memset(g_entries, 0, sizeof g_entries); for (i = 0; i < 3; ++i) { g_lists[i].First = g_lists[i].Last = (char*)g_entries[i]; g_lists[i].End = (char*)(g_entries[i] + 8); } At<Vec>(g_self, 0x30).First = (char*)g_lists; At<Vec>(g_self, 0x30).Last = (char*)(g_lists + 3); Fresh();
}
static void Held(long refs) { for (int i = 0; i < 6; ++i) CHECK(g_things[i].Refs == refs && g_defs[i].Refs == refs); CHECK(g_strings == 0); }
static void Put(int list, const char* defs) { Entry* e = (Entry*)g_lists[list].First; for (; *defs; ++defs, ++e) { e->DefIndex = 100 + *defs - '0'; e->Flag = true; } g_lists[list].Last = (char*)e; }
static bool Is(int list, const char* defs) { Entry* e = (Entry*)g_lists[list].First; int n = (Entry*)g_lists[list].Last - e; if (n != (int)strlen(defs)) return false; for (int i = 0; i < n; ++i) if (e[i].DefIndex != 100 + defs[i] - '0' || *(unsigned char*)&e[i].Flag != 1) return false; return true; }

extern "C" void __fastcall Function(void* self, void*, long defIndex);
#pragma comment(linker, "/alternatename:@Function@12=?RemoveAppearanceModifier@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z")
extern "C" char* __fastcall Erase(Vec* self, void*, char* position) { CHECK(position >= self->First && position < self->Last); memmove(position, position + 8, self->Last - position - 8); self->Last -= 8; Log("erase"); return position; }
#pragma comment(linker, "/alternatename:?erase@?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@QAEPAVCModifierEntry@CTCHeroAttachableAppearanceModifiers@@PAV34@@Z=@Erase@12")
int main()
{
    static const char* const before[] = { "", "3", "33", "1323", "3113", "124" }; static const char* const after[] = { "", "", "", "12", "11", "124" }; static const char* const erased[] = { "", "erase ", "erase erase ", "erase erase ", "erase erase ", "" };
    for (int type = 0; type < 3; ++type) for (int k = 0; k < 6; ++k) for (long refs = 0; refs < 3; refs += 2) for (int kind = 0; kind < 4; ++kind) {
        Setup(refs); for (int i = 0; i < 3; ++i) Put(i, before[k]); g_defs[3].Type = type; g_plain[3] = kind == 1; char want[80] = ""; if (!kind) strcat(want, erased[k]); if (!refs && !kind) strcat(want, "def3-gone "); if (!refs && kind < 2) strcat(want, "thing3-gone ");
        Poison(); Function(g_self, 0, kind == 2 ? 0 : kind == 3 ? 150 : 103); EXPECT(want); Held(refs); for (int j = 0; j < 3; ++j) CHECK(Is(j, j == type && !kind ? after[k] : before[k])); CHECK(At<long>(g_self, 0x10) == 0x123456 && g_self[0x14] == (kind ? 0x40 : 0x41));
    }
    printf(g_fails ? "00706370_TEST FAIL\n" : "00706370_TEST PASS\n");
    return g_fails ? 1 : 0;
}
