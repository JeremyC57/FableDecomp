// Behaviour test for 0x00C2A600: CResourceRegistry::ReleaseSound(sound)
// Counts from 3 down to 0: only the last reference destroys and frees.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, void* sound);
#pragma comment(linker, "/alternatename:@Function@12=?ReleaseSound@CResourceRegistry@@QAEXPAUCSoundResource@@@Z")
static char g_sound[0x14];
extern "C" void __fastcall Destroy(void* self) { CHECK(self == g_sound); Log("destroy"); }
void __cdecl operator delete(void* block) throw() { CHECK(block == g_sound); Log("free"); }
#pragma comment(linker, "/alternatename:??1CSoundResource@@QAE@XZ=@Destroy@4")
int main()
{
    for (long count = -1; count < 4; ++count) { At<long>(g_sound, 0x10) = count; Function(0, 0, g_sound); CHECK(At<long>(g_sound, 0x10) == count - 1); EXPECT(count == 1 ? "destroy free " : ""); }
    printf(g_fails ? "00c2a600_TEST FAIL\n" : "RENDER_PARITY_OK\n");
    return g_fails ? 1 : 0;
}
