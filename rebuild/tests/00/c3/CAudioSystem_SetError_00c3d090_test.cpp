// Behaviour test for 0x00C3D090 CCodaContext::SetError: links the row's object. The first error stays; the callback (+0x7C) hears of it after it was written down. A later error changes nothing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CCoda2DSource@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0CCodaEAX@@QAE@_N@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCodaObject@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0CCodaSource@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CCoda2DSource@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CCoda3DSource@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CCodaEnvironment@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CCodaListener@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?Add@CCodaObjectList@@QAEXPAVCCodaObject@@@Z=_Never")
#pragma comment(linker, "/alternatename:?AllocateVoice@CCoda3DSource@@MAEHPBVCSalBuffer@@PAPAVCSalVoice@@@Z=_Never")
#pragma comment(linker, "/alternatename:?CODA@@3VCCodaContext@@A=_Never")
#pragma comment(linker, "/alternatename:?CODA_Error@@3HA=_g_error")
#pragma comment(linker, "/alternatename:?Create@CCoda3DSource@@UAE_NI@Z=_Never")
#pragma comment(linker, "/alternatename:?Create@CCodaEAX@@QAEHXZ=_Never")
#pragma comment(linker, "/alternatename:?Create@CCodaEnvironment@@QAEHXZ=_Never")
#pragma comment(linker, "/alternatename:?Create@CCodaListener@@QAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?Create@CSalContext@@SAHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@PAPAVCSalPlatform@@@Z=_Never")
#pragma comment(linker, "/alternatename:?CreateStatic@CCodaObjectList@@QAEXPAVCCodaObject@@II@Z=_Never")
#pragma comment(linker, "/alternatename:?GetEffectiveGain@CCoda3DSource@@UBEMXZ=_Never")
#pragma comment(linker, "/alternatename:?GetFree@CCodaObjectList@@QBEPAVCCodaObject@@XZ=_Never")
#pragma comment(linker, "/alternatename:?HasEAXHardwareSupport@CSalPlatform@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?Is3D@CCoda3DSource@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsCreated@CCodaSource@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?Release@CCodaEAX@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Release@CCodaSource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?ReleaseEnvironment@CCodaContext@@QAEXPAVCCodaEnvironment@@@Z=_Never")
#pragma comment(linker, "/alternatename:?ReleaseListener@CCodaContext@@QAEXPAVCCodaListener@@@Z=_Never")
#pragma comment(linker, "/alternatename:?ReleaseSource@CCodaContext@@QAEXPAVCCodaSource@@@Z=_Never")
#pragma comment(linker, "/alternatename:?RemoveFree@CCodaObjectList@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?SetEQFilter@CCoda3DSource@@UAEXPBU_CEQFILTER@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SetLPFilter@CCoda3DSource@@UAEXPBU_CLPFILTER@@@Z=_Never")
#pragma comment(linker, "/alternatename:?SetOutputConfig@CSalPlatform@@QAEHW4COUTPUTCONFIG@@H@Z=_Never")
#pragma comment(linker, "/alternatename:?SetValidSpeakers@CCodaContext@@AAEXW4COUTPUTCONFIG@@@Z=_Never")
#pragma comment(linker, "/alternatename:?g_SalCaps@@3U_CCAPS@@A=_Never")
#pragma comment(linker, "/alternatename:_CodaFree=_Never")
#pragma comment(linker, "/alternatename:_CodaMalloc=_Never")
#pragma comment(linker, "/alternatename:@Row@12=?SetError@CCodaContext@@QAEXH@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static char g_self[0x100]; static int g_calls, g_heard; extern "C" { int g_error; }
static void __stdcall Callback(int error) { ++g_calls; g_heard = error; WANT(g_error == error); }
extern "C" void __fastcall Row(void* self, int, int error);
int main()
{
    for (int before = -1; before < 3; ++before) for (int error = -2; error < 4; ++error) for (int call = 0; call < 2; ++call) {
        g_error = before; g_calls = 0; g_heard = 99; memset(g_self, 0x44, sizeof g_self); At<void*>(g_self, 0x7C) = call ? (void*)Callback : 0; Row(g_self, 0, error);
        bool first = before == 0; WANT(g_error == (first ? error : before)); WANT(g_calls == (first && call)); WANT(g_heard == (first && call ? error : 99)); for (int i = 0; i < 0x100; ++i) if (i < 0x7C || i > 0x7F) WANT(g_self[i] == 0x44);
    }
    printf(g_bad ? "00c3d090_TEST FAIL\n" : "00c3d090_TEST PASS\n");
    return g_bad ? 1 : 0;
}
