// CSalOpenALVoice::SetPlayCursor(unsigned int nCursor) -- only cursor 0 is supported: read the source state (alGetSourcei AL_SOURCE_STATE), rewind the OpenAL source (alSourceRewind) and start it again when it had been playing (AL_PLAYING)
// Leaf: ?SetPlayCursor@CSalOpenALVoice@@UAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C72800, 179 bytes, thiscall `ret 4`. The state local lives in the dead argument slot. Slot 14 of the
//   OpenAL voice vftables 0x012BEE40 (??_7CSalOpenALVoice), 0x012B8CC8 (??_7CSalOpenAL3DVoice) and 0x012B8D48 (??_7CSalOpenAL2DVoice).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?SetPlayCursor@CSalOpenALVoice@@UAEXI@Z: the same instruction
//   sequence as retail (179 bytes both, 58 / 58 instructions, 0 structural differences, 3 layout-only differences; R-NFB23-1), at the
//   SetPlayCursor slot of the SDK's ??_7CSalOpenALVoice. No PDB set names it. Was the stand-in ?Rewind@CAudioSource@@UAEXJ@Z on a
//   row-local voice model (NFB29 run spc).
// Shape: the reference local `CAudioContext& context = g_AudioContext;` gives retail's this-in-edi / m_uiVoice-in-esi colouring (kept
//   from the landed row; direct g_AudioContext. calls swap them).
// Callees: on the global OpenAL platform object 0x0143BDB0 the inline GetSourcei ("alGetSourcei" into +0x68) and SourceRewind
//   ("alSourceRewind" into +0x84) resolvers (?GetProcAddress@CAudioContext 0x00C4D740 or the GetProcAddress import), then
//   ?SourcePlay@CAudioContext@@QAEXK@Z 0x00C575F0. The platform object keeps its landed stand-in spellings through the row-local model
//   below (the platform class cut, F-NFB28-1, is a separate run; this row's callee spellings are unchanged by this run).
// Model: engine/CSalOpenALVoice.h (existing opt-in FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES declares the member; m_uiVoice +0x58).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CSalOpenALVoice.h"

extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* module, const char* name);   // IAT 0x0143FE44
typedef void (__cdecl* PFN_alGetSourcei)(unsigned long source, long param, long* value);
typedef void (__cdecl* PFN_alSourceStop)(unsigned long source);
typedef void (__cdecl* PFN_alSourceRewind)(unsigned long source);

// Retail OpenAL wrapper (no RTTI; the global instance at 0x0143BDB0): the landed CAudioContext model (0x00C575A0 GetSourcei,
// 0x00C57AF0, 0x00C72AF0): module +4, lazily resolved entry points, alGetProcAddress flag +0x104.
struct CAudioContext {
    void*              __vftable;                   // +0x00
    void*              Module;                      // +0x04 (0x0143BDB4)
    unsigned char      _pad08[0x60];
    PFN_alGetSourcei   pfnGetSourcei;               // +0x68 (0x0143BE18) "alGetSourcei"
    unsigned char      _pad6c[0x10];
    PFN_alSourceStop   pfnSourceStop;               // +0x7c (0x0143BE2C) "alSourceStop"
    unsigned char      _pad80[4];
    PFN_alSourceRewind pfnSourceRewind;             // +0x84 (0x0143BE34) "alSourceRewind"
    unsigned char      _pad88[0x7c];
    bool               UseALGetProcAddress;         // +0x104 (0x0143BEB4)
    void* GetProcAddress(const char* name);         // 0x00C4D740
    void SourcePlay(unsigned long source);          // 0x00C575F0 ("alSourcePlay", out of line)
    void Sourcei(unsigned long source, long param, long value);   // 0x00C57550 ("alSourcei", out of line)
    void GetSourcei(unsigned long source, long param, long* value)   // inline here (out of line at 0x00C575A0)
    {
        if (!pfnGetSourcei)
            pfnGetSourcei = (PFN_alGetSourcei)(UseALGetProcAddress ? GetProcAddress("alGetSourcei")
                                                                : ::GetProcAddress(Module, "alGetSourcei"));
        pfnGetSourcei(source, param, value);
    }
    void SourceStop(unsigned long source)
    {
        if (!pfnSourceStop)
            pfnSourceStop = (PFN_alSourceStop)(UseALGetProcAddress ? GetProcAddress("alSourceStop")
                                                              : ::GetProcAddress(Module, "alSourceStop"));
        pfnSourceStop(source);
    }
    void SourceRewind(unsigned long source)
    {
        if (!pfnSourceRewind)
            pfnSourceRewind = (PFN_alSourceRewind)(UseALGetProcAddress ? GetProcAddress("alSourceRewind")
                                                                  : ::GetProcAddress(Module, "alSourceRewind"));
        pfnSourceRewind(source);
    }
};
extern CAudioContext g_AudioContext;                // 0x0143BDB0

void CSalOpenALVoice::SetPlayCursor(unsigned int nCursor)
{
    if (nCursor)
        return;
    CAudioContext& context = g_AudioContext;
    long state;
    context.GetSourcei(m_uiVoice, 0x1010 /* AL_SOURCE_STATE */, &state);
    context.SourceRewind(m_uiVoice);
    if (state == 0x1012 /* AL_PLAYING */)
        context.SourcePlay(m_uiVoice);
}
