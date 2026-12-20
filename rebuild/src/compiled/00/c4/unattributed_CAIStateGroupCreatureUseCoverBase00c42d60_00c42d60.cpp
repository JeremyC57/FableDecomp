// CCodaSource::CCodaSource() -- the GameCODA source constructor: base CCodaObject (@ 0x00C4CF20), own vtable (0x012B5A88), the queue
//   member at +0x54 built out of line (CCodaBufferQueue::CCodaBufferQueue @ 0x00C44250, EH state 0), then the caps word (-1), the status
//   and the EAX source pointer (+0xF4) cleared in the body
// Leaf: ??0CCodaSource@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C42D60, oracle length 98 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; call CCodaObject::CCodaObject ; lea ecx,[esi+54h] ; mov dword ptr [esp+10h],0 ; mov dword ptr [esi],offset vtable ; call CCodaBufferQueue::CCodaBufferQueue ; mov ecx,[esp+8] ; mov dword ptr [esi+0Ch],-1 ; mov dword ptr [esi+10h],0 ; mov dword ptr [esi+0F4h],0 ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Names (CX1 CX1_CODASRC_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib CodaSource.obj defines
//   ??0CCodaSource@@QAE@XZ strong (40 bytes, no EH frame: the same base call, queue constructor, vptr and caps / status stores; structure
//   matches SDK, native fork: the native build adds the EH frame and the +0xF4 store). CCodaContext::Create3DSource 0x00C3DB80 already
//   binds it under this spelling. Was ??0CAIStateGroup_CreatureUseCoverBase_00c42d60@@QAE@XZ on a row-local model.
// Model: engine/CCodaSource.h with the same opt-ins as the destructor unit 0x00C3CF40 (one class text; the vftable copy and its pick-any
//   slot copies are identical to that unit's), plus FABLE_RETAIL_CCODACONTEXT_CREATE3D (the constructor's declaration),
//   FABLE_RETAIL_CCODAOBJECT_CTOR (0x00C4CF20) and FABLE_RETAIL_CCODABUFFERQUEUE_CTOR (0x00C44250).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#define FABLE_RETAIL_CCODABUFFERQUEUE_CTOR
#define FABLE_RETAIL_CCODASOURCE_INLINE_DTOR
#define FABLE_RETAIL_CCODASOURCE_INLINE_QUERIES
#include "engine/CCodaSource.h"

CCodaSource::CCodaSource()
{
    m_ffCaps = (unsigned int)-1;
    m_ffStatus = 0;
    m_pEAXSource = 0;
}
