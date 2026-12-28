// Behaviour test for 0x00C55660: the deleting destructor of CSalSw3DVoice
// It links the row's own object. Expected from the code of Fable.exe: the destructor runs once; the memory is given back only when bit 0 of the flags is set; the object is returned.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* object, void* edx, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCSalSw3DVoice@@UAEPAXI@Z")
extern "C" void __fastcall Destroy(void* p) { Say("voice", p); }
#pragma comment(linker, "/alternatename:??1CSalSw3DVoice@@UAE@XZ=@Destroy@4")
extern "C" void __cdecl CodaFree(void* p) { Say("delete", p); }
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCCodaObjectBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?StartRunOut@CSalSwBaseVoice@@MAEX_J@Z=_Unused")
#pragma comment(linker, "/alternatename:?MixChannel@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@II@Z=_Unused")
#pragma comment(linker, "/alternatename:?MixReverbInput@CSalSwBaseVoice@@MAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z=_Unused")
#pragma comment(linker, "/alternatename:?Mix@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@I_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConvertFormat@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@PBXII@Z=_Unused")
#pragma comment(linker, "/alternatename:?InitParams@CSalSwBaseVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetPlatformBufferEnd@CSalSwBaseVoice@@MAEIXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPlatformBufferLoopStart@CSalSwBaseVoice@@MAEIXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPlatformObjectSize@CSalSwBaseVoice@@MAEIXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetPlayBuffer@CSalSwBaseVoice@@MAEXABVCSalBuffer@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?InitPlay@CSalSwBaseVoice@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EAXGet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z=_Unused")
#pragma comment(linker, "/alternatename:?EAXSet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPlayCursor@CSalSwBaseVoice@@UAEXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetPlayCursor@CSalSwBaseVoice@@UBEIXZ=_Unused")
#pragma comment(linker, "/alternatename:?ReleaseEnvelopes@CSalBaseVoice@@UAEX_J@Z=_Unused")
#pragma comment(linker, "/alternatename:?Stop@CSalSwBaseVoice@@UAE_N_J@Z=_Unused")
#pragma comment(linker, "/alternatename:?Resume@CSalBaseVoice@@UAEI_J@Z=_Unused")
#pragma comment(linker, "/alternatename:?Update@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayQueue@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayBuffer@CSalBaseVoice@@UAEIPBVCCodaSource@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsCreated@CSalVoice@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Is3D@CSalVoice@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSoftware@CSalSwBaseVoice@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetBuffer@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Release@CSalSwBaseVoice@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Create@CSalSwBaseVoice@@UAEHPBVCCodaSource@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCSalSwVoice@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CSalSwBaseVoice@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CSalSwBaseVoice@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?StartRunOut@CSalSw3DVoice@@UAEX_J@Z=_Unused")
#pragma comment(linker, "/alternatename:?MixChannel@CSalSw3DVoice@@UAEXAAVCSalSwBuffer@@II@Z=_Unused")
#pragma comment(linker, "/alternatename:?MixReverbInput@CSalSw3DVoice@@UAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z=_Unused")
#pragma comment(linker, "/alternatename:?Mix@CSalSw3DVoice@@UAEXAAVCSalSwBuffer@@I_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?InitParams@CSalSw3DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Is3D@CSalSw3DVoice@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Create@CSalSw3DVoice@@UAEHPBVCCodaSource@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CSalIIRFilter@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CSalSwBuffer@@QAE@XZ=_Unused")
int main()
{
    g_on = true;
    for (unsigned int flags = 0; flags < 6; ++flags) { CHECK(Function(g_object, 0, flags) == g_object); EXPECT((flags & 1) ? "voice@0 delete@0 " : "voice@0 "); }
    for (int i = 0; i < (int)sizeof g_object; ++i) CHECK(!g_object[i]);
    g_on = false;
    printf(g_fails ? "00c55660_TEST FAIL\n" : "CLandscapeBackgroundPatch_00c55660_TEST PASS\n");
    return g_fails ? 1 : 0;
}
