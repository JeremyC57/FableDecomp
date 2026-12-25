// CAInputProcess_00c16130::~CAInputProcess_00c16130() -- EH-framed destructor: own vtable (0x012B2A74), the owned object at +8 deleted (out-of-line destructor @ 0x00C2D3B0, then operator delete) and nulled, then the inline base destructor restores the base vtable (0x012B2A40)
// Leaf: ??1CSoundPlayer@@UAE@XZ
// Naming (R1, 2026-12-24): the self was ??1CAInputProcess_00c16130@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C16130, oracle length 97 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; push edi ; mov [esp+8],esi ; mov dword ptr [esi],offset vtable ; mov edi,[esi+8] ; test edi,edi ; mov dword ptr [esp+14h],0 ; je skip ; mov ecx,edi ; call ~CObject ; push edi ; call operator delete ; add esp,4 ; skip: mov ecx,[esp+0Ch] ; mov dword ptr [esi+8],0 ; mov dword ptr [esi],offset base vtable ; pop edi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// `delete` of an object with a non-virtual out-of-line destructor: null test, destructor, operator
// delete; the null store follows unconditionally. EH state 0 covers the body. The manifest label is
// propagated (the class differs from the one at 0x00C885C0); the class is named by address.
class CInstanceManager { public:
    ~CInstanceManager();                             // out of line in Fable.exe: 0x00C2D3B0
};
namespace LHA {
class CMusicSystem { public:                         // table 0x012B2A40
    virtual ~CMusicSystem() { }
};
}
struct CSoundPlayer : public LHA::CMusicSystem {     // table 0x012B2A74, 0x18 bytes
    void* m_pOwner;                                  // +0x04
    CInstanceManager* m_pInstances;                  // +0x08
    CSoundPlayer();
    virtual ~CSoundPlayer();
};
CSoundPlayer::~CSoundPlayer()
{
    delete m_pInstances;
    m_pInstances = 0;
}
