// CSalOpenAL::ALGetProcAddress(unsigned char* name) -- resolve an OpenAL entry point through alGetProcAddress: on first use fetch the module's alGetProcAddress export (and, when the platform routes through it, re-resolve it through itself), then look the requested name up
// Leaf: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D740, 78 bytes, thiscall, ret 4.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z (an SDK header inline emitted as a
//   COMDAT in SalOpenAL.obj and five more objects): the same instruction sequence as retail over the row length (evidence SDKCMP.txt);
//   the SDK callers' relocations name the same symbol at the matching retail call sites (landed 0x00C71870, queue line dec1103). It is
//   the only SDK member that pushes "alGetProcAddress" 0x012B877C and caches into the resolver slot +0xE8. No PDB set names it. Was the
//   stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z on a row-local platform model (NFB32 run gpa); landed rows already bind the
//   address under this spelling (reloc_bindings witness 0x00C71870), the stand-in line stays for the unported callers.
// Callees: kernel32 GetProcAddress (IAT 0x0143FE44) on the module handle +4, then the resolved alGetProcAddress (cdecl).
// Shape: the router flag +0x104 is read before the first store (`mov cl ; test cl ; mov [esi+0E8h],eax ; je`); the second resolution
//   calls the value just fetched (`call eax`) and overwrites the member.
// Model: engine/CSalOpenAL.h (B's header, unchanged: it declares the member and defines it inline only under
//   FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31, which this row leaves off), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CSalOpenALVoice.h"

void* CSalOpenAL::ALGetProcAddress(unsigned char* name)
{
    if (!m_pGetProcAddress) {
        m_pGetProcAddress = (void* (__cdecl*)(unsigned char*))::GetProcAddress(m_hModule, "alGetProcAddress");
        if (m_bRouter)
            m_pGetProcAddress = (void* (__cdecl*)(unsigned char*))m_pGetProcAddress((unsigned char*)"alGetProcAddress");
    }
    return m_pGetProcAddress(name);
}
