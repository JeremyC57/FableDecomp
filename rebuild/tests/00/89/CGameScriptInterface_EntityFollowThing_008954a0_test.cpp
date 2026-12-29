// Behaviour test for 0x008954A0: CGameScriptInterface::EntityFollowThing(follower, target, distance, keepUp) -- the follower gets the event that the expression EXPRESSION_FOLLOW was performed to it by the target
// Each of the two script things alive or not, a follower with and without entity events, distances, both values of keepUp, no such expression.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCEventBase@NEntityEvents@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCEventExpressionPerformedTo@NEntityEvents@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetLifeTime@CEventBase@NEntityEvents@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetLifeTime@CEventExpressionPerformedTo@NEntityEvents@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetType@CEventExpressionPerformedTo@NEntityEvents@@UBE?AW4EEventType@2@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsReadyToDie@CEventBase@NEntityEvents@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAdd@CEventBase@NEntityEvents@@UAEXABVCTCEntityEvents@@@Z=_Unused")
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }
struct Text { const char* Chars; unsigned long Length; }; static int g_strings; static void* g_manager[64];
static void NewText(Text** self, const char* text) { Text* t = new Text; t->Chars = _strdup(text); t->Length = strlen(text); *self = t; ++g_strings; }
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); NewText(self, text); return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); free((void*)(*self)->Chars); delete *self; *self = 0; --g_strings; }
extern "C" void* __fastcall GetGame() { return g_manager; }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetGame@0")

struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n) { memset(thing + 0x20, 0, 36); for (int i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n; }
static int g_pointers;
extern "C" void* __fastcall MakePointer(void** self) { self[0] = 0; self[1] = 0; ++g_pointers; return self; }
extern "C" void __fastcall FreePointer(void** self) { --g_pointers; }
extern "C" void __fastcall SetItem(void** self, void*, void* item) { self[1] = item; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreePointer@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")

static void* g_new; static unsigned int g_newSize;            // the last block, and its size
void* operator new(unsigned int size) { g_newSize = size; return g_new = malloc(size); }
void operator delete(void* block) { free(block); }
extern "C" void __fastcall Function(void* self, void* edx, void* follower, void* target, float distance, bool keepUp);
#pragma comment(linker, "/alternatename:@Function@24=?EntityFollowThing@CGameScriptInterface@@UBEXABVCScriptThing@@0M_N@Z")
static void* g_table[240]; static void* g_self[1] = { g_table }; static void* g_scriptTable[80]; static void* g_script[2][1] = { { g_scriptTable }, { g_scriptTable } }; static char g_thing[2][0xC0], g_component[4], g_other[4]; static bool g_alive[2], g_known; static void* g_defTable[4]; static long g_def[2]; static float g_distance; static bool g_keepUp;
static bool __fastcall IsAlive(void* s) { int i = s == g_script[1]; Log(i ? "target?" : "follower?"); return g_alive[i]; }
static void* __fastcall GetThing(void* s) { return g_thing[s == g_script[1]]; }
static void __fastcall Allow(void* self, void*, void* thing, unsigned char allowed) { CHECK(self == g_self && thing == g_script[0] && allowed == 1); Log("allow"); }
static void __fastcall DeleteDef(void* d) { CHECK(d == g_def); Log("def-gone"); }
extern "C" void** __fastcall FindDef(void* manager, void*, void** result, Text** name) { CHECK(manager == g_manager && !strcmp((*name)->Chars, "EXPRESSION_FOLLOW")); *result = g_known ? g_def : 0; if (g_known) ++g_def[1]; return result; }
extern "C" void __fastcall AddEvent(void* events, void*, char* e) { CHECK(events == g_component && e == g_new && g_newSize == 0x20 && At<long>(e, 4) == 0 && At<void*>(e, 0xC) == g_thing[1] && At<void*>(e, 0x10) == (g_known ? g_def : 0) && At<long>(e, 0x14) == 0 && At<long>(e, 0x18) == (long)g_distance && At<long>(e, 0x1C) == g_keepUp); Log("event"); ::operator delete(e); }
#pragma comment(linker, "/alternatename:?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z=@FindDef@16")
#pragma comment(linker, "/alternatename:?AddEvent@CTCEntityEvents@@QAEXPAVCEventBase@NEntityEvents@@@Z=@AddEvent@12")
int main()
{
    int i; for (i = 0; i < 240; ++i) g_table[i] = (void*)Wrong; g_table[235] = (void*)Allow; for (i = 0; i < 80; ++i) g_scriptTable[i] = (void*)Wrong; g_scriptTable[75] = (void*)IsAlive; g_scriptTable[11] = (void*)GetThing; g_defTable[0] = (void*)Wrong; g_defTable[1] = (void*)DeleteDef;
    for (int k = 0; k < 128; ++k) {
        g_alive[0] = (k & 1) != 0; g_alive[1] = (k & 2) != 0; bool has = (k & 4) != 0; g_known = (k & 8) != 0; g_keepUp = (k & 16) != 0; long others = k >> 5 & 1; g_distance = k & 64 ? 2.9f : -7.5f; g_def[0] = (long)g_defTable; g_def[1] = others; Part parts[3] = { { 0x40, g_other } }; int n = 1; if (has) { parts[n].Type = 0x42; parts[n++].Object = g_component; } parts[n].Type = 0x90; parts[n++].Object = 0; memset(g_thing, 0, sizeof g_thing); SetParts(g_thing[0], parts, n); g_pointers = 0;
        Function(g_self, 0, g_script[0], g_script[1], g_distance, g_keepUp); bool runs = g_alive[0] && g_alive[1]; bool sent = runs && has; char want[120]; sprintf(want, "follower? %s%s%s", g_alive[0] ? "target? " : "", sent ? "allow event " : "", runs && !has && g_known && !others ? "def-gone " : ""); EXPECT(want);
        CHECK(g_strings == 0 && g_pointers == sent && g_def[1] == others + (sent && g_known));            // the event keeps a pointer to the target and a reference to the definition
    }
    printf(g_fails ? "008954a0_TEST FAIL\n" : "008954a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
