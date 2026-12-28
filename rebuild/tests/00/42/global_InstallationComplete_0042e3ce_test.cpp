// Behaviour test for 0x0042E3CE: InstallationComplete() -- true without a file installer, or when it has finished copying
// The whole register is compared, as Fable.exe clears it. Without an installer nothing is called.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" unsigned long __fastcall Function();
#pragma comment(linker, "/alternatename:@Function@0=?InstallationComplete@@YI_NXZ")
static char g_installer[4]; extern "C" { void* g_class[2]; } static bool g_complete;
extern "C" void* __fastcall Get() { Log("get"); return g_installer; }
extern "C" bool __fastcall IsComplete(void* installer) { Log("complete?"); CHECK(installer == g_installer); return g_complete; }
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingleton@VCFileInstaller@@@@0V?$CCountedPointer@VCFileInstaller@@@@A=_g_class")
#pragma comment(linker, "/alternatename:?Get@?$CTBaseSingleton@VCFileInstaller@@@@SIAAVCFileInstaller@@XZ=@Get@0")
#pragma comment(linker, "/alternatename:?IsComplete@CFileInstaller@@QBE_NXZ=@IsComplete@4")
int main()
{
    for (int k = 0; k < 4; ++k) { g_class[0] = k & 1 ? g_installer : 0; g_class[1] = 0; g_complete = (k & 2) != 0; CHECK(Function() == (unsigned long)(!(k & 1) || g_complete)); EXPECT(k & 1 ? "get complete? " : ""); }
    printf(g_fails ? "0042e3ce_TEST FAIL\n" : "0042e3ce_TEST PASS\n");
    return g_fails ? 1 : 0;
}
