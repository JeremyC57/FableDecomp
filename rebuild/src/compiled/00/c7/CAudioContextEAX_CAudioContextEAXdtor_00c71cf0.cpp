// CAudioContextEAX::~CAudioContextEAX() -- EH-framed destructor: own vtable (0x012BEDF4), the EAX property setter resolved on first use into the global @ 0x0143BEA0 (through CAudioContext::GetProcAddress @ 0x00C4D740 on g_AudioContext @ 0x0143BDB0), called with the property GUID @ 0x012BEE90, property 5, source 0, a -10000 (muted) value and size 4, the enabled byte at +4 cleared, then the out-of-line base destructor (@ 0x00C6AC50)
// Leaf: ??1CAudioContextEAX@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C71CF0, oracle length 138 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; mov [esp+8],esi ; mov dword ptr [esi],offset vtable ; mov eax,[g_pfnEAXSet] ; test eax,eax ; mov dword ptr [esp+14h],0 ; mov dword ptr [esp+4],-10000 ; jne have ; push offset "EAXSet" ; mov ecx,offset g_resolver ; call CResolver::Resolve ; mov [g_pfnEAXSet],eax ; have: push 4 ; lea ecx,[esp+8] ; push ecx ; push 0 ; push 5 ; push offset guid ; call eax ; add esp,14h ; mov ecx,esi ; mov byte ptr [esi+4],0 ; mov dword ptr [esp+14h],-1 ; call ~CAudioContextBase ; mov ecx,[esp+0Ch] ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret
// EH state 0 belongs to a member with an inline empty destructor (no code, only the state);
// the function pointer is called through eax straight after the resolve. The manifest label
// (`Initialize`) is propagated for a destructor that mutes the listener before tearing down.
// Model (NFB34 run rvb): the platform object is ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0 through engine/CSalOpenAL.h (B's header, reached
//   through engine/CSalOpenALVoice.h); the listener mute is the SDK header inline chain CSalOpenAL::EAX3SetGlobal -> EAXSetGlobal ->
//   EAXSet, expanded in line (m_pEAXSet +0xF0 = 0x0143BEA0, ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740,
//   ?SAL_EAX30_ListenerProperties@@3U_GUID@@B 0x012BEE90). The row-local stand-ins g_pfnEAXSet_0143bea0 (a member of the platform
//   object, not a global) and CAudioContext / g_AudioContext (which bound 0x00C4D740 as ?GetProcAddress@CAudioContext) are gone.
//   The macro path of the landed EAX rows (0x00C56590 / 0x00C56250), all members inline; no header change.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CSalOpenALVoice.h"

struct CAudioContextBase_00c71cf0 {
    virtual void v00();
    ~CAudioContextBase_00c71cf0();         // 0x00C6AC50
};

struct CContextMarker_00c71cf0 {           // a member whose destructor is empty but not trivial
    unsigned char _body[4];
    ~CContextMarker_00c71cf0() { }
};

struct CAudioContextEAX : CAudioContextBase_00c71cf0 {   // vtable 0x012BEDF4
    bool m_enabled;                        // +4
    unsigned char _pad[3];
    CContextMarker_00c71cf0 m_marker;      // +8
    ~CAudioContextEAX();
};

CAudioContextEAX::~CAudioContextEAX()
{
    int volume = -10000;
    g_OpenAL.EAX3SetGlobal(5, &volume, 4);              // DSPROPERTY_EAXLISTENER_ROOM
    m_enabled = false;
}