// Behaviour test for 0x00E0AFE0 CQ_UndeadRisingScript::CQ_UndeadRisingScript: runs the row's own constructor from the row's object: calls, every byte written or left alone, each function of the class table, and the destructor behind it.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#include "engine/C3DVector.h"

#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CQ_UndeadRisingScript.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
// The log: the calls made outside the row's object, in their order
static char g_log[4000];
static void Log(const char* format, ...) { char s[200]; va_list v; va_start(v, format); _vsnprintf(s, 199, format, v); s[199] = 0; va_end(v); if (std::strlen(g_log) > 3700) Unexpected(__LINE__); if (*g_log) std::strcat(g_log, ", "); std::strcat(g_log, s); }
static bool Same(const char* what, const char* expected) { bool r = !std::strcmp(g_log, expected); if (!r) { ++g_failed; std::printf("LOG %s|%s\n", what, g_log); } *g_log = 0; return r; }
static const char g_empty[] = "";
CCharString::~CCharString() { Log("~string"); }
static unsigned long g_memory[0x100], g_parent[0x40], g_data[2], g_impl[2], g_info[4]; static void* g_thing[3];
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots }; static int g_timer = 0;
static long __fastcall RegisterTimer(void* self, int) { CHECK(self == g_game); ++g_timer; Log("RegisterTimer"); return 1000 + g_timer; }
static void __fastcall DeregisterTimer(void* self, int, int timer) { CHECK(self == g_game); Log("DeregisterTimer %d", timer); }
static long __fastcall GetWorldFrame(void* self, int) { CHECK(self == g_game); Log("GetWorldFrame"); return 777; }
void operator delete(void* p) { if (p == g_memory) Log("delete"); else std::free(p); }
static bool g_noMemory = false;
void* operator new(unsigned int size) { Log("new %d", (int)size); return g_noMemory ? 0 : g_memory; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CScriptBase::CScriptBase() { Log("CScriptBase()"); }
CScriptBase::~CScriptBase() { Log("~CScriptBase"); }
void CScriptBase::RegisterMain() { Log("CScriptBase::RegisterMain"); }
void CScriptBase::Main() { Log("CScriptBase::Main"); }
void CScriptBase::Init() { Log("CScriptBase::Init"); }
void CScriptBase::OnPersist(CPersistContext&) { Log("CScriptBase::OnPersist"); }
void NScript::CQ_UndeadRisingScript::Init() { Log("CQ_UndeadRisingScript::Init"); }
void NScript::CQ_UndeadRisingScript::Main() { Log("CQ_UndeadRisingScript::Main"); }
void NScript::CQ_UndeadRisingScript::RegisterMain() { Log("CQ_UndeadRisingScript::RegisterMain"); }
// One word of the object: cc = left alone, else what stands there (game, data, parent, the two words of the script object, "" = a string, new = memory)
static void Word(unsigned long v)
{
    const unsigned char* b = (const unsigned char*)&v; char s[40]; int left = 0; for (int i = 0; i < 4; ++i) left += b[i] == 0xcc;
    if (v == (unsigned long)g_empty) std::strcpy(s, "\"\""); else if (v == (unsigned long)g_game) std::strcpy(s, "game"); else if (v == (unsigned long)g_data) std::strcpy(s, "data"); else if (v == (unsigned long)g_parent) std::strcpy(s, "parent");
    else if (v == (unsigned long)g_impl) std::strcpy(s, "impl"); else if (v == (unsigned long)g_info) std::strcpy(s, "info");
    else if (left == 4) std::strcpy(s, "cc"); else if (left) std::sprintf(s, "%02x.%02x.%02x.%02x", b[0], b[1], b[2], b[3]); else if (v < 0x10000) std::sprintf(s, "%d", (int)v); else std::strcpy(s, "ptr");
    Log("%s", s);
}
static void* Call(int slot) { return (*(void* (__fastcall***)(void*, int))g_memory)[slot](g_memory, 0); }
static void* Call(int slot, int argument) { return (*(void* (__fastcall***)(void*, int, int))g_memory)[slot](g_memory, 0, argument); }
static void Reset() { std::memset(g_memory, 0xcc, sizeof(g_memory)); g_timer = 0; g_info[0] = 5; }
static const char* const g_expected[] = {
    "CScriptBase()",
    "cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, game, data, cc, cc, cc, cc, cc, cc, 0, 0, 0, 0, 0, 0",
    "CQ_UndeadRisingScript::RegisterMain, CQ_UndeadRisingScript::Main, CQ_UndeadRisingScript::Init, CScriptBase::OnPersist",
    "~CScriptBase",
    "~CScriptBase, delete",
    "new 120, CScriptBase()",
};
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[87] = (void*)RegisterTimer; g_slots[88] = (void*)DeregisterTimer; g_slots[653] = (void*)GetWorldFrame;
    Reset(); void* made = new ((void*)g_memory) NScript::CQ_UndeadRisingScript((CScriptDataBase*)g_data, *(CGameScriptInterfaceBase*)g_game);
    CHECK(made == g_memory); Same("calls", g_expected[0]);
    int size = sizeof(NScript::CQ_UndeadRisingScript); CHECK(size % 4 == 0); for (int w = 1; w < size / 4; ++w) Word(g_memory[w]);
    Same("words", g_expected[1]); for (int k = size / 4; k < 0x100; ++k) CHECK(g_memory[k] == 0xcccccccc);       // nothing behind the object
    Call(1); Call(2); Call(3); Call(4, 0); Same("slots", g_expected[2]);
    CHECK(Call(0, 0) == g_memory); Same("destroy", g_expected[3]);
    Reset(); new ((void*)g_memory) NScript::CQ_UndeadRisingScript((CScriptDataBase*)g_data, *(CGameScriptInterfaceBase*)g_game); *g_log = 0; CHECK(Call(0, 1) == g_memory); Same("delete", g_expected[4]);
    Reset(); CHECK((void*)NScript::CQ_UndeadRisingScript::Alloc((CScriptDataBase*)g_data, *(CGameScriptInterfaceBase*)g_game) == g_memory); Same("alloc", g_expected[5]);
    unsigned long copy[0x100]; std::memcpy(copy, g_memory, sizeof(copy)); Reset(); new ((void*)g_memory) NScript::CQ_UndeadRisingScript((CScriptDataBase*)g_data, *(CGameScriptInterfaceBase*)g_game); CHECK(!std::memcmp(copy, g_memory, sizeof(copy))); *g_log = 0;   // Alloc builds the same object
    g_noMemory = true; CHECK(NScript::CQ_UndeadRisingScript::Alloc((CScriptDataBase*)g_data, *(CGameScriptInterfaceBase*)g_game) == 0);               // no memory: no constructor
    std::printf(g_failed ? "00e0afe0_TEST FAIL\n" : "00e0afe0_TEST PASS\n");
    return g_failed;
}
