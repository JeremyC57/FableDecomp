// CAIStateGroup_CreatureUseCoverBase::~CAIStateGroup_CreatureUseCoverBase() -- EH-framed destructor: own vtable (0x012B5A88), an out-of-line cleanup on `this` (@ 0x00C44170, state 1), the member at +0x54 destroyed (@ 0x00C44550, state 0), then the out-of-line base destructor (@ 0x00C4CF40)
// Leaf: ??1CAIStateGroup_CreatureUseCoverBase@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3CF40, oracle length 92 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov dword ptr [esi],offset vtable ; mov dword ptr [esp+10h],1 ; call Cleanup ; lea ecx,[esi+54h] ; mov byte ptr [esp+10h],0 ; call ~CMember ; mov ecx,esi ; mov dword ptr [esp+10h],-1 ; call ~CBase ; mov ecx,[esp+8] ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Two tracked objects (the member and the base) give EH state 1 during the body and state 0
// (narrowed to a byte) during the member destructor. The class comes from the manifest label.
// NF219 (q12388): the +0x54 member is the audio object's CircularQueue (the landed sibling model of 0x00C437C0 / 0x00C43810;
//   the vtable 0x012B5A88 is the one 0x00C437C0 names for CAudioObject). Its inline destructor `~CircularQueue() { Release(); }`
//   expands here to the direct call of CircularQueue::Release 0x00C44550, and the unwind funclet 0x01214F88 calls its out-of-line
//   copy ??1CircularQueue@@QAE@XZ, retail 0x00C3CF30 (`jmp Release`): this object's pick-any copy equals those 5 bytes.
//   Was the stand-in member CCoverMember_00c3cf40 (one ~ symbol bound at both 0x00C44550 and 0x00C3CF30).
// CX1_CODAQ_1: the queue is the GameCODA SDK CCodaBufferQueue on engine/CCodaBufferQueue.h (opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK:
//   the SDK's inline ~CCodaBufferQueue() { Release(); }, Release private, out-of-line copy 0x00C3CF30). This row's self and class
//   (0x00C3CF40 = ~CCodaSource, NAME_FIXES) are respelt by CX1_CODASRC_1.
struct CAIStateGroupBase_00c3cf40 {
    virtual void v00();
    ~CAIStateGroupBase_00c3cf40();         // 0x00C4CF40
};

#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaBufferQueue.h"   // CX1_CODAQ_1: the +0x54 queue is the GameCODA CCodaBufferQueue (inline ~ = Release)

struct CAIStateGroup_CreatureUseCoverBase : CAIStateGroupBase_00c3cf40 {   // vtable 0x012B5A88
    unsigned char _pad[0x50];
    CCodaBufferQueue m_queue;              // +0x54
    void Cleanup();                        // 0x00C44170
    ~CAIStateGroup_CreatureUseCoverBase();
};

CAIStateGroup_CreatureUseCoverBase::~CAIStateGroup_CreatureUseCoverBase()
{
    Cleanup();
}