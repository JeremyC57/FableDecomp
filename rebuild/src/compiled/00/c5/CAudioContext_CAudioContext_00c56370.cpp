// CSalOpenAL::~CSalOpenAL() -- EH-framed destructor of libpk's OpenAL wrapper (vtable 0x012B8C18, base vtable 0x012B5868): destroy a live context (inlined DestroyContext: alcMakeContextCurrent(0), alcDestroyContext resolved on demand from the DLL), CloseDevice 0x00C56290, free the OpenAL DLL module (+0x04), then destroy the +0x110 member (0x00C716C0, EH state 0) and store the base vtable
// Leaf: ??1CSalOpenAL@@UAE@XZ
// Name: GameCODA SDK, SalOpenAL.obj: ??1CSalOpenAL@@UAE@XZ; slots 3..5 and 7..11 of the class table 0x012B8C18 are landed CSalOpenAL methods in the SDK order. HEAD had the descriptive CAudioContext.
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56370, oracle length 177 bytes.
// Retail bytes:  ... mov dword ptr [esi],012B8C18h ; mov eax,[esi+100h] ; test eax,eax ; mov dword ptr [esp+10h],1 ; je gen ; push 0 ; call [esi+10h] ; mov eax,[esi+18h] ; add esp,4 ; test eax,eax ; jne have ; mov eax,[esi+4] ; push offset "alcDestroyContext" ; push eax ; call [__imp_GetProcAddress] ; mov [esi+18h],eax ; have: mov ecx,[esi+100h] ; push ecx ; call [esi+18h] ; add esp,4 ; mov dword ptr [esi+100h],0 ; gen: mov ecx,esi ; call DestroyWaterGenerator ; mov eax,[esi+4] ; test eax,eax ; je close ; push eax ; call [__imp_FreeLibrary] ; mov dword ptr [esi+4],0 ; close: lea ecx,[esi+110h] ; mov byte ptr [esp+10h],0 ; call CMixerHandle::Close ; mov ecx,[esp+8] ; mov dword ptr [esi],012B5868h ; ...
// Identity (sweep1, 2026-10-25; FINDINGS chunk 440 "0xC56370 CEngineWaterRenderer dtor = CSalOpenAL"): the callee the landed
//   row called CEngineWaterRenderer::DestroyWaterGenerator is the landed CSalOpenAL::CloseDevice 0x00C56290, the context
//   block is agent440's CSalOpenAL::DestroyContext 0x00C559C0 inlined (agent440 notes the destructor inlines it), and the
//   offsets are agent440's CSalOpenAL layout (Module +0x04, alcMakeContextCurrent +0x10, alcDestroyContext +0x18, Context
//   +0x100) whose vtable 0x012B8C18 this destructor stores (global instance 0x0143BDB0). Descriptive names (no PDB covers libpk).
// Label correction: the landed row was CEngineWaterRenderer::~CEngineWaterRenderer (catalog _global::CEngineWaterRenderer_Destructor,
//   a forge auto-name); the same callees, typed as the audio context's.
// Virtual: slot 0 of 0x012B8C18 is the scalar deleting destructor 0x00C565D0 (this body, then CCodaObjectBase::operator delete
//   0x00C3C370), so the destructor is virtual through the libpk root CCodaObjectBase (vtable 0x012B5868), whose inline
//   destructor's store of 0x012B5868 ends the body.
// Shape: the state 1 -> 0 store is a byte store in retail; the OpenAL function pointers are cdecl.
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_DESTRUCTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOpenAL.h"
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* module, const char* name);   // IAT 0x0143FE44
extern "C" __declspec(dllimport) long __stdcall FreeLibrary(void* module);                         // IAT 0x0143FE3C

struct CAudioContext {                           // the landed spelling of 0x00C56290 and of its other callers
    void CloseDevice();                          // 0x00C56290
};

CSalOpenAL::~CSalOpenAL()
{
    if (m_pContext) {
        m_pMakeContextCurrent(0);
        if (!m_pDestroyContext)
            m_pDestroyContext = (void (__cdecl*)(void*))GetProcAddress(m_hModule, "alcDestroyContext");
        m_pDestroyContext(m_pContext);
        m_pContext = 0;
    }
    ((CAudioContext*)this)->CloseDevice();
    if (m_hModule) {
        FreeLibrary(m_hModule);
        m_hModule = 0;
    }
}
