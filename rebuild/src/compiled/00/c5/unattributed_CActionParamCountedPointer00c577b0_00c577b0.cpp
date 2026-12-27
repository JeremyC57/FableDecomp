// CSalOutputOpenAL::~CSalOutputOpenAL() -- EH-framed: the class table 0x012B8ED4, ReleaseBuffer through its slot 5, then the inline base destructors (0x012B5868)
// Leaf: ??1CSalOutputOpenAL@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C577B0, oracle length 71 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov dword ptr [esi],offset vtable ; mov dword ptr [esp+10h],0 ; call dword ptr [vtable+0x14] ; mov ecx,[esp+8] ; mov dword ptr [esi],offset base vtable ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Name: descriptive (engine/CSalOutputOpenAL.h); the destructor stores the class table 0x012B8ED4.
// Naming (kit C_SALTABS_1): the self was ??1CActionParamCountedPointer_00c577b0@@QAE@XZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOutputOpenAL.h"

CSalOutputOpenAL::~CSalOutputOpenAL()
{
    static_cast<CSalOutput*>(this)->ReleaseBuffer();   // through the table, as in CSalOutputKS (0x00C5ECA0)
}
