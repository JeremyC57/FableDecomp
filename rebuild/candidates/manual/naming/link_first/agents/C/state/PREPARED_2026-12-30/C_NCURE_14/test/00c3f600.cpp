// Links the row's object: CSalSwVoice::CSalSwVoice(). The base constructor (bound here), then the class's vtable; nothing else.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // in the row's object
static int g_bases = 0; extern "C" void* __fastcall BaseMake(void* self, int) { ++g_bases; std::memset(self, 0x33, 16); return self; }
extern "C" void* __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??0CSalSwVoice@@QAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CSalSwVoice@@6B@")
#pragma comment(linker, "/alternatename:??0CSalSwBaseVoice@@QAE@XZ=@BaseMake@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:_CodaFree=_Never")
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
#pragma comment(linker, "/alternatename:??1CSalSwBaseVoice@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?MixChannel@CSalSw2DVoice@@MAEXAAVCSalSwBuffer@@II@Z=_Never")
#pragma comment(linker, "/alternatename:?MixReverbInput@CSalSw2DVoice@@MAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z=_Never")
#pragma comment(linker, "/alternatename:?InitParams@CSalSw2DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z=_Never")
#pragma comment(linker, "/alternatename:?InitPlay@CSalSw2DVoice@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Create@CSalSw2DVoice@@UAEHPBVCCodaSource@@@Z=_Never")
#pragma comment(linker, "/alternatename:??0CSalSwBuffer@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CSalSw2DVoice@@UAE@XZ=_Never")
int main()
{
    unsigned long mem[8]; int i; for (i = 0; i < 8; ++i) mem[i] = 0x5A5A5A5A; CHECK(Row(&mem[2], 0) == &mem[2] && g_bases == 1);
    for (i = 0; i < 8; ++i) CHECK(mem[i] == (i < 2 || i > 5 ? 0x5A5A5A5A : i == 2 ? (unsigned long)OwnTable : 0x33333333));
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00c3f600_TEST PASS\n");
    return 0;
}
