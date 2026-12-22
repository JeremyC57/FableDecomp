// CAudioResources::~CAudioResources() -- this class's vtable (0x012B3290), then the three resources at +0x10, +0xc and +8 released through their own `__stdcall` free functions and cleared
// Leaf: ??1CAudioResources@@QAE@XZ
// Name (run ares, R-NFB20-2 (b), 2026-12-09; was ??1CTripleResource_00c1c230@@QAE@XZ): the vptr store is the CAudioResources vtable 0x012B3290
//   that the landed ctor 0x00C1C700 (??0CAudioResources@@QAE@PAX0@Z) stores, and ~CSoundEventManager 0x00C13470 calls this on its +0x7BC
//   resources (the object 0x00C11D00 builds with that ctor) before operator delete. Not virtual (no ??_G slot in 0x012B3290; the
//   unreferenced pick-any ??_GCAudioResources@@QAEPAXI@Z 0x00C135B0 calls it). Descriptive class (libpk has no PDB or RTTI).
// Vendor naming wave V1 (one address, one name): 0x00C33990 _CODA_EnvironmentRelease@4 (GameCODA 2.10 SDK CODAApi.lib); 0x00C33820 ?CUnprovenForwarder_00c33820@@YGXPAX@Z (was ?ReleaseB_00c33820@@YGXPAX@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1C230, length 70 bytes.
// Callees: the releases @ 0x00C33990 (+0x10 m_pBuffer), @ 0x00C33820 (+0x0C m_pVoice) and @ 0x00C334F0 (+0x08 m_pStream) (`__stdcall`, one
//   pointer each; the manifest labels are propagated _Cons_val / CThingFilter symbols; callee spellings unchanged).
// Shape: the vtable store is scheduled between the first test and its `je`; each arm `push ; call ; mov [member],0` (the callees pop their argument).
#define FABLE_RETAIL_CAUDIORESOURCES_DTOR
#include "libpk/CAudioResources.h"
class CCodaEnvironment;
extern "C" void __stdcall CODA_EnvironmentRelease(CCodaEnvironment* pEnvironment);    // 0x00C33990
void __stdcall CUnprovenForwarder_00c33820(void* resource);    // 0x00C33820
void __stdcall ReleaseC_00c334f0(void* resource);    // 0x00C334F0

CAudioResources::~CAudioResources()
{
    if (m_pBuffer) {
        CODA_EnvironmentRelease(static_cast<CCodaEnvironment*>(m_pBuffer));
        m_pBuffer = 0;
    }
    if (m_pVoice) {
        CUnprovenForwarder_00c33820(m_pVoice);
        m_pVoice = 0;
    }
    if (m_pStream) {
        ReleaseC_00c334f0(m_pStream);
        m_pStream = 0;
    }
}
