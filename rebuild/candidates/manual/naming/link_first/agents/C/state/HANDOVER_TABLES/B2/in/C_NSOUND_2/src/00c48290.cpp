// CASyncDecoder::~CASyncDecoder() -- EH-framed destructor: the thread object at +0x38 deleted (out-of-line destructor @ 0x00C354A0, operator delete) and nulled, then the worker at +0x00 destroyed out of line (@ 0x00C48220)
// Leaf: ??1CASyncDecoder@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ??1CAInputProcess_00c48290@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C48290, oracle length 100 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; push edi ; mov [esp+8],esi ; mov edi,[esi+38h] ; test edi,edi ; mov dword ptr [esp+14h],0 ; je skip ; mov ecx,edi ; call ~PKCThreadManager ; push edi ; call operator delete ; add esp,4 ; skip: mov ecx,esi ; mov dword ptr [esi+38h],0 ; mov dword ptr [esp+14h],-1 ; call ~CASyncDecoderWorker ; mov ecx,[esp+0Ch] ; pop edi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// No class table is stored, so the worker is a member and not a base. EH state 0 covers the body. The manifest label is propagated.
#include "libpk/CASyncDecoder.h"

class PKCThreadManager { public:
    ~PKCThreadManager();                             // 0x00C354A0
};

CASyncDecoder::~CASyncDecoder()
{
    delete static_cast<PKCThreadManager*>(m_pThread);
    m_pThread = 0;
}
