// Behaviour test of 0x00412B00, the scalar deleting destructor of CUserProfileManager, run on the object of 0x0040CEC0, which writes it together with the class table.
// The destructor and operator delete are stand-ins. The function calls the destructor once with its object, then frees the object only if bit 0 of the flag is set, and returns the object.
#include <stdio.h>
#include <stdlib.h>
static int g_step, g_ended, g_freed; static void* g_endedWhat; static void* g_freedWhat;
void __cdecl operator delete(void* p) { g_freed = ++g_step; g_freedWhat = p; }
extern "C" void __fastcall EndObject(void* self) { g_ended = ++g_step; g_endedWhat = self; }
extern "C" void* __fastcall Subject(void* self, unsigned long, unsigned int flags);
int main()
{
    static const unsigned int flags[] = { 0, 1, 2, 3, 0xfffffffe, 0xffffffff, 0x100, 0x101 }; static char object[64]; int fails = 0;
    for (int i = 0; i < 8; ++i) {
        for (int k = 0; k < 64; ++k) object[k] = (char)(k + 1);
        g_step = g_ended = g_freed = 0; g_endedWhat = g_freedWhat = 0; void* self = object + 16;
        if (Subject(self, 0, flags[i]) != self) { ++fails; printf("flags %x: another result\n", flags[i]); }
        if (g_ended != 1 || g_endedWhat != self) { ++fails; printf("flags %x: the destructor is not the first call, or has another object\n", flags[i]); }
        if (flags[i] & 1 ? g_freed != 2 || g_freedWhat != self || g_step != 2 : g_step != 1) { ++fails; printf("flags %x: freed %d, %d calls\n", flags[i], g_freed, g_step); }
        for (int k = 0; k < 64; ++k) if (object[k] != (char)(k + 1)) { ++fails; printf("flags %x: byte %d is written\n", flags[i], k); break; }
    }
    printf(fails ? "FAIL\n" : "PASS_00412b00\n"); return fails != 0;
}
#pragma comment(linker, "/alternatename:@Subject@12=??_GCUserProfileManager@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CUserProfileManager@@UAE@XZ=@EndObject@4")
// The other names belong to functions of that file which this test does not call.
extern "C" void __cdecl Outside() { printf("a function outside the test was called\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Outside")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=_Outside")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=_Outside")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Outside")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=_Outside")
#pragma comment(linker, "/alternatename:?AddDeviceResetCallback@CDisplayManager@@QAEXPAVCDeviceResetCallback@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?EnumerateDisplayModes@CDisplayManager@@QAEXAAV?$CArray@VCDisplayModeDesc@@@@VC2DExtentsI@@1@Z=_Outside")
#pragma comment(linker, "/alternatename:?GFGetSystemManager@@YIPAVCSystemManager@@XZ=_Outside")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=_Outside")
#pragma comment(linker, "/alternatename:?Get@CStartupDefinitionManager@@SIAAV1@XZ=_Outside")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=_Outside")
#pragma comment(linker, "/alternatename:?OnPostDeviceReset@CUserProfileManager@@MAE_NXZ=_Outside")
#pragma comment(linker, "/alternatename:?OnPreDeviceReset@CUserProfileManager@@MAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_Outside")
#pragma comment(linker, "/alternatename:?SetDefaultValues@CUserProfileManager@@QAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?SetDefaultValuesForNewProfile@CUserProfileManager@@QAEXXZ=_Outside")
#pragma comment(linker, "/alternatename:?m_pNewFrontendGameComponent@CNewFrontendGameComponent@@0PAV1@A=_Outside")
