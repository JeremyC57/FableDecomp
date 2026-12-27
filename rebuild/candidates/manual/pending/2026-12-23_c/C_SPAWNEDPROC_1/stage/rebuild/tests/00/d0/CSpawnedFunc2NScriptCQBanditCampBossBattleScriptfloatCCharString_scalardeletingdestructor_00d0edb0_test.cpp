// Behaviour test for 0x00D0EDB0 CSpawnedFunc2<CQ_BanditCampBossBattleScript, float, CCharString>, the deleting destructor: runs the row's own function from the row's object. The thread is made by the row's own construction, run through its class table, destroyed with and without giving its memory back.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
// The script and the entity as far as their names go; the row's object has the function
namespace NScript {
class CQ_BanditCampBossBattleScript : public CScriptBase { public: void Called(float number, CCharString text); };
}
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
static char g_log[200][160]; static int g_lines = 0;
static void Log(const char* format, ...) { va_list v; va_start(v, format); if (g_lines == 200) Unexpected(__LINE__); _vsnprintf(g_log[g_lines++], 159, format, v); va_end(v); }
// Memory: every block is counted, and a scene can go without
static int g_blocks, g_noMemory;
void* __cdecl operator new(unsigned int size) { if (g_noMemory) return 0; ++g_blocks; return std::malloc(size); }
void __cdecl operator delete(void* block) { if (block) { --g_blocks; std::free(block); } }
// Strings: a cell whose first word is the text, as in the string data of the game
static int g_strings = 0; struct SCell { const char* Text; long Rest[6]; };
static const void* Str(const char* text) { static SCell cells[64]; static char texts[64][90]; int n = 0; while (cells[n].Text && std::strcmp(cells[n].Text, text)) ++n; if (n == 63) Unexpected(__LINE__); if (!cells[n].Text) { std::strcpy(texts[n], text); cells[n].Text = texts[n]; } return &cells[n]; }
static const char* Text(const CCharString& s) { return (*(const SCell* const*)&s)->Text; }
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = Str(text); }
CCharString::~CCharString() { --g_strings; }
CCharString::CCharString(const CCharString& other) { ++g_strings; *(const void**)this = *(const void* const*)&other; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
static void* g_slots[920]; static void* g_game[1] = { g_slots }; static unsigned long g_entity[0x20], g_script[0x100], g_entityWas[0x20], g_scriptWas[0x100];
static int g_threads, g_asked, g_stopAt, g_stopFrame, g_frame, g_scene, g_lamp, g_talking, g_conversations; static float g_health; static const char* g_yes;
static bool Is(const CCharString& a) { return g_yes && !std::strcmp(g_yes, Text(a)); }
static void __fastcall Never() { Unexpected(__LINE__); }
// The script and the entity: bytes that the function has written, against the last look
static bool g_watch = true;
static void Look()
{
    if (!g_watch) return;
    for (int i = 0; i < 0x400; ++i) if (((unsigned char*)g_script)[i] != ((unsigned char*)g_scriptWas)[i]) Log("script +%x = %d", i, ((unsigned char*)g_script)[i]);
    for (int j = 0; j < 0x80; ++j) if (((unsigned char*)g_entity)[j] != ((unsigned char*)g_entityWas)[j]) Log("entity +%x = %d", j, ((unsigned char*)g_entity)[j]);
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Set(int at, int value) { ((unsigned char*)g_script)[at] = ((unsigned char*)g_scriptWas)[at] = (unsigned char)value; }
static bool Ends(const void* self, const void* owner) { CHECK(self == owner); Look(); ++g_asked; return g_asked == g_stopAt || (g_stopFrame && g_frame >= g_stopFrame); }
void NScript::CQ_BanditCampBossBattleScript::Called(float number, CCharString text) { CHECK((void*)this == g_script); Log("Called %g %s", number, Text(text)); }
CASuspendableProcess::CASuspendableProcess(bool, long, float) : StopRunning(false) { }
CASuspendableProcess::~CASuspendableProcess() { }
void CASuspendableProcess::SuspendableProcess() STUB
CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool a, long b, float c) : CASuspendableProcess(a, b, c) { }
CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread() { }
void CSuspendableProcessMicrothread::RunSuspendableProcess() STUB
bool CSuspendableProcessMicrothread::SuspendSuspendableProcess() STUBR(false)
void CSuspendableProcessMicrothread::Restart() STUB
void CSpawnedFuncBase::OnPredicateFail() STUB
void CSpawnedFuncBase::OnInterrupted() STUB
CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& name, unsigned long id) : CSuspendableProcessMicrothread(true, 0x40, 0.1f), ID(id), Name(Text(name)), AssociatedRegionName("") { }
template <> CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer() { }
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_script, 0, sizeof(g_script)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_lamp = g_talking = g_conversations = g_blocks = g_noMemory = 0; g_health = 0.0f; g_yes = 0; g_scene = scene;
    g_script[16] = (unsigned long)g_game; 
    switch (scene) {
    }
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
typedef NScript::CQ_BanditCampBossBattleScript Script;
CSpawnedFuncBase* MakeOne(const CCharString& name, unsigned long id, Script* script, void (Script::*func)(float, CCharString), float par1, const CCharString& par2);   // in the row's object
typedef void* (__fastcall* DeletingDestructor)(void* self, int, unsigned int flags);
int main()
{
    Reset(0);
    {
        CCharString name("thread"), text("text");
        for (unsigned int flags = 0; flags < 2; ++flags) {
            CSpawnedFuncBase* thread = MakeOne(name, 7, (Script*)g_script, &Script::Called, 2.5f, text);
            CHECK(g_blocks == 1 && g_strings == 5 && thread->ID == 7 && !std::strcmp(Text(thread->Name), "thread"));                 // name, region and argument
            CHECK(((void**)thread)[14] == g_script && *(float*)((void**)thread + 15) == 2.5f && !std::strcmp(Text(*(CCharString*)((void**)thread + 16)), "text"));
            g_lines = 0; CHECK(!thread->StopRunning); thread->SuspendableProcess(); CHECK(thread->StopRunning && g_lines == 1 && g_strings == 5);
            CHECK(!std::strcmp(g_log[0], "Called 2.5 text"));
            void* self = (*(DeletingDestructor**)thread)[0](thread, 0, flags);
            CHECK(self == thread && g_strings == 2 && g_blocks == (flags ? 0 : 1)); if (!flags) ::operator delete(thread);
        }
    }
    CHECK(g_strings == 0 && g_blocks == 0);
    std::printf(g_failed ? "00d0edb0_TEST FAIL\n" : "AUTO_TINY_00d0edb0_TEST PASS\n");
    return g_failed != 0;
}
