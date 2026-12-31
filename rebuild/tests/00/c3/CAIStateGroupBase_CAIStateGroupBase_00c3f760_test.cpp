// Links the row's object: CSalSw2DVoice::CSalSw2DVoice() and its unwind row 0x01215220. The voice base first, then the class's vtable and the mix buffer at +0x1F0; when the buffer's constructor breaks off, the unwind code
// destroys the CSalSwVoice part of this voice. The two constructors are bound here, the destructor is watched through its base destructor.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // in the row's object
static unsigned long g_mem[0x200]; static char g_log[8]; static int g_logs = 0; static bool g_break = false; static void Log(char c) { if (g_logs < 7) g_log[g_logs++] = c; g_log[g_logs] = 0; }
static int* g_nowhere = 0; static int Break() { *g_nowhere = 1; return 0; }                 // an exception, as a hardware fault
extern "C" void* __fastcall BaseMake(unsigned long* self, int) { CHECK(self == &g_mem[2]); Log('B'); self[0] = 0x33333333; return self; }
extern "C" void* __fastcall BufferMake(unsigned long* self, int) { CHECK(self == &g_mem[2 + 0x7C] && g_mem[2] == (unsigned long)OwnTable); Log('M'); if (g_break) Break(); return self; }
extern "C" void __fastcall BaseGone(unsigned long* self, int) { CHECK(self == &g_mem[2]); Log('G'); }
extern "C" void* __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??0CSalSw2DVoice@@QAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CSalSw2DVoice@@6B@")
#pragma comment(linker, "/alternatename:??0CSalSwBaseVoice@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:??0CSalSwBuffer@@QAE@XZ=@BufferMake@8")
#pragma comment(linker, "/alternatename:??1CSalSwBaseVoice@@UAE@XZ=@BaseGone@8")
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
#pragma comment(linker, "/alternatename:?MixChannel@CSalSw2DVoice@@MAEXAAVCSalSwBuffer@@II@Z=_Never")
#pragma comment(linker, "/alternatename:?MixReverbInput@CSalSw2DVoice@@MAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z=_Never")
#pragma comment(linker, "/alternatename:?InitParams@CSalSw2DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z=_Never")
#pragma comment(linker, "/alternatename:?InitPlay@CSalSw2DVoice@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Create@CSalSw2DVoice@@UAEHPBVCCodaSource@@@Z=_Never")
#pragma comment(linker, "/alternatename:??1CSalSw2DVoice@@UAE@XZ=_Never")
int main()
{
    int i, caught = 0; for (i = 0; i < 0x200; ++i) g_mem[i] = 0x5A5A5A5A;
    CHECK(Row(&g_mem[2], 0) == &g_mem[2] && std::strcmp(g_log, "BM") == 0); for (i = 0; i < 0x200; ++i) CHECK(g_mem[i] == (i == 2 ? (unsigned long)OwnTable : 0x5A5A5A5A));
    g_logs = 0; g_break = true; __try { Row(&g_mem[2], 0); } __except (1) { ++caught; } CHECK(caught == 1 && std::strcmp(g_log, "BMG") == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00c3f760_TEST PASS\n");
    return 0;
}
