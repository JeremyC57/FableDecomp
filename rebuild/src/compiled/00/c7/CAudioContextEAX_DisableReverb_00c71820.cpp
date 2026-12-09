// CAudioContextEAX::DisableReverb() -- vtable slot 2 of the libpk EAX 3.0 software mix context: mute the EAX listener room (EAXSet DSPROPSETID_EAX30_ListenerProperties, property 5 = ROOM, source 0, -10000 mB, 4 bytes), resolving EAXSet through alGetProcAddress on first use, and clear the enabled byte (+4)
// Leaf: ?DisableReverb@CAudioContextEAX@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C71820, 69 bytes (+ int3 padding), thiscall, plain `ret`; slot 2 of the
//   vtable 0x012BEDF4 (word at 0x012BEDFC; ctor 0x00C71710 / dtor 0x00C71CF0 / WriteOutput 0x00C71750 landed as
//   CAudioContextEAX). The landed destructor runs the same body inline.
// Callees: the SDK header inlines CSalOpenAL::EAX3SetGlobal -> EAXSetGlobal -> EAXSet on ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0
//   (engine/CSalOpenAL.h, B's header, reached through engine/CSalOpenALVoice.h; all expanded in line): ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z
//   0x00C4D740 ("EAXSet" @ 0x012B8B80), the resolved entry point (cdecl, `add esp,14h`) cached in m_pEAXSet (+0xF0 = 0x0143BEA0);
//   ?SAL_EAX30_ListenerProperties@@3U_GUID@@B 0x012BEE90. The row-local stand-in platform binder CAudioContext / g_AudioContext is
//   gone (NFB34 run rvb; it bound 0x00C4D740 as ?GetProcAddress@CAudioContext). The macro path of the landed EAX rows (0x00C56590 / 0x00C56250), all members inline; no header change.
// Name: descriptive (libpk, no PDB/RTTI; the manifest label `_gapscan::sub_00c71820` is a placeholder). The context and
//   its EAXSet slot use the landed CAudioContext model (0x00C558A0 EAXSet out of line: here it is written inline, its
//   result unused); the landed destructor spells the same targets g_pfnEAXSet_0143bea0 / CProcResolver_00c71cf0::Resolve.
// Shape: the -10000 value is a frame local (the `push ecx` slot, stored before the branch); the entry point is called
//   through eax straight after the resolve.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CSalOpenALVoice.h"

class CAudioContextBase {                           // vtable 0x012B95C4 (ctor 0x00C6AD70)
public:
    virtual void v00();
};
class CAudioContextEAX : public CAudioContextBase { // vtable 0x012BEDF4
public:
    virtual void v01();
    virtual void DisableReverb();                   // slot 2 (0x00C71820)
    bool m_enabled;                                 // +0x04
};

void CAudioContextEAX::DisableReverb()
{
    int room = -10000;
    g_OpenAL.EAX3SetGlobal(5, &room, 4);                // DSPROPERTY_EAXLISTENER_ROOM
    m_enabled = false;
}