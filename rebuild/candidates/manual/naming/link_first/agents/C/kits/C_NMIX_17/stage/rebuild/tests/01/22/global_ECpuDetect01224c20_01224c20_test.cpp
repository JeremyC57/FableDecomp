// Behaviour test for 0x01224C20: the initializer of the static cpuInfo -- looks the processor up at start unless that has been done
// The program start runs it; then the start table is run again in both states of the flag.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" { bool g_ready; int g_calls; }
#pragma comment(linker, "/alternatename:?m_bInitialized@CSalCpuInfo@@0_NA=_g_ready")
extern "C" void __cdecl Detect() { ++g_calls; g_ready = true; }
#pragma comment(linker, "/alternatename:?Initialize@CSalCpuInfo@@CAXXZ=_Detect")
typedef void (__cdecl* Initializer)(); extern "C" { extern Initializer __xc_a[], __xc_z[]; }                       // the table of initializers of the C library
static void RunTable() { for (Initializer* p = __xc_a; p < __xc_z; ++p) if (*p) (*p)(); }
extern "C" void __fastcall Construct(void* self);
#pragma comment(linker, "/alternatename:@Construct@4=??0CSalCpuInfo@@QAE@XZ")                 // the constructor, a function of the same object
int main()
{
    CHECK(g_calls == 1 && g_ready); RunTable(); CHECK(g_calls == 1); g_ready = false; RunTable(); CHECK(g_calls == 2 && g_ready);
    char object; Construct(&object); CHECK(g_calls == 2); g_ready = false; Construct(&object); CHECK(g_calls == 3 && g_ready);
    printf(g_fails ? "01224c20_TEST FAIL\n" : "01224c20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
