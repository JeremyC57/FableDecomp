// Links the row's object: the scalar deleting destructor of CSalSwVoice. The destructor (bound here), then CodaFree for the object when bit 0 of the flags is set; the object's address comes back.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[8]; static int g_logs = 0; static void* g_who[8]; static void Log(char c, void* p) { g_log[g_logs] = c; g_who[g_logs++] = p; g_log[g_logs] = 0; }
extern "C" void __fastcall Destroy(void* self, int) { Log('D', self); }
extern "C" void __cdecl Give(void* p) { Log('F', p); }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GCSalSwVoice@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CSalSwBaseVoice@@UAE@XZ=@Destroy@8")
#pragma comment(linker, "/alternatename:_CodaFree=_Give")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?StartRunOut@CSalSwBaseVoice@@MAEX_J@Z=_Never")
#pragma comment(linker, "/alternatename:?MixChannel@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@II@Z=_Never")
#pragma comment(linker, "/alternatename:?MixReverbInput@CSalSwBaseVoice@@MAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z=_Never")
#pragma comment(linker, "/alternatename:?Mix@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@I_N@Z=_Never")
#pragma comment(linker, "/alternatename:?ConvertFormat@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@PBXII@Z=_Never")
#pragma comment(linker, "/alternatename:?InitParams@CSalSwBaseVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPlatformBufferEnd@CSalSwBaseVoice@@MAEIXZ=_Never")
#pragma comment(linker, "/alternatename:?GetPlatformBufferLoopStart@CSalSwBaseVoice@@MAEIXZ=_Never")
#pragma comment(linker, "/alternatename:?GetPlatformObjectSize@CSalSwBaseVoice@@MAEIXZ=_Never")
#pragma comment(linker, "/alternatename:?SetPlayBuffer@CSalSwBaseVoice@@MAEXABVCSalBuffer@@_N@Z=_Never")
#pragma comment(linker, "/alternatename:?InitPlay@CSalSwBaseVoice@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?EAXGet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z=_Never")
#pragma comment(linker, "/alternatename:?EAXSet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z=_Never")
#pragma comment(linker, "/alternatename:?SetPlayCursor@CSalSwBaseVoice@@UAEXI@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPlayCursor@CSalSwBaseVoice@@UBEIXZ=_Never")
#pragma comment(linker, "/alternatename:?ReleaseEnvelopes@CSalBaseVoice@@UAEX_J@Z=_Never")
#pragma comment(linker, "/alternatename:?Stop@CSalSwBaseVoice@@UAE_N_J@Z=_Never")
#pragma comment(linker, "/alternatename:?Resume@CSalBaseVoice@@UAEI_J@Z=_Never")
#pragma comment(linker, "/alternatename:?Update@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z=_Never")
#pragma comment(linker, "/alternatename:?PlayQueue@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z=_Never")
#pragma comment(linker, "/alternatename:?PlayBuffer@CSalBaseVoice@@UAEIPBVCCodaSource@@@Z=_Never")
#pragma comment(linker, "/alternatename:?IsCreated@CSalVoice@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?Is3D@CSalVoice@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsSoftware@CSalSwBaseVoice@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?SetBuffer@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Release@CSalSwBaseVoice@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Create@CSalSwBaseVoice@@UAEHPBVCCodaSource@@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CSalSwBaseVoice@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?MixChannel@CSalSw2DVoice@@MAEXAAVCSalSwBuffer@@II@Z=_Never")
#pragma comment(linker, "/alternatename:?MixReverbInput@CSalSw2DVoice@@MAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z=_Never")
#pragma comment(linker, "/alternatename:?InitParams@CSalSw2DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z=_Never")
#pragma comment(linker, "/alternatename:?InitPlay@CSalSw2DVoice@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Create@CSalSw2DVoice@@UAEHPBVCCodaSource@@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CSalSwBuffer@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CSalSw2DVoice@@UAE@XZ=_Never")
int main()
{
    int object[4], f; static const unsigned int flags[6] = { 0, 1, 2, 3, 0x100, 0xFFFFFFFF };
    for (f = 0; f < 6; ++f) { bool freed = (flags[f] & 1) != 0; g_logs = 0; CHECK(Row(&object[1], 0, flags[f]) == &object[1]); CHECK(std::strcmp(g_log, freed ? "DF" : "D") == 0 && g_who[0] == &object[1] && (!freed || g_who[1] == &object[1])); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_00c3f640_TEST PASS\n");
    return 0;
}
