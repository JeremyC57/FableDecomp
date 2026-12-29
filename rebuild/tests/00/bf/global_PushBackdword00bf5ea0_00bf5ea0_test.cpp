// Behaviour test for 0x00BF5EA0 CArray<CWaterPatchMesh*>::push_back, linked with the object of the row.
// the pointer is stored at the end when there is room; a full vector hands it to _M_insert_overflow.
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

#pragma comment(linker, "/alternatename:@PushBack@12=?push_back@?$CArray@PAVCWaterPatchMesh@@@@QAEXABQAVCWaterPatchMesh@@@Z")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@PAVCWaterPatchMesh@@V?$allocator@PAVCWaterPatchMesh@@@std@@@std@@IAEXPAPAVCWaterPatchMesh@@ABQAV3@ABU__true_type@2@I_N@Z=@InsertOverflow@28")
struct CVector { char *Start, *Finish, *End; };
extern "C" void __fastcall PushBack(void* self, void*, const void* element);
static const void *g_self, *g_element; static void* g_end;
extern "C" void __fastcall InsertOverflow(void* self, void*, void* position, const void* element, const void* tag, unsigned int count, bool atEnd)
{
    CHECK(self == g_self && position == g_end && element == g_element && tag != 0); Log("overflow%d:%d ", count, atEnd);
}
int main()
{
    long data[4] = { -1, -1, -1, -1 }, element = 50; CVector v; v.Start = (char*)data; v.Finish = (char*)(data + 1); v.End = (char*)(data + 3);
    PushBack(&v, 0, &element); CHECKLOG(""); CHECK(v.Start == (char*)data && v.Finish == (char*)(data + 2) && v.End == (char*)(data + 3) && data[0] == -1 && data[1] == 50 && data[2] == -1);
    element = 51; PushBack(&v, 0, &element); CHECKLOG(""); CHECK(v.Finish == (char*)(data + 3) && data[1] == 50 && data[2] == 51 && data[3] == -1 && element == 51);
    g_self = &v; g_element = &element; g_end = data + 3;
    PushBack(&v, 0, &element); CHECKLOG("overflow1:1 "); CHECK(v.Finish == (char*)(data + 3) && data[3] == -1);
    v.Finish = 0; PushBack(&v, 0, &element); CHECKLOG(""); CHECK(v.Finish == (char*)4);          // placement new on a null pointer stores nothing
    if (g_bad) { std::printf("00bf5ea0 FAIL\n"); return 1; }
    std::printf("00bf5ea0_TEST PASS\n");
    return 0;
}
