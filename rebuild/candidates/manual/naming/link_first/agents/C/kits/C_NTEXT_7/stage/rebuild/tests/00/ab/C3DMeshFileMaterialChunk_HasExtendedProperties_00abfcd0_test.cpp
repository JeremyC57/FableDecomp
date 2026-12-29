// Behaviour test for 0x00ABFCD0: C3DMeshFileMaterialChunk::HasExtendedProperties() const -- whether there is a sub-chunk of type MTLE
// The count is unsigned.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" bool __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?HasExtendedProperties@C3DMeshFileMaterialChunk@@QBE_NXZ")
static long g_chunk; static unsigned long g_count;
extern "C" unsigned long __fastcall Count(const void* self, void*, const char* type) { CHECK(self == &g_chunk && !strcmp(type, "MTLE")); Log("count"); return g_count; }
#pragma comment(linker, "/alternatename:?CountSubChunksOfType@CChunkedFileSuperChunk@@QBEKPBD@Z=@Count@12")
int main()
{
    static const unsigned long counts[] = { 0, 1, 2, 0x80000000, 0xFFFFFFFF }; for (int i = 0; i < 5; ++i) { g_count = counts[i]; CHECK(Function(&g_chunk) == (i != 0)); EXPECT("count "); }
    printf(g_fails ? "00abfcd0_TEST FAIL\n" : "HASEXT_OK\n");
    return g_fails ? 1 : 0;
}
