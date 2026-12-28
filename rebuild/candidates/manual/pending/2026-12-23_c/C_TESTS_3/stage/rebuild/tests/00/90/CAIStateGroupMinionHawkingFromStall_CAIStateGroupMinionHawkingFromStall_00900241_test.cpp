// Behaviour test for 0x00900241 CAIStateGroup_MinionHawkingFromStall, the constructor: runs the row's own function from the row's object. Every field, the class table with its four own functions, and the deleting destructor with four values of the flag.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_compiler.h"
#include "engine/CAIStateGroup_MinionHawkingFromStall.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
extern "C" void __cdecl Trap() { std::printf("unexpected call\n"); std::exit(1); }                       // every function of a class table that this test must not reach
// The C library has _purecall too, and its own definition wins over an alternate name, so the test defines it
extern "C" int __cdecl _purecall() { Trap(); return 0; }
#pragma comment(linker, "/alternatename:?AllowPriorityOverlap@CAIStateGroupBase@@UAE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?Cleanup@CAIStateGroupBase@@MAEXXZ=_Trap")
#pragma comment(linker, "/alternatename:?GetDebugText@CAIStateGroupBase@@UBEPBVCCharString@@XZ=_Trap")
#pragma comment(linker, "/alternatename:?GetStateGroupType@CAIStateGroupBase@@UBE?AW4EAIStateGroupType@@XZ=_Trap")
#pragma comment(linker, "/alternatename:?InitCreaturePosition@CAIStateGroupBase@@UAE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?InitStateGroup@CAIStateGroupBase@@MAEXABVCWorld@@AAVCThingAICreature@@@Z=_Trap")
#pragma comment(linker, "/alternatename:?Initialise@CAIStateGroupBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z=_Trap")
#pragma comment(linker, "/alternatename:?IsRunnable@CAIStateGroupBase@@MAE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?IsStillValid@CAIStateGroupBase@@UBE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?IsTimingCritical@CAIStateGroupBase@@UBE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?OnActivate@CAIStateGroupBase@@UAEXXZ=_Trap")
#pragma comment(linker, "/alternatename:?OnReplace@CAIStateGroupBase@@MAEXXZ=_Trap")
static int g_blocks;
void* __cdecl operator new(unsigned int size) { ++g_blocks; return std::malloc(size); }
void __cdecl operator delete(void* block) { if (block) { --g_blocks; std::free(block); } }
typedef void* (__fastcall* TDelete)(void* self, int, unsigned int flags);                             // slot 0 of a class table
static const void* g_at; static char g_log[80][100]; static int g_lines;
static void Log(const char* what, long a = 0, long b = 0) { if (g_lines == 80) Trap(); _snprintf(g_log[g_lines++], 99, what, a, b); }
static bool Logged(int at, const char* what) { return at < g_lines && !std::strcmp(g_log[at], what); }
static int g_bases, g_pointers, g_strings;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { CHECK((void*)this == g_at); --g_bases; Log("base"); }
CCharString::CCharString() { ++g_strings; *(void**)this = 0; }
CCharString::~CCharString() { CHECK((char*)this > (char*)g_at && (char*)this < (char*)g_at + 0x14); --g_strings; Log("string"); }
CAIStateGroupBase::CAIStateGroupBase() { CHECK((void*)this == g_at && ((unsigned long*)this)[5] == 0xeeeeeeee); ++g_bases; }      // first of all
CBaseIntelligentPointer::CBaseIntelligentPointer() { CHECK((char*)this == (char*)g_at + 0x18 && ((unsigned long*)g_at)[5] == 0); ++g_pointers; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { CHECK((char*)this == (char*)g_at + 0x18); --g_pointers; Log("pointer"); }
bool CAIStateGroup_MinionHawkingFromStall::IsStillValid() const { CHECK((void*)this == g_at); Log("IsStillValid"); return true; }
void CAIStateGroup_MinionHawkingFromStall::OnReplace() { CHECK((void*)this == g_at); Log("OnReplace"); }
bool CAIStateGroup_MinionHawkingFromStall::IsRunnable() { CHECK((void*)this == g_at); Log("IsRunnable"); return true; }
void CAIStateGroup_MinionHawkingFromStall::Update() { CHECK((void*)this == g_at); Log("Update"); }
int main()
{
    typedef void (__fastcall* TCall)(void* self);
    for (unsigned int flags = 0; flags < 4; ++flags) {
        unsigned long* raw = (unsigned long*)::operator new(0x24); std::memset(raw, 0xee, 0x24); g_at = raw; g_lines = 0;
        void* back = new ((void*)raw) CAIStateGroup_MinionHawkingFromStall;
        CHECK(back == raw && g_bases == 1 && g_pointers == 1 && raw[5] == 0 && raw[6] && raw[6] != raw[0] && raw[8] == 0xeeeeeeee && g_lines == 0);       // 0x20 bytes; the customer has a class table of its own
        void** table = (void**)raw[0]; ((TCall)table[5])(raw); ((TCall)table[10])(raw); ((TCall)table[11])(raw); ((TCall)table[12])(raw);
        CHECK(g_lines == 4 && Logged(0, "IsStillValid") && Logged(1, "OnReplace") && Logged(2, "IsRunnable") && Logged(3, "Update")); g_lines = 0;
        back = ((TDelete)table[0])(raw, 0, flags);
        CHECK(back == raw && g_lines == 3 && Logged(0, "pointer") && Logged(1, "string") && Logged(2, "base") && !g_bases && !g_pointers && !g_strings && g_blocks == ((flags & 1) ? 0 : 1));
        if (!(flags & 1)) ::operator delete(raw);
    }
    std::printf(g_failed ? "00900241_TEST FAIL\n" : "00900241_TEST PASS\n");
    return g_failed != 0;
}
