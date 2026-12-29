// Behaviour test for 0x00B9DE90 CEngineInternalPrimitiveStaticMesh::InitialiseSimulation(const C3DMeshInfo*, const C3DMesh2&), linked with the object of the row.
// one cloth simulation for each part of the mesh that has cloth, once for each primitive, then the manager gets the set
// with the primitive's flag BulletTimeAffectsCloth (+0x60).
// The row's function and its callees are bound by their decorated names; the callees stand here and write down their calls.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>

static int g_bad = 0; static char g_log[8192]; static int g_logLength = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void ClearLog() { g_logLength = 0; g_log[0] = 0; }
static void Log(const char* format, ...)
{
    va_list list; va_start(list, format);
    if (g_logLength < 7900) g_logLength += vsprintf(g_log + g_logLength, format, list);
    va_end(list);
}
static void CheckLog(const char* expected, int line)
{
    if (std::strcmp(g_log, expected) != 0) { ++g_bad; std::printf("line %d: calls\n  are  %s\n  want %s\n", line, g_log, expected); }
    ClearLog();
}
#define CHECKLOG(s) CheckLog(s, __LINE__)
template <class T> static T& At(void* block, int offset) { return *(T*)((char*)block + offset); }

#pragma comment(linker, "/alternatename:@InitialiseSimulation@16=?InitialiseSimulation@CEngineInternalPrimitiveStaticMesh@@QAEXPBVC3DMeshInfo@@ABVC3DMesh2@@@Z")
#pragma comment(linker, "/alternatename:?AddSimulationInfo@CEngineSimulationManager@@QAEXABV?$CIVCountedPointer@VCEnginePrimitiveSimulationInfo@@@@_N1@Z=@AddSimulationInfo@20")
#pragma comment(linker, "/alternatename:?AddSimulation@CEnginePrimitiveSimulationInfo@@QAEXKABV?$CCountedPointer@VCEngineSimulationBase@@@@@Z=@AddSimulation@16")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCEngineSimulationBase@@@@QAE@PAVCEngineSimulationBase@@@Z=@SharePointer@12")
#pragma comment(linker, "/alternatename:??0CEngineClothSimulationStaticMesh@@QAE@PBVC3DMeshInfo@@KPAVCEngineInternalPrimitiveStaticMesh@@@Z=@ConstructSimulation@20")
#pragma comment(linker, "/alternatename:??0CEnginePrimitiveSimulationInfo@@QAE@XZ=@ConstructInfo@4")
#pragma comment(linker, "/alternatename:?GPSimulationManager@NEngineInternal@@3PAVCEngineSimulationManager@@A=_g_manager")
struct CInfo { long RefCount; void (__fastcall *DeleteFunc)(void* data); void* Data; };
static int g_deleted[2]; static void* g_lastDeleted; static void* g_lastFreed;
void __cdecl operator delete(void* block) { ++g_deleted[1]; g_lastFreed = block; std::free(block); }
static void __fastcall DeleteData(void* data) { ++g_deleted[0]; g_lastDeleted = data; }
static CInfo* NewInfo(long references, void* data) { CInfo* info = (CInfo*)std::malloc(sizeof(CInfo)); info->RefCount = references; info->DeleteFunc = DeleteData; info->Data = data; return info; }
extern "C" void __fastcall InitialiseSimulation(void* self, void*, const void* info, const void* mesh);
extern "C" { void* g_manager = (void*)9; }
static char g_self[0x80], g_blocks[4][0x100]; static int g_news, g_made; static bool g_noMemory; static CInfo* g_infos[4];
struct COld { void** Table; long Users; }; static COld g_old; static void* g_oldTable[2];                 // a set that is there when the new one has been made
static void __fastcall WrongSlot(void*) { CHECK(!"slot 0"); }
static void __fastcall DeleteOld(void* self) { CHECK(self == &g_old && g_old.Users == 0); Log("old "); }
void* __cdecl operator new(size_t size) { Log("new%X ", size); if (g_noMemory && size != 0x14) return 0; return g_blocks[g_news++]; }
extern "C" void* __fastcall ConstructInfo(void* self) { CHECK(self == g_blocks[0]); Log("info "); if (g_old.Users) At<void*>(g_self, 0x64) = &g_old; return self; }
extern "C" void* __fastcall ConstructSimulation(void* self, void*, const void* info, unsigned long part, void* primitive)
{
    CHECK(self == g_blocks[g_news - 1] && info == (void*)5 && primitive == g_self); Log("simulation%d ", part); return self;
}
extern "C" void* __fastcall SharePointer(void* self, void*, void* data)
{
    At<void*>(self, 0) = data; At<CInfo*>(self, 4) = g_infos[g_made] = data ? NewInfo(1, data) : 0; Log("share%d ", data ? (int)((char*)data - g_blocks[0]) / 0x100 : -1); ++g_made; return self;
}
extern "C" void __fastcall AddSimulation(void* self, void*, unsigned long part, void* simulation)
{
    CHECK(self == g_blocks[0] && At<void*>(g_self, 0x64) == self); Log("add%d:%d ", part, At<void*>(simulation, 0) != 0);
    if (part == 1 && At<CInfo*>(simulation, 4)) ++At<CInfo*>(simulation, 4)->RefCount;                  // this one is kept
}
extern "C" void __fastcall AddSimulationInfo(void* self, void*, void* info, bool first, bool second) { CHECK(info == g_self + 0x64); Log("manager%d:%d:%d ", self, first, second); }
static char g_mesh[0xA0], g_parts[4][0xA0];
static void Run(int parts, bool slow)
{
    std::memset(g_self, 0, sizeof g_self); At<bool>(g_self, 0x60) = slow; At<bool>(g_self, 0x61) = !slow; g_news = g_made = 0; g_deleted[0] = g_deleted[1] = 0; ClearLog();
    At<long>(g_mesh, 0x90) = parts; At<void*>(g_mesh, 0x94) = g_parts;
    for (int i = 0; i < 4; ++i) { At<long>(g_parts[i], 0x20) = 40; At<long>(g_parts[i], 0x24) = i % 3 == 0 ? 40 : 44; At<long>(g_parts[i], 0x28) = 44; }
    InitialiseSimulation(g_self, 0, (void*)5, g_mesh);
    CHECK(At<void*>(g_self, 0x64) == g_blocks[0]);
}
int main()
{
    Run(4, true); CHECKLOG("new14 info newB4 simulation1 share1 add1:1 newB4 simulation2 share2 add2:1 manager9:0:1 ");
    CHECK(g_infos[0]->RefCount == 1 && g_deleted[0] == 1 && g_lastDeleted == g_blocks[2] && g_deleted[1] == 1 && g_lastFreed == g_infos[1]);
    InitialiseSimulation(g_self, 0, (void*)5, g_mesh); CHECKLOG("");                                     // it has its simulations already
    Run(0, false); CHECKLOG("new14 info manager9:0:0 ");
    Run(1, false); CHECKLOG("new14 info manager9:0:0 ");
    g_oldTable[0] = (void*)WrongSlot; g_oldTable[1] = (void*)DeleteOld; g_old.Table = g_oldTable;
    g_old.Users = 2; Run(0, false); CHECKLOG("new14 info manager9:0:0 "); CHECK(g_old.Users == 1);
    Run(0, false); CHECKLOG("new14 info old manager9:0:0 "); CHECK(g_old.Users == 0);
    g_noMemory = true;
    Run(2, false); CHECKLOG("new14 info newB4 share-1 add1:0 manager9:0:0 "); CHECK(g_deleted[0] == 0 && g_deleted[1] == 0);
    if (g_bad) { std::printf("00b9de90 FAIL\n"); return 1; }
    std::printf("00b9de90_TEST PASS\n");
    return 0;
}
