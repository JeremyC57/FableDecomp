// Behaviour test for 0x00707930: CTCHeroAttachableAppearanceModifiers::UploadChangesToGraphics() -- once after a change: the hidden modifiers, the hidden materials, the graphics, and the graphic appearance is told
// All 256 values of the flag byte; only the bit of the change goes, before the first call.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?AddAppearanceModifier@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=_Unused")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?UploadChangesToGraphics@CTCHeroAttachableAppearanceModifiers@@QAEXXZ")
static char g_self[0x50], g_thing[0x80], g_graphic[4];
extern "C" void __fastcall HiddenModifiers(void* self) { CHECK(self == g_self && !(g_self[0x14] & 1)); Log("modifiers"); }
extern "C" void __fastcall HiddenMaterials(void* self) { CHECK(self == g_self); Log("materials"); }
extern "C" void __fastcall Graphics(void* self) { CHECK(self == g_self); Log("graphics"); }
extern "C" void __fastcall SetChanged(void* graphic, void*, unsigned long flags) { CHECK(graphic == g_graphic && flags == 15); Log("changed"); }
#pragma comment(linker, "/alternatename:?UpdateHiddenModifiers@CTCHeroAttachableAppearanceModifiers@@AAEXXZ=@HiddenModifiers@4")
#pragma comment(linker, "/alternatename:?UpdateHiddenMaterials@CTCHeroAttachableAppearanceModifiers@@AAEXXZ=@HiddenMaterials@4")
#pragma comment(linker, "/alternatename:?UpdateGraphics@CTCHeroAttachableAppearanceModifiers@@AAEXXZ=@Graphics@4")
#pragma comment(linker, "/alternatename:?SetAsChanged@CTCGraphicAppearance@NGraphicAppearance@@QAEXK@Z=@SetChanged@12")
int main()
{
    for (int flags = 0; flags < 256; ++flags) { memset(g_self, 0x5A, sizeof g_self); At<void*>(g_self, 4) = g_thing; At<void*>(g_thing, 0x64) = g_graphic; g_self[0x14] = (char)flags; char want[sizeof g_self]; memcpy(want, g_self, sizeof want); want[0x14] = (char)(flags & 0xFE); Function(g_self); EXPECT(flags & 1 ? "modifiers materials graphics changed " : ""); CHECK(!memcmp(want, g_self, sizeof want)); }
    printf(g_fails ? "00707930_TEST FAIL\n" : "00707930_TEST PASS\n");
    return g_fails ? 1 : 0;
}
