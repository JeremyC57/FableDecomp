// CSalOpenAL::GetEnumValue(unsigned char* name) -- alGetEnumValue: resolve the entry point on first use (through alGetProcAddress when the platform routes through it, else from the OpenAL module export table); when it cannot be resolved the value is 0, otherwise the enum value of the name
// Leaf: ?GetEnumValue@CSalOpenAL@@QAEHPAE@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57730, 77 bytes, thiscall, ret 4.
//   Three retail call sites, all in 0x00C57800. The failure path returns the null entry point itself (`test eax,eax ; mov [esi+0ECh],eax ;
//   jne` then `ret 4` with the zero still in eax): no separate `xor eax,eax`.
// Name: best guess in the SDK's style, NOT an SDK name. Neither CODAApi library (Release or Debug) has a GetEnumValue member or an
//   m_pGetEnumValue slot: the SDK class is 0x1AC bytes and its CodeView member list runs m_pGetError, m_pGetProcAddress,
//   m_pIsExtensionPresent, m_pEAXSet; retail has one more entry-point slot here, +0xEC, which this row fills from "alGetEnumValue"
//   0x012B8EC4. The name follows the SDK's wrappers (the AL entry point's name without the `al` prefix) and the signature follows the
//   AL 1.0 prototype `ALenum alGetEnumValue(ALubyte*)` with the SDK's spelling of those types (unsigned char*, as ALGetProcAddress; int).
//   The parameter type is a guess: retail's three call sites pass string literals. No PDB set names it. Was the stand-in
//   ?GetEnumValue@CAudioContext@@QAEJPBD@Z on a row-local platform model (NFB33 run buf).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 when m_bRouter (+0x104) is set, else kernel32 GetProcAddress
//   (IAT 0x0143FE44) on the module handle +4; then the resolved entry point (cdecl).
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API of NFB33 run buf declares the member and names the slot m_pGetEnumValue), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
#include "engine/CSalOpenALVoice.h"

int CSalOpenAL::GetEnumValue(unsigned char* name)
{
    if (!m_pGetEnumValue) {
        m_pGetEnumValue = (int (__cdecl*)(unsigned char*))GetALProcAddress("alGetEnumValue");
        if (!m_pGetEnumValue)
            return 0;
    }
    return m_pGetEnumValue(name);
}
