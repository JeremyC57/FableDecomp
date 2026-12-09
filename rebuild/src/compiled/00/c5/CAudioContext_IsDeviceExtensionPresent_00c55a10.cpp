// CSalOpenAL::IsALCExtensionPresent(const char* name) -- alcIsExtensionPresent on the open device: resolve the entry point from the OpenAL module export table on first use (false when the module has none), then test the result against 1
// Leaf: ?IsALCExtensionPresent@CSalOpenAL@@AAE_NPBD@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C55A10, 67 bytes, thiscall, ret 4. No retail call site and no absolute reference (raw scan):
//   this is an out-of-line copy with no caller left (inferred: the SDK Create path calls the member; retail expands it in line there).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?IsALCExtensionPresent@CSalOpenAL@@AAE_NPBD@Z (private member, emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (67 bytes both, 27 / 27 instructions, 0 structural differences,
//   1 layout-only difference, the displacement of the device handle: +0xFC in retail). It is the only SDK member of its shape; the row
//   pushes "alcIsExtensionPresent" 0x012B8BC4 and caches into +0x24. No PDB set names it. Was the stand-in ?IsDeviceExtensionPresent@CAudioContext@@QAE_NPBD@Z
//   on a row-local platform model (NFB31 run alc2).
// Callees: kernel32 GetProcAddress (IAT 0x0143FE44) on the OpenAL module handle +4 (the alc entry points never go through
//   alGetProcAddress), then the resolved entry point (cdecl) with the device handle +0xFC.
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_ALC_QUERIES of NFB31 run alc2 declares the member and names the
//   two entry-point slots and the device handle), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_ALC_QUERIES
#include "engine/CSalOpenALVoice.h"

bool CSalOpenAL::IsALCExtensionPresent(const char* name)
{
    if (!m_pIsALCExtensionPresent) {
        m_pIsALCExtensionPresent = (unsigned char (__cdecl*)(void*, const char*))::GetProcAddress(m_hModule, "alcIsExtensionPresent");
        if (!m_pIsALCExtensionPresent)
            return false;
    }
    return m_pIsALCExtensionPresent(m_pDevice, name) == 1;
}
