// Behaviour test for 0x00CB8440: NScript::CRuntimeScriptedEntityPersist::LoadFromGameStateScript(text) -- empties the map, then keeps every entity script of the text and sorts the map
// Texts with 0 to 20 scripts (the growth of the vector is the file's own); the literals, the order of the calls, the live strings.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$sort@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@0V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z=_Unused")
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

extern "C" void __fastcall Function(void* self, void* edx, const char* const* text);
#pragma comment(linker, "/alternatename:@Function@12=?LoadFromGameStateScript@CRuntimeScriptedEntityPersist@NScript@@QAEXABVCCharString@@@Z")
struct Entry { unsigned __int64 Key; unsigned __int64 Uid; const char* Text; long Pad; };
static int g_live, g_scripts, g_next, g_state; static Entry* g_self[4]; static char g_names[20][8];
extern "C" void* __fastcall MakeText(const char** self, void*, const char* text, long length) { CHECK(length == -1); *self = text; ++g_live; return self; }
extern "C" void* __fastcall MakeEmpty(const char** self) { *self = "(empty)"; ++g_live; return self; }
extern "C" void* __fastcall CopyText(const char** self, void*, const char* const* other) { CHECK(*other != 0); *self = *other; ++g_live; return self; }
extern "C" const void* __fastcall AssignText(const char** self, void*, const char* const* other) { CHECK(*self != 0 && *other != 0); *self = *other; return self; }
extern "C" void __fastcall EndText(const char** self) { CHECK(*self != 0); *self = 0; --g_live; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@MakeEmpty@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignText@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndText@4")
extern "C" void* __fastcall MakeParser(void** self, void*, const char* const* text, void* callback, const char* const* file, long line)
{
    CHECK(!strcmp(*text, "TEXT") && !callback && !strcmp(*file, "") && !line && g_state == 2); g_state = 3; memset(self, 0, 0x28); void** head = (void**)malloc(16); head[0] = head[1] = head; self[5] = head; self[1] = (void*)"x"; self[2] = (void*)"y"; g_live += 2; for (int i = 1; i < 10; ++i) if (i != 5 && !self[i]) self[i] = (void*)"z"; return self;
}
extern "C" void* __fastcall ReadUntil(void* self, void*, const char** result, const char* const* end) { bool start = g_state == 3; CHECK(!strcmp(*end, start ? "START_NEW_ENTITY_SCRIPT" : "END_NEW_ENTITY_SCRIPT") && (start || g_state == 8)); *result = start ? "before" : g_names[g_next]; ++g_live; g_state = start ? 4 : 9; return result; }
extern "C" bool __fastcall SkipIf(void* self, void*, const char* const* item) { CHECK(g_state == 4 && !strcmp(*item, "START_NEW_ENTITY_SCRIPT")); if (g_next == g_scripts) { g_state = 10; return false; } g_state = 5; return true; }
extern "C" long __fastcall SkipWord(void* self) { CHECK(g_state == 5); g_state = 6; return 0; }
extern "C" unsigned __int64 __fastcall ReadNumber(void* self) { CHECK(g_state == 6); g_state = 7; return 0x100000000ui64 * (50 - g_next) + g_next; }
extern "C" long __fastcall SkipSpace(void* self) { CHECK(g_state == 7); g_state = 8; return 0; }
extern "C" bool __fastcall SkipPast(void* self, void*, const char* const* item) { CHECK(g_state == 9 && !strcmp(*item, "END_NEW_ENTITY_SCRIPT") && ((char*)g_self)[0x0D] == 1); g_state = 4; ++g_next; return true; }
extern "C" void* __fastcall Erase(void* self, void*, void* first, void* last) { CHECK(self == g_self && first == g_self[0] && last == g_self[1] && g_state == 0); g_state = 1; return first; }
extern "C" void __fastcall Deallocate(void* self) { CHECK(self == g_self && g_state == 1); g_state = 2; ((char*)self)[0x0D] = 0; }
extern "C" void __fastcall Sort(Entry* first, Entry* last, long) { CHECK(first == g_self[0] && last == g_self[1] && g_state == 10 && ((char*)g_self)[0x0D] == 1); g_state = 11; }
extern "C" void __fastcall EndParserBase(void* self) { }
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@ABVCCharString@@P6IX0@Z0J@Z=@MakeParser@24")
#pragma comment(linker, "/alternatename:?ReadAsStringUntilString@CStringParser@@QAE?AVCCharString@@ABV2@@Z=@ReadUntil@16")
#pragma comment(linker, "/alternatename:?SkipPastNextItemIfIs@CStringParser@@QAE_NABVCCharString@@@Z=@SkipIf@12")
#pragma comment(linker, "/alternatename:?SkipUntilWhitespace@CStringParser@@QAEJXZ=@SkipWord@4")
#pragma comment(linker, "/alternatename:?ReadAsUHUGE@CStringParser@@QAE_KXZ=@ReadNumber@4")
#pragma comment(linker, "/alternatename:?SkipWhitespace@CStringParser@@QAEJXZ=@SkipSpace@4")
#pragma comment(linker, "/alternatename:?SkipPastString@CStringParser@@QAE_NABVCCharString@@@Z=@SkipPast@12")
#pragma comment(linker, "/alternatename:?erase@?$vector@U?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@V?$allocator@U?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@@2@@std@@QAEPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@2@PAU32@0@Z=@Erase@16")
#pragma comment(linker, "/alternatename:?DeallocateMemory@?$CVectorMap@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@@QAEXXZ=@Deallocate@4")
class CCharString { public: const char* Text; }; template<class K, class V> class CKeyPairCompareLess { };
namespace NScript { class CRuntimeScriptedEntityPersist { public: class CPersistInfo { public: unsigned __int64 Uid; CCharString Text; }; }; }
namespace std { template<class A, class B> struct pair { A first; B second; }; template<class I, class C> void __fastcall sort(I, I, C); }
typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> P; typedef CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> C;
template<> void __fastcall std::sort<P*, C>(P* first, P* last, C) { Sort((Entry*)first, (Entry*)last, 0); }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndParserBase@4")
int main()
{
    int i; for (i = 0; i < 20; ++i) sprintf(g_names[i], "body%d", i);
    for (g_scripts = 0; g_scripts <= 20; ++g_scripts) {
        memset(g_self, 0, sizeof g_self); g_state = g_next = g_live = 0; const char* text = "TEXT"; (FillStack(), Function)(g_self, 0, &text); CHECK(g_state == (g_scripts ? 11 : 10) && ((char*)g_self)[0x0D] == 0 && g_self[1] - g_self[0] == g_scripts && g_live == g_scripts);
        for (i = 0; i < g_scripts; ++i) CHECK(g_self[0][i].Key == 0x100000000ui64 * (50 - i) + i && g_self[0][i].Uid == g_self[0][i].Key && g_self[0][i].Text == g_names[i]);
    }
    printf(g_fails ? "00cb8440_TEST FAIL\n" : "00cb8440_TEST PASS\n");
    return g_fails ? 1 : 0;
}
