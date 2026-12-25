// CAgentB_00c2c8f0::Handle(CEvent_00c2c8f0*) -- wrap the argument in a CEmitterDestroyEntryVisitor message and pass its address to the receiver embedded at +0x4 (virtual slot 10)
// Leaf: ?Handle@CAgentB_00c2c8f0@@QAEXPAUCEvent_00c2c8f0@@@Z
// Naming (kit R1_VISITORS, 2026-12-24): the message is CEmitterDestroyEntryVisitor (libpk/CEmitterVisitors.h).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2BD40, 77 bytes, thiscall, `ret 4`, EH state 0 while the message lives.
// Identity (descriptive): the name reloc_bindings already gives 0x00C2BD40 (the landed caller 0x00C2C8F0 hands each block/parry event to the owner's +0xC agent through it). libpk has no RTTI and no PDB; the message type keeps the name its landed constructor
//   0x00C2BC80 carries (vtable 0x012B44C0).
// Callees: CEmitterDestroyEntryVisitor::CEmitterDestroyEntryVisitor(void*) 0x00C2BC80; the receiver's virtual slot 10 (+0x28) taking the message by address.
// Shape (family K061, representative 0x00C2BCF0): the landed CNavigatorSwitch::SendState 0x00C2A7A0 -- the message
//   constructor's body is compiled out of line earlier in this TU, so VC7.1 knows it leaves edx alone and parks `this`
//   there (`mov edx,ecx ; ... call ; lea ecx,[edx+4h]`); the message's empty inline destructor emits no call.
#include "libpk/CEmitterVisitors.h"

CEmitterDestroyEntryVisitor::~CEmitterDestroyEntryVisitor()                       // 0x00C2BF60
{
}

struct CUnprovenPKReceiver_00c2bd40 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void Receive(CEmitterDestroyEntryVisitor* message);             // slot 10 (+0x28)
};
struct CEvent_00c2c8f0;
struct CAgentB_00c2c8f0 {
    unsigned char _pad[0x4];
    CUnprovenPKReceiver_00c2bd40 m_receiver;               // +0x4 (embedded)
    void Handle(CEvent_00c2c8f0* argument);
};
// The message constructor 0x00C2BC80 stands in this file, as in Fable.exe: kept out of line so that the caller sees its register use.
#pragma auto_inline(off)
CEmitterDestroyEntryVisitor::CEmitterDestroyEntryVisitor(void* first)
    : m_pItem(static_cast<SEmitterSourceItem*>(first))
{
}
#pragma auto_inline(on)
void CAgentB_00c2c8f0::Handle(CEvent_00c2c8f0* argument)
{
    CEmitterDestroyEntryVisitor message(argument);
    m_receiver.Receive(&message);
}