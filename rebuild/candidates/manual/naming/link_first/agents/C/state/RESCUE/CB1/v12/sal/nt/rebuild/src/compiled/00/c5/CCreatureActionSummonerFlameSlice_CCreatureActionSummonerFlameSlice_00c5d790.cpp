// CSalOutputMM::~CSalOutputMM() -- EH-framed: the class table 0x012B8FCC, ReleaseBuffer through its slot 5, the mutex, then the inline base destructors (0x012B5868)
// Leaf: ??1CSalOutputMM@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D790, oracle length 88 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov dword ptr [esi],offset vtable ; mov dword ptr [esp+10h],1 ; call dword ptr [vtable+14h] ; lea eax,[esi+20h] ; push eax ; mov dword ptr [esi+1Ch],offset member vtable ; call [__imp_DeleteCriticalSection] ; mov ecx,[esp+8] ; mov dword ptr [esi],offset base vtable ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj); the destructor stores the class table 0x012B8FCC.
// Naming (kit C_PKTABLES_4): the self was ??1CCreatureAction_SummonerFlameSlice@@QAE@XZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "rebuild_abi.h"
#include "engine/CSalOutputMM.h"

CSalOutputMM::~CSalOutputMM()
{
    static_cast<CSalOutput*>(this)->ReleaseBuffer();   // through the table, as in CSalOutputKS (0x00C5ECA0)
}
