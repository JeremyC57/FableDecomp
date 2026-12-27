// Behaviour test for 0x00E39540 CV_AssassinAttacksScript::Init: runs the row's own function from the row's object. Every call in its order, what it writes into the script, each thread it starts (run through the class table in the row's object), a scene without memory, and every way out.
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
#include "engine/fable_script_def_global.h"
// The script and the entity as far as their names go; the row's object has the function
namespace NScript {
class CV_AssassinAttacksScript { public: virtual void Init(); void WatchForQuestComplete(); };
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
const CCharString& CCharString::operator=(const CCharString& other) { *(const void**)this = *(const void* const*)&other; return *this; }
const CCharString& CCharString::operator=(const char* text) { *(const void**)this = Str(text); return *this; }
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
CDefPointer<const CScriptDef> pGlobalScriptDef; static unsigned long g_def[0x800]; static const void* g_names[5]; static long g_limits[5], g_counts[6];
// The counts of the script grow from nothing to five
template <> void std::vector<long, std::allocator<long> >::_M_fill_insert(long* at, unsigned int count, const long& value)
{
    unsigned long* self = (unsigned long*)this; CHECK(self == g_script + 0xa8 / 4 && !at && !self[0]); Log("counts: %d of %d", (int)count, value);
    for (unsigned int i = 0; i < count && i < 5; ++i) g_counts[i] = value; self[0] = (unsigned long)g_counts; self[1] = self[2] = (unsigned long)(g_counts + count);
}
void NScript::CV_AssassinAttacksScript::WatchForQuestComplete() { CHECK((void*)this == g_script); Log("WatchForQuestComplete"); }
// What stands in the script afterwards, field by field (the names are pointers); all of it was 7f before, but for the counts
static void Fields()
{
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); const unsigned char* b = (const unsigned char*)g_script;
    Log("region index %02x.%02x.%02x.%02x, objects %d, activated %d, last region '%s'", b[0x48], b[0x49], b[0x4a], b[0x4b], (int)g_script[19], b[0x50], Text(*(const CCharString*)(b + 0x54)));
    for (int i = 0; i < 5; ++i) { const unsigned char* r = b + 0x58 + 16 * i; Log("region %s %d of %d, assassin %d", Text(*(const CCharString*)r), *(const int*)(r + 4), *(const int*)(r + 8), r[12]); }
    Log("complete %d, rewards %d, card %d, next %02x", b[0xb4], b[0xb5], b[0xb6], b[0xb7]);
}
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
// A thread: function, script and argument behind the shared part; it is run through slot 4 of its table
void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* thread, const CCharString& region)
{
    CHECK((void*)this == g_script); Look(); if (!thread) { CHECK(g_noMemory); Log("spawn nothing"); return; }
    ++g_threads; CHECK(((void**)thread)[0x38 / 4] == g_script); Log("spawn %s %d '%s'", Text(thread->Name), (int)thread->ID, Text(region));
    CHECK(!thread->StopRunning); thread->SuspendableProcess(); CHECK(thread->StopRunning);
}
static const char* const g_expected0[] = {   // from any state
    "counts: 5 of 0",
    "spawn WatchForQuestComplete 0 ''",
    "WatchForQuestComplete",
    "region index 7f.7f.7f.7f, objects 0, activated 0, last region ''",
    "region Hook Coast 0 of 3, assassin 0",
    "region Farm 0 of 4, assassin 0",
    "region Witchwood 0 of 5, assassin 0",
    "region Knothole 0 of 6, assassin 0",
    "region Prison 0 of 7, assassin 0",
    "complete 0, rewards 0, card 0, next 7f",
    0
};
static const char* const g_expected1[] = {   // no memory
    "counts: 5 of 0",
    "spawn nothing",
    "region index 7f.7f.7f.7f, objects 0, activated 0, last region ''",
    "region Hook Coast 0 of 3, assassin 0",
    "region Farm 0 of 4, assassin 0",
    "region Witchwood 0 of 5, assassin 0",
    "region Knothole 0 of 6, assassin 0",
    "region Prison 0 of 7, assassin 0",
    "complete 0, rewards 0, card 0, next 7f",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_script, 0, sizeof(g_script)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_lamp = g_talking = g_conversations = g_blocks = g_noMemory = 0; g_health = 0.0f; g_yes = 0; g_scene = scene;
    g_script[16] = (unsigned long)g_game; g_watch = false; std::memset((char*)g_script + 0x48, 0x7f, 0x60); std::memset((char*)g_script + 0xb4, 0x7f, 4); 
    switch (scene) {
    case 0:  break;
    case 1: g_noMemory = 1; break;
    }
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Gone() { CHECK(g_blocks == g_threads && g_strings == 2 * g_threads); }      // what is left belongs to the threads
static void Run(int scene, const char* const* expected)
{
    static char all[200][160]; int lines = 0; while (expected[lines]) ++lines;
    Reset(scene); ((NScript::CV_AssassinAttacksScript*)g_script)->NScript::CV_AssassinAttacksScript::Init(); Fields(); Look(); Gone(); int questions = g_asked;
    CHECK(g_lines == lines); bool same = g_lines == lines; for (int n = 0; n < g_lines && n < lines; ++n) if (std::strcmp(g_log[n], expected[n])) { ++g_failed; same = false; }
    if (!same) { for (int m = 0; m < g_lines; ++m) std::printf("LOG x|%s\n", g_log[m]); std::printf("LOG x|=\n"); }
    int whole = g_lines; std::memcpy(all, g_log, sizeof(all));
    for (int k = 1; k <= questions; ++k) {                                                                      // every way out
        Reset(scene); g_stopAt = k; ((NScript::CV_AssassinAttacksScript*)g_script)->NScript::CV_AssassinAttacksScript::Init(); Fields(); Look(); CHECK(g_asked == k && g_lines <= whole); Gone();
        for (int j = 0; j < g_lines; ++j) CHECK(!std::strcmp(all[j], g_log[j]));
    }
}
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    static const char* const names[5] = { "Hook Coast", "Farm", "Witchwood", "Knothole", "Prison" }; for (int k = 0; k < 5; ++k) { g_names[k] = Str(names[k]); g_limits[k] = 3 + k; }
    *(void**)&pGlobalScriptDef = g_def; g_def[0x3cc / 4] = (unsigned long)g_names; g_def[0x3d0 / 4] = g_def[0x3d4 / 4] = (unsigned long)(g_names + 5); g_def[0x3d8 / 4] = (unsigned long)g_limits; g_def[0x3dc / 4] = g_def[0x3e0 / 4] = (unsigned long)(g_limits + 5);
    Run(0, g_expected0);
    Run(1, g_expected1);
    std::printf(g_failed ? "00e39540_TEST FAIL\n" : "00e39540_TEST PASS\n");
    return g_failed != 0;
}
