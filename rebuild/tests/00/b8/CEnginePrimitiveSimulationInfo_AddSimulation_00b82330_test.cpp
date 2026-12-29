// Behaviour test for 0x00B82330 CEnginePrimitiveSimulationInfo::AddSimulation(unsigned long, const CCountedPointer<CEngineSimulationBase>&), linked with the object of the row.
// the array (+8) grows as far as the index, the new places are empty, the place of the index shares the
// simulation; what stood there is released.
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

#pragma comment(linker, "/alternatename:@AddSimulation@16=?AddSimulation@CEnginePrimitiveSimulationInfo@@QAEXKABV?$CCountedPointer@VCEngineSimulationBase@@@@@Z")
struct CInfo { long RefCount; void (__fastcall *DeleteFunc)(void* data); void* Data; };
static int g_deleted[2]; static void* g_lastDeleted; static void* g_lastFreed;
void __cdecl operator delete(void* block) { ++g_deleted[1]; g_lastFreed = block; std::free(block); }
static void __fastcall DeleteData(void* data) { ++g_deleted[0]; g_lastDeleted = data; }
static CInfo* NewInfo(long references, void* data) { CInfo* info = (CInfo*)std::malloc(sizeof(CInfo)); info->RefCount = references; info->DeleteFunc = DeleteData; info->Data = data; return info; }
struct CPointer { void* Data; CInfo* Info; };
extern "C" void __fastcall AddSimulation(void* self, void*, unsigned long index, const CPointer* simulation);
int main()
{
    struct { long Head[2]; CPointer *Start, *Finish, *End; long Tail; } self = { { 71, 72 }, 0, 0, 0, 73 };
    CPointer a, b, none = { 0, 0 };
    a.Data = (void*)11; a.Info = NewInfo(1, (void*)111); b.Data = (void*)22; b.Info = NewInfo(1, (void*)222);
    AddSimulation(&self, 0, 2, &a);
    CHECK(self.Finish - self.Start == 3 && self.Start[0].Data == 0 && self.Start[0].Info == 0 && self.Start[1].Data == 0 && self.Start[1].Info == 0);
    CHECK(self.Start[2].Data == (void*)11 && self.Start[2].Info == a.Info && a.Info->RefCount == 2 && g_deleted[0] == 0);
    AddSimulation(&self, 0, 0, &b);
    CHECK(self.Finish - self.Start == 3 && self.Start[0].Data == (void*)22 && b.Info->RefCount == 2 && self.Start[2].Info == a.Info && a.Info->RefCount == 2);
    AddSimulation(&self, 0, 0, &b);                                  // the same again
    CHECK(b.Info->RefCount == 2 && self.Start[0].Info == b.Info && g_deleted[0] == 0);
    AddSimulation(&self, 0, 2, &b);                                  // the first one goes, somebody else still has it
    CHECK(b.Info->RefCount == 3 && a.Info->RefCount == 1 && self.Start[2].Data == (void*)22 && self.Start[2].Info == b.Info && g_deleted[0] == 0);
    AddSimulation(&self, 0, 3, &a);
    CHECK(self.Finish - self.Start == 4 && a.Info->RefCount == 2 && self.Start[3].Data == (void*)11 && self.Start[0].Info == b.Info && self.Start[1].Info == 0 && self.Start[2].Info == b.Info && b.Info->RefCount == 3);
    CInfo* gone = a.Info; gone->RefCount = 1; g_deleted[1] = 0;      // only the array has it
    AddSimulation(&self, 0, 3, &none);
    CHECK(g_deleted[0] == 1 && g_lastDeleted == (void*)111 && g_deleted[1] == 1 && g_lastFreed == gone && self.Start[3].Data == 0 && self.Start[3].Info == 0);
    a.Info = NewInfo(1, (void*)111); AddSimulation(&self, 0, 4, &a); CHECK(self.Finish - self.Start == 5 && self.End > self.Finish && self.Start[4].Info == a.Info);
    AddSimulation(&self, 0, 1, &b); CHECK(self.Finish - self.Start == 5 && self.Start[1].Info == b.Info && b.Info->RefCount == 4 && self.Start[4].Info == a.Info && a.Info->RefCount == 2);   // room behind the end stays room
    CHECK(self.Head[0] == 71 && self.Head[1] == 72 && self.Tail == 73 && self.Finish - self.Start == 5 && self.End >= self.Finish);
    if (g_bad) { std::printf("00b82330 FAIL\n"); return 1; }
    std::printf("00b82330_TEST PASS\n");
    return 0;
}
