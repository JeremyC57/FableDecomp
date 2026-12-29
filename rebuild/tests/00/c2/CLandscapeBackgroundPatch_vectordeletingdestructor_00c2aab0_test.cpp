// Behaviour test for 0x00C2AAB0: the deleting destructor of CSoundResource
// Flags 0 to 3: the destructor always, the block only with bit 0; the call returns the object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void* __fastcall Function(void* self, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCSoundResource@@QAEPAXI@Z")
static char g_sound[0x14];
extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_sound); Log("destroy"); }
void __cdecl operator delete(void* block) throw() { CHECK(block == g_sound); Log("free"); }
#pragma comment(linker, "/alternatename:??1CSoundResource@@QAE@XZ=@Destroy@4")
int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) { CHECK(Function(g_sound, 0, flags) == g_sound); EXPECT(flags & 1 ? "destroy free " : "destroy "); }
    printf(g_fails ? "00c2aab0_TEST FAIL\n" : "PASS_00c2aab0\n");
    return g_fails ? 1 : 0;
}
