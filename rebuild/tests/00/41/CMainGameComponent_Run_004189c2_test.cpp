// Behaviour test for 0x004189C2: CMainGameComponent::Run(CGameComponent**) -- the start of the game, one round after the other until Quit, and the hand-over to the next component
// The order of all calls: the two switches for event packages, the presentation interval or the region, the answers of the system (1 a frame, 2 the end, other values nothing), forced and regular frames, the times.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(void* self, void*, void** next);
#pragma comment(linker, "/alternatename:@Function@12=?Run@CMainGameComponent@@UAE_NPAPAVCGameComponent@@@Z")
extern "C" { void* g_last; unsigned char g_load, g_save, g_interval; char g_file, g_memory, g_displayManager; void* g_memoryPointer = &g_memory; void* g_displayPointer = &g_displayManager; }
static unsigned char g_game[0x161E8]; static double g_clock; static const char* g_answers; static char g_map, g_profile, g_profiler, g_definitions; static unsigned char g_system[0x100], g_engineOwner[0x40], g_region[0x58]; static double g_duration;
struct Counted { void** Table; long References; }; static Counted g_def; static int g_deleted; static bool g_touched; static void* g_worldTable[14]; static void** g_world = g_worldTable; static void* g_engineTable[56]; static void** g_engine = g_engineTable;
static void __fastcall Wrong() { CHECK(!"wrong slot"); }
static void __fastcall Drop(Counted* d) { CHECK(d == &g_def && !d->References); ++g_deleted; }
static void* __fastcall WorldMap(const void* self) { CHECK(self == &g_world); return &g_map; }
static void __fastcall NewScene(void* self, void*, unsigned long frames, float time) { CHECK(self == &g_engine && frames == 12 && time == 20.0f); Log("scene"); }
extern "C" void __fastcall Sync(void* self) { CHECK(self == g_game + 0x13AB8 && !g_log[0]); Log("sync"); }
extern "C" double __fastcall Clock() { return 5.0; }
extern "C" double __fastcall GameTime(const void* self) { CHECK(self == g_game && At<double>(g_game, 0x60) == 5.0); return g_clock += 1.0; }
extern "C" void __fastcall Saving(void* self, void*, const void* name) { CHECK(self == g_game && name == &g_file && g_game[9] == 1 && g_game[8] == 0 && At<double>(g_game, 0x161A8) == g_clock); Log("saving"); }
extern "C" void __fastcall Loading(void* self, void*, const void* name) { CHECK(self == g_game && name == &g_file); Log("loading"); }
extern "C" void __fastcall Interval(void* self, void*, bool immediate, long count, bool missed) { CHECK(self == &g_displayManager && immediate && count == 1 && missed); Log("interval"); }
extern "C" long __fastcall LoadedRegion(const void* self) { CHECK(self == &g_map); return 42; }
extern "C" const void* __fastcall Region(const void* self, void*, long index) { CHECK(self == &g_map && index == 42); Log("region"); return g_region; }
extern "C" void* __fastcall Profiles() { return &g_profile; }
extern "C" void __fastcall Apply(void* self) { CHECK(self == &g_profile); Log("apply"); }
extern "C" void __fastcall Consolidate(void* self) { CHECK(self == &g_memory); Log("memory"); }
extern "C" void __fastcall ClearStats(void* self) { CHECK(self == &g_memory); Log("stats"); }
extern "C" void __fastcall Disc() { Log("|"); }
extern "C" void* __fastcall System() { return g_system; }
extern "C" long __fastcall Update(void* self) { CHECK(self == g_system && At<double>(g_game, 0x58) == g_clock); return *g_answers++ - '0'; }
extern "C" void __fastcall Profiler(void* self) { CHECK(self == &g_profiler); Log("profiler"); }
extern "C" void __fastcall Forced(void* self) { CHECK(self == g_game); Log("forced"); }
extern "C" void __fastcall NewFrame(void* self) { CHECK(self == g_game + 0x161BC); Log("counter"); }
extern "C" void __fastcall Regular(void* self) { CHECK(self == g_game); Log("regular"); g_clock += 0.5; }
extern "C" void __fastcall Average(void* self, void*, double duration) { CHECK(self == g_game); g_duration = duration; Log(duration == 1.0 ? "1" : duration == 1.5 ? "1.5" : "?"); }
extern "C" void __fastcall LogMemory() { Log("log"); }
extern "C" void* __fastcall Definitions() { return &g_definitions; }
extern "C" void __fastcall Scramble(void* self, void*, bool scramble) { CHECK(self == &g_definitions && scramble); Log("defs"); }
static void** g_next; static void* g_after;
extern "C" void __fastcall Shutdown(void* self) { CHECK(self == g_game && g_game[9] == 0 && *g_next == g_after && g_last == 0); Log("shutdown"); }
#pragma comment(linker, "/alternatename:?WaitForSync@CNetworkClient@@QAEXXZ=@Sync@4")
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=@Clock@0")
#pragma comment(linker, "/alternatename:?GetCurrentGameTime@CMainGameComponent@@IBENXZ=@GameTime@4")
#pragma comment(linker, "/alternatename:?BeginInputSaving@CMainGameComponent@@IAEXABVCWideString@@@Z=@Saving@12")
#pragma comment(linker, "/alternatename:?BeginInputLoading@CMainGameComponent@@IAEXABVCWideString@@@Z=@Loading@12")
#pragma comment(linker, "/alternatename:?ChangePresentationInterval@CDisplayManager@@QAEX_NJ0@Z=@Interval@20")
#pragma comment(linker, "/alternatename:?GetLoadedRegion@CWorldMap@@QBEJXZ=@LoadedRegion@4")
#pragma comment(linker, "/alternatename:?GetRegion@CWorldMap@@QBEABVCRegion@@J@Z=@Region@12")
#pragma comment(linker, "/alternatename:?Get@CUserProfileManager@@SIAAV1@XZ=@Profiles@0")
#pragma comment(linker, "/alternatename:?Apply@CUserProfileManager@@QAEXXZ=@Apply@4")
#pragma comment(linker, "/alternatename:?ConsolidateFreeAreas@CMemoryAllocator@@QAEXXZ=@Consolidate@4")
#pragma comment(linker, "/alternatename:?ClearPerformanceStats@CMemoryAllocator@@QAEXXZ=@ClearStats@4")
#pragma comment(linker, "/alternatename:?ProcessDirtyDiscError@CThreadedFileManager@@SIXXZ=@Disc@0")
#pragma comment(linker, "/alternatename:?GFGetSystemManager@@YIPAVCSystemManager@@XZ=@System@0")
#pragma comment(linker, "/alternatename:?Update@CSystemManager@@QAE?AW4ESystemReturn@@XZ=@Update@4")
#pragma comment(linker, "/alternatename:?Update@CProfileManager@@QAEXXZ=@Profiler@4")
#pragma comment(linker, "/alternatename:?UpdateForcedTickSpeed@CMainGameComponent@@QAEXXZ=@Forced@4")
#pragma comment(linker, "/alternatename:?NewFrame@CRoughFrameCounter@@QAEXXZ=@NewFrame@4")
#pragma comment(linker, "/alternatename:?UpdateRegular@CMainGameComponent@@QAEXXZ=@Regular@4")
#pragma comment(linker, "/alternatename:?UpdateAverageFrameDuration@CMainGameComponent@@IAEXN@Z=@Average@16")
#pragma comment(linker, "/alternatename:?GFLogMemoryUse@@YIXXZ=@LogMemory@0")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Definitions@0")
#pragma comment(linker, "/alternatename:?ScrambleDefs@CDefinitionManager@@QAEX_N@Z=@Scramble@12")
#pragma comment(linker, "/alternatename:?Shutdown@CMainGameComponent@@IAEXXZ=@Shutdown@4")
#pragma comment(linker, "/alternatename:?PMemoryAllocator@CMemoryAllocator@@1PAV1@A=_g_memoryPointer")
#pragma comment(linker, "/alternatename:?GOldGameComponentToDelete@@3PAVCGameComponent@@A=_g_last")
#pragma comment(linker, "/alternatename:?GPDisplayManager@@3PAVCDisplayManager@@A=_g_displayPointer")
#pragma comment(linker, "/alternatename:?g_PresentationInterval@@3_NA=_g_interval")
#pragma comment(linker, "/alternatename:?g_SaveEventPackages@@3_NA=_g_save")
#pragma comment(linker, "/alternatename:?g_LoadEventPackages@@3_NA=_g_load")
#pragma comment(linker, "/alternatename:?GInputFileName@@3VCWideString@@A=_g_file")
int main()
{
    int i; void* next; g_next = &next; static void* defTable[2] = { (void*)Wrong, (void*)Drop }; g_def.Table = defTable; for (i = 0; i < 13; ++i) g_worldTable[i] = (void*)Wrong; g_worldTable[13] = (void*)WorldMap; for (i = 0; i < 55; ++i) g_engineTable[i] = (void*)Wrong; g_engineTable[55] = (void*)NewScene;
    for (int options = 0; options < 64; ++options) {
        g_load = options & 1; g_save = (options >> 1) & 1; g_interval = (options >> 2) & 1; bool forced = (options & 8) != 0, profiler = (options & 16) != 0; g_after = options & 32 ? &g_map : 0;
        memset(g_game, 0x5A, sizeof g_game); At<void*>(g_game, 0x24) = &g_world; At<void*>(g_game, 0x28) = g_engineOwner; At<void*>(g_engineOwner, 0x2C) = &g_engine; g_game[0x34] = forced; At<void*>(g_game, 0x161C4) = g_after; At<void*>(g_system, 0xF8) = profiler ? &g_profiler : 0;
        g_last = 0; next = &g_file; g_clock = 100; g_answers = "10312"; int held = (options >> 3) & 3; At<void*>(g_region, 0x24) = held ? &g_def : 0; g_def.References = held - 1; g_deleted = 0;
        CHECK(Function(g_game, 0, &next) == (g_after != 0)); CHECK(next == g_after && g_last == g_game && g_game[8] == 1 && g_game[9] == 0 && !*g_answers); CHECK(g_deleted == (!g_interval && held == 1)); if (held) CHECK(g_def.References == held - 1);
        char want[1024], frame[128]; sprintf(frame, "%s%s", profiler ? "profiler " : "", forced ? "forced 1 " : "counter regular 1.5 "); sprintf(want, "sync %s%sapply scene memory stats | %slog defs | 1 log defs | 1 log defs | %slog defs | 1 log defs shutdown ", g_load ? "saving " : g_save ? "loading " : "", g_interval ? "interval " : "region ", frame, frame); EXPECT(want);
    }
    printf(g_fails ? "004189c2_TEST FAIL\n" : "004189c2_TEST PASS\n");
    return g_fails ? 1 : 0;
}
