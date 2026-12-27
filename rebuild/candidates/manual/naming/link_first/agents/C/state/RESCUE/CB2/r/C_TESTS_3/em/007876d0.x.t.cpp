// Behaviour test for 0x007876D0 CTCSwitchableNavigation, the destructor: runs the row's own function from the row's object. With the navigation map active and not, called by its name and through slot 0: the map, the 40 bits of the thing's number, and the base last.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_SWITCHABLENODES
#define FABLE_RETAIL_VT_CTCSWITCHABLENAVIGATION
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CNavigatorManager.h"
#include "engine/CTCSwitchableNavigation.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
extern "C" void __cdecl Trap() { std::printf("unexpected call\n"); std::exit(1); }                       // every function of a class table that this test must not reach
// the C library has _purecall too, and its own definition wins over an alternate name, so the test defines it
extern "C" int __cdecl _purecall() { Trap(); return 0; }
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Trap")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Trap")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Trap")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Trap")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCBase@@UAEXXZ=_Trap")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Trap")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Trap")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCBase@@UBE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Trap")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Trap")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Trap")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCBase@@UAEXXZ=_Trap")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Trap")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Trap")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Trap")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z=_Trap")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Trap")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Trap")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Trap")
static int g_blocks;
void* __cdecl operator new(unsigned int size) { ++g_blocks; return std::malloc(size); }
void __cdecl operator delete(void* block) { if (block) { --g_blocks; std::free(block); } }
typedef void* (__fastcall* TDelete)(void* self, int, unsigned int flags);                             // slot 0 of a class table
static const void* g_at; static char g_log[80][100]; static int g_lines;
static void Log(const char* what, long a = 0, long b = 0) { if (g_lines == 80) Trap(); _snprintf(g_log[g_lines++], 99, what, a, b); }
static bool Logged(int at, const char* what) { return at < g_lines && !std::strcmp(g_log[at], what); }
static int g_strings, g_ended; static unsigned long g_thing[12];
CCharString::~CCharString() { --g_strings; }
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = text; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing& thing) { CHECK((void*)this == g_at && ((unsigned long*)this)[3] == 0xeeeeeeee); ((void**)this)[1] = &thing; }           // first of all
CTCBase::~CTCBase() { CHECK((void*)this == g_at); Log("~CTCBase"); ++g_ended; }
void CTCSwitchableNavigation::OnCreate() { CHECK((void*)this == g_at); Log("OnCreate"); }
void CTCSwitchableNavigation::InitialActivate() { CHECK((void*)this == g_at); Log("InitialActivate"); }
void CTCSwitchableNavigation::OnSetInLimbo(bool limbo) { CHECK((void*)this == g_at); Log("OnSetInLimbo %ld", limbo); }
ETCInterfaceType CTCSwitchableNavigation::GetInterfaceType() const { CHECK((void*)this == g_at); Log("GetInterfaceType"); return (ETCInterfaceType)121; }
CCharString CTCSwitchableNavigation::GetClassTypeName() const { CHECK((void*)this == g_at); Log("GetClassTypeName"); return CCharString("name"); }
static unsigned long g_world[0x60], g_navigator[4]; static bool g_active; static __int64 g_id;
CWorld& CTCBase::GetWorld() const { CHECK((void*)this == g_at); return *(CWorld*)g_world; }
bool CNavigatorManager::IsNavigationMapActivated(long map) const { CHECK((void*)this == g_navigator); Log("IsNavigationMapActivated %ld", map); return g_active; }
void CNavigatorManager::SetSwitchableNodesAsBlocked(long map, unsigned __int64 id, bool blocked) { CHECK((void*)this == g_navigator); Log("SetSwitchableNodesAsBlocked %ld %ld", map, blocked); g_id = id; }
int main()
{
    g_world[0x48 / 4] = (unsigned long)g_navigator; g_thing[6] = 0x89abcdef; g_thing[7] = 0x12345678;
    for (int way = 0; way < 6; ++way) {
        unsigned long* raw = (unsigned long*)::operator new(0x14); std::memset(raw, 0xee, 0x14); g_at = raw; g_lines = g_ended = 0; g_id = 0; g_active = way % 2 != 0;
        CTCSwitchableNavigation* made = new ((void*)raw) CTCSwitchableNavigation(*(CThing*)g_thing); raw[3] = 7 + way;
        if (way < 2) made->CTCSwitchableNavigation::~CTCSwitchableNavigation(); else CHECK(((TDelete)(*(void***)raw)[0])(raw, 0, way / 2 - 1) == raw);
        char first[40], second[40]; std::sprintf(first, "IsNavigationMapActivated %d", 7 + way); std::sprintf(second, "SetSwitchableNodesAsBlocked %d 0", 7 + way);
        CHECK(Logged(0, first) && g_ended == 1 && Logged(g_lines - 1, "~CTCBase"));
        if (g_active) CHECK(g_lines == 3 && Logged(1, second) && g_id == 0x7889abcdefi64); else CHECK(g_lines == 2 && g_id == 0);
        CHECK(g_blocks == (way < 4 ? 1 : 0)); if (way < 4) ::operator delete(raw);
    }
    std::printf(g_failed ? "007876d0_TEST FAIL\n" : "007876d0_TEST PASS\n");
    return g_failed != 0;
}
