// Behaviour test for 0x00BF5FE0 CArray<std::pair<C3DBoundingBox, CWaterPatchMesh*> >::push_back, linked with the object of the row.
// the 28 bytes are built at the end when there is room; a full vector hands the element to _M_insert_overflow.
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

#pragma comment(linker, "/alternatename:@PushBack@12=?push_back@?$CArray@U?$pair@VC3DBoundingBox@@PAVCWaterPatchMesh@@@std@@@@QAEXABU?$pair@VC3DBoundingBox@@PAVCWaterPatchMesh@@@std@@@Z")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@U?$pair@VC3DBoundingBox@@PAVCWaterPatchMesh@@@std@@V?$allocator@U?$pair@VC3DBoundingBox@@PAVCWaterPatchMesh@@@std@@@2@@std@@IAEXPAU?$pair@VC3DBoundingBox@@PAVCWaterPatchMesh@@@2@ABU32@ABU__false_type@2@I_N@Z=@InsertOverflow@28")
struct CVector { char *Start, *Finish, *End; };
extern "C" void __fastcall PushBack(void* self, void*, const void* element);
static const void *g_self, *g_element; static void* g_end;
extern "C" void __fastcall InsertOverflow(void* self, void*, void* position, const void* element, const void* tag, unsigned int count, bool atEnd)
{
    CHECK(self == g_self && position == g_end && element == g_element && tag != 0); Log("overflow%d:%d ", count, atEnd);
}
int main()
{
    long data[21], element[7]; int i;
    for (i = 0; i < 21; ++i) data[i] = -1;
    for (i = 0; i < 7; ++i) element[i] = 50 + i;
    CVector v; v.Start = (char*)data; v.Finish = (char*)(data + 7); v.End = (char*)(data + 14);
    PushBack(&v, 0, element); CHECKLOG("");
    CHECK(v.Start == (char*)data && v.Finish == (char*)(data + 14) && v.End == (char*)(data + 14) && data[6] == -1 && data[14] == -1);
    for (i = 0; i < 7; ++i) CHECK(data[7 + i] == 50 + i && element[i] == 50 + i);
    g_self = &v; g_element = element; g_end = data + 14;
    PushBack(&v, 0, element); CHECKLOG("overflow1:1 ");
    CHECK(v.Finish == (char*)(data + 14) && data[14] == -1);
    v.Finish = 0; PushBack(&v, 0, element); CHECKLOG(""); CHECK(v.Finish == (char*)28);          // placement new on a null pointer builds nothing
    if (g_bad) { std::printf("00bf5fe0 FAIL\n"); return 1; }
    std::printf("00bf5fe0_TEST PASS\n");
    return 0;
}
