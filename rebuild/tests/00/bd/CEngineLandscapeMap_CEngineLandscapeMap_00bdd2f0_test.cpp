// Behaviour test for 0x00BDD2F0 CEngineLandscapeMap::CEngineLandscapeMap(const CEngineMap*, long), linked with the object of the row.
// the palette stands over the first graphic bank, the grid counts patches of 16 units, all else is empty.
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

#pragma comment(linker, "/alternatename:@Construct@16=??0CEngineLandscapeMap@@QAE@PBVCEngineMap@@J@Z")
#pragma comment(linker, "/alternatename:??0CEngineTexturePalette@@QAE@PBVCGraphicDataBank@@_NK@Z=@ConstructPalette@20")
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_g_resources")
#pragma comment(linker, "/alternatename:?GPEngineDef@NEngineInternal@@3PBVCEngineDef@@B=_g_definition")
extern "C" void __cdecl Unused() { std::printf("a call that does not belong here\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?Verify@CMovableResource@@UBEKXZ=_Unused")
#pragma comment(linker, "/alternatename:?CanRelocateData@CMovableResource@@UBE_NJ@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?CanRelocateData@CEngineLandscapeMap@@EBE_NJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?RelocateData@CEngineLandscapeMap@@EAEXJPAX0J@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CEngineLandscapeMap@@UAE@XZ=_Unused")
struct CInfo { long RefCount; void (__fastcall *DeleteFunc)(void* data); void* Data; };
static int g_deleted[2]; static void* g_lastDeleted; static void* g_lastFreed;
void __cdecl operator delete(void* block) { ++g_deleted[1]; g_lastFreed = block; std::free(block); }
static void __fastcall DeleteData(void* data) { ++g_deleted[0]; g_lastDeleted = data; }
static CInfo* NewInfo(long references, void* data) { CInfo* info = (CInfo*)std::malloc(sizeof(CInfo)); info->RefCount = references; info->DeleteFunc = DeleteData; info->Data = data; return info; }
extern "C" void* __fastcall Construct(void* self, void*, const void* map, long flags);
static char g_resourceData[0x960], g_definitionData[0x80], g_self[0x64]; static CInfo* g_info; extern "C" { void *g_resources = g_resourceData, *g_definition = g_definitionData; }
extern "C" void* __fastcall ConstructPalette(void* self, void*, const void* bank, bool retail, unsigned long texture)
{
    CHECK(self == g_self + 0x40 && At<long>(g_self, 0x18) == 0 && At<long>(g_self, 0x1C) == 0 && At<long>(g_self, 0x38) == 0 && At<long>(g_self, 0x3C) == 0);
    Log("palette%d:%d:%d ", bank, retail, texture); At<CInfo*>(g_self, 0x1C) = g_info; At<long>(g_self, 0x18) = 77; return self;     // g_info: a file entry that the constructor has to let go
}
static void Run(unsigned short width, unsigned short height, long flags)
{
    static char map[0x80]; std::memset(map, 0x77, sizeof map); At<unsigned short>(map, 0x5C) = width; At<unsigned short>(map, 0x5E) = height;
    std::memset(g_self, 0xCC, sizeof g_self); g_deleted[0] = g_deleted[1] = 0;
    CHECK(Construct(g_self, 0, map, flags) == g_self);
    CHECKLOG("palette31:0:32 ");
    CHECK(At<void*>(g_self, 0x14) == map && At<long>(g_self, 0x58) == flags && At<long>(g_self, 0xC) == width / 16 && At<long>(g_self, 0x10) == height / 16);
    CHECK(At<long>(g_self, 4) == 0 && At<long>(g_self, 8) == 0 && At<long>(g_self, 0x18) == 0 && At<long>(g_self, 0x1C) == 0 && At<long>(g_self, 0x20) == 0);
    CHECK(At<long>(g_self, 0x2C) == 0 && At<long>(g_self, 0x30) == 0 && At<long>(g_self, 0x34) == 0 && At<long>(g_self, 0x38) == 0 && At<long>(g_self, 0x3C) == 0);
    CHECK(At<long>(g_self, 0x24) == (long)0xCCCCCCCC && At<long>(g_self, 0x28) == (long)0xCCCCCCCC && At<long>(g_self, 0x54) == (long)0xCCCCCCCC && At<long>(g_self, 0x5C) == (long)0xCC000000 && At<long>(g_self, 0x60) == (long)0xCCCCCCCC);
    CHECK(At<void*>(g_self, 0) != 0 && At<long>(g_self, 0) != (long)0xCCCCCCCC);
}
int main()
{
    At<long>(g_resourceData, 0x954) = 31; At<long>(g_resourceData, 0x950) = 30; At<long>(g_resourceData, 0x958) = 33; At<long>(g_definitionData, 0x78) = 32; At<long>(g_definitionData, 0x7C) = 34;
    Run(256, 512, 3); Run(0xFFFF, 0x8001, 0x12345678); Run(15, 31, 0); CHECK(g_deleted[0] == 0 && g_deleted[1] == 0);
    CInfo* info = g_info = NewInfo(2, (void*)81);
    Run(16, 16, 1); CHECK(info->RefCount == 1 && g_deleted[0] == 0 && g_deleted[1] == 0);
    Run(16, 16, 1); CHECK(g_deleted[0] == 1 && g_lastDeleted == (void*)81 && g_deleted[1] == 1 && g_lastFreed == info);
    if (g_bad) { std::printf("00bdd2f0 FAIL\n"); return 1; }
    std::printf("00bdd2f0_TEST PASS\n");
    return 0;
}
