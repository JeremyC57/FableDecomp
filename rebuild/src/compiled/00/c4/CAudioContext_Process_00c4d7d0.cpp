// CSalOpenAL::Resume() -- alcProcessContext on the platform's context: resolve the entry point on first use from the OpenAL module export table, call it, and record that the context is running again
// Leaf: ?Resume@CSalOpenAL@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D7D0, 50 bytes, thiscall, plain ret. One retail call site: 0x00C4DC40 (its second use; the first is expanded in line).
// Name: slot-position / shape (SDK 2.10 fork; body differs). GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj defines the private
//   ?Resume@CSalOpenAL@@AAEXXZ: 43 bytes against retail's 50, 16 of retail's 17 instructions, 1 structural difference (retail also
//   stores `false` into the suspended flag +0x1B0, a member the SDK class does not have). It resolves the same string,
//   "alcProcessContext" 0x012B87A4, into the same slot, +0x20 (SDK m_pProcessContext). The virtual ProcessEnd 0x00C56020 expands this
//   body in line. No PDB set names it. Was the stand-in ?Process@CAudioContext@@QAEXXZ on a row-local platform model (NFB33 run buf).
// Callees: kernel32 GetProcAddress (IAT 0x0143FE44) on the module handle +4 (never through alGetProcAddress: an alc entry point); then the
//   resolved entry point (cdecl) with the context +0x100.
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_RESUME_OUTOFLINE of NFB33 run buf turns B's private inline Resume into a declaration for this row), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_RESUME_OUTOFLINE
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::Resume()
{
    if (!m_pProcessContext)
        m_pProcessContext = (void (__cdecl*)(void*))::GetProcAddress(m_hModule, "alcProcessContext");
    m_pProcessContext(m_pContext);
    m_bSuspended = false;
}
