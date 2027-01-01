// Links the row's object: CCodaContext::CreateListener() and its unwind row 0x01215020. The place count at +0x74 decides: above 0 a free listener of the list at +0x44, -1 a new one, anything else error -9 (kept only when there is none yet, and
// reported). The listener is created (released again when that fails), a used place leaves the free chain, and the listener goes into the list. When the constructor breaks off, the memory is given back.
// The members of the list, of the listener and of the context are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const ListenerTable[];                                                // in the row's object
static char g_log[16]; static int g_logs = 0; static void Log(char c) { if (g_logs < 15) g_log[g_logs++] = c; g_log[g_logs] = 0; }
static int* g_nowhere = 0; static int Break() { *g_nowhere = 1; return 0; }                 // an exception, as a hardware fault
static unsigned long g_context[0x40], g_new[24]; static void* g_free = 0; static void* g_added = 0; static bool g_made = true, g_full = false, g_break = false; static long g_told = 0;
extern "C" long g_error; long g_error = 0; extern "C" unsigned long g_coda[0x40]; unsigned long g_coda[0x40];
extern "C" void* __cdecl CodaMake(size_t size) { Log('N'); CHECK(size == 0x4C); return g_full ? 0 : &g_new[2]; }
extern "C" void __cdecl CodaGive(void* p) { Log('F'); CHECK(p == &g_new[2]); }
extern "C" void* __fastcall ObjectMake(void* self, int) { Log('O'); CHECK(self == &g_new[2]); if (g_break) Break(); std::memset(self, 0x33, 0x4C); return self; }
extern "C" void* __fastcall GetFree(void* list, int) { Log('G'); CHECK(list == (char*)g_context + 0x44); return g_free; }
extern "C" void __fastcall RemoveFree(void* list, int) { Log('R'); CHECK(list == (char*)g_context + 0x44); }
extern "C" void __fastcall AddTo(void* list, int, void* what) { Log('A'); CHECK(list == (char*)g_context + 0x44); g_added = what; }
extern "C" bool __fastcall CreateIt(void* self, int) { Log('C'); CHECK(self == g_free || self == &g_new[2]); return g_made; }
extern "C" void __fastcall ReleaseIt(void* context, int, void* what) { Log('X'); CHECK(context == g_context && (what == g_free || what == &g_new[2])); }
static void __stdcall Tell(long error) { Log('T'); g_told = error; }
extern "C" void* __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?CreateListener@CCodaContext@@QAEPAVCCodaListener@@XZ")
#pragma comment(linker, "/alternatename:_ListenerTable=??_7CCodaListener@@6B@")
#pragma comment(linker, "/alternatename:_CodaMalloc=_CodaMake")
#pragma comment(linker, "/alternatename:_CodaFree=_CodaGive")
#pragma comment(linker, "/alternatename:?CODA_Error@@3HA=_g_error")
#pragma comment(linker, "/alternatename:?CODA@@3VCCodaContext@@A=_g_coda")
#pragma comment(linker, "/alternatename:??0CCodaObject@@QAE@XZ=@ObjectMake@8")
#pragma comment(linker, "/alternatename:?GetFree@CCodaObjectList@@QBEPAVCCodaObject@@XZ=@GetFree@8")
#pragma comment(linker, "/alternatename:?RemoveFree@CCodaObjectList@@QAEXXZ=@RemoveFree@8")
#pragma comment(linker, "/alternatename:?Add@CCodaObjectList@@QAEXPAVCCodaObject@@@Z=@AddTo@12")
#pragma comment(linker, "/alternatename:?Create@CCodaListener@@QAE_NXZ=@CreateIt@8")
#pragma comment(linker, "/alternatename:?ReleaseListener@CCodaContext@@QAEXPAVCCodaListener@@@Z=@ReleaseIt@12")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??1CCodaListener@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0CCoda2DSource@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0CCodaEAX@@QAE@_N@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCodaSource@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CCoda2DSource@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CCoda3DSource@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CCodaEnvironment@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?AllocateVoice@CCoda3DSource@@MAEHPBVCSalBuffer@@PAPAVCSalVoice@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Create@CCoda3DSource@@UAE_NI@Z=_Never")
#pragma comment(linker, "/alternatename:?Create@CCodaEAX@@QAEHXZ=_Never")
#pragma comment(linker, "/alternatename:?Create@CCodaEnvironment@@QAEHXZ=_Never")
#pragma comment(linker, "/alternatename:?Create@CSalContext@@SAHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@PAPAVCSalPlatform@@@Z=_Never")
#pragma comment(linker, "/alternatename:?CreateStatic@CCodaObjectList@@QAEXPAVCCodaObject@@II@Z=_Never")
#pragma comment(linker, "/alternatename:?GetEffectiveGain@CCoda3DSource@@UBEMXZ=_Never")
#pragma comment(linker, "/alternatename:?HasEAXHardwareSupport@CSalPlatform@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?Is3D@CCoda3DSource@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsCreated@CCodaSource@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?Release@CCodaEAX@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Release@CCodaSource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?ReleaseEnvironment@CCodaContext@@QAEXPAVCCodaEnvironment@@@Z=_Never")
#pragma comment(linker, "/alternatename:?ReleaseSource@CCodaContext@@QAEXPAVCCodaSource@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SetEQFilter@CCoda3DSource@@UAEXPBU_CEQFILTER@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SetLPFilter@CCoda3DSource@@UAEXPBU_CLPFILTER@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SetOutputConfig@CSalPlatform@@QAEHW4COUTPUTCONFIG@@H@Z=_Never")
#pragma comment(linker, "/alternatename:?SetValidSpeakers@CCodaContext@@AAEXW4COUTPUTCONFIG@@@Z=_Never")
#pragma comment(linker, "/alternatename:?g_SalCaps@@3U_CCAPS@@A=_Never")
static void* Run(long places) { g_logs = 0; g_log[0] = 0; g_added = &g_logs; g_context[0x74 / 4] = (unsigned long)places; return Row(g_context, 0); }
int main()
{
    int item[4], i, caught = 0; void* a = &item[1];
    g_free = a; CHECK(Run(1) == a && std::strcmp(g_log, "GCRA") == 0 && g_added == a); CHECK(Run(0x7FFFFFFF) == a && std::strcmp(g_log, "GCRA") == 0);
    g_made = false; CHECK(Run(3) == 0 && std::strcmp(g_log, "GCXRA") == 0 && g_added == 0); g_made = true; g_free = 0; CHECK(Run(1) == 0 && std::strcmp(g_log, "G") == 0); CHECK(g_error == 0);
    for (i = 0; i < 24; ++i) g_new[i] = 0x5A5A5A5A;
    CHECK(Run(-1) == &g_new[2] && std::strcmp(g_log, "NOCA") == 0 && g_added == &g_new[2]); for (i = 0; i < 24; ++i) CHECK(g_new[i] == (i < 2 || i > 20 ? 0x5A5A5A5A : i == 2 ? (unsigned long)ListenerTable : i == 20 ? 0x80000000 : 0x33333333));
    g_made = false; CHECK(Run(-1) == 0 && std::strcmp(g_log, "NOCXA") == 0 && g_added == 0); g_made = true; g_full = true; CHECK(Run(-1) == 0 && std::strcmp(g_log, "N") == 0); g_full = false;
    g_error = 0; g_coda[0x7C / 4] = 0; CHECK(Run(0) == 0 && g_log[0] == 0 && g_error == -9);
    g_error = 0; g_coda[0x7C / 4] = (unsigned long)Tell; CHECK(Run(-2) == 0 && std::strcmp(g_log, "T") == 0 && g_told == -9 && g_error == -9); g_error = 5; CHECK(Run(0) == 0 && g_log[0] == 0 && g_error == 5);
    g_break = true; __try { Run(-1); } __except (1) { ++caught; } CHECK(caught == 1 && std::strcmp(g_log, "NOF") == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("01215020_TEST PASS\n");
    return 0;
}
