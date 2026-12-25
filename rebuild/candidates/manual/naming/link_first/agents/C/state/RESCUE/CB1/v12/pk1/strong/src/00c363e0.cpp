// CSequenceTrack::PostFinish(void*) -- wrap the argument in a CEmitterAddCellVisitor message and pass its address to the receiver embedded at +0x14 (virtual slot 10)
// Leaf: ?PostFinish@CSequenceTrack@@QAEXPAX@Z
// Naming (kit R1_VISITORS, 2026-12-24): the message is CEmitterAddCellVisitor (libpk/CAmbientEmitterVisitors.h).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C363E0, 77 bytes, thiscall, `ret 4`, EH state 0 while the message lives.
// Identity (descriptive): no binding; its only reference is the tail jump from 0x00C36490 (manifest SteeringAgentList_Constructor; landed as CSequenceTrack::Finish). libpk has no RTTI and no PDB; the message type keeps the name its landed constructor
//   0x00C362D0 carries (vtable 0x012B50E4).
// Callees: CEmitterAddCellVisitor::CEmitterAddCellVisitor(void*) 0x00C362D0; the receiver's virtual slot 10 (+0x28) taking the message by address.
// Shape (family K061, representative 0x00C2BCF0): the landed CNavigatorSwitch::SendState 0x00C2A7A0 -- the message
//   constructor's body is compiled out of line earlier in this TU, so VC7.1 knows it leaves edx alone and parks `this`
//   there (`mov edx,ecx ; ... call ; lea ecx,[edx+14h]`); the message's empty inline destructor emits no call.
#include "libpk/CAmbientEmitterVisitors.h"
struct CUnprovenPKReceiver_00c363e0 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void Receive(CEmitterAddCellVisitor* message);             // slot 10 (+0x28)
};
#define FABLE_RETAIL_CSEQUENCETRACK_POSTFINISH
#include "libpk/CGridCursorOwners.h"

CEmitterAddCellVisitor::~CEmitterAddCellVisitor()                       // 0x00C36760
{
}

// The message constructor 0x00C362D0 stands in this file, as in Fable.exe: kept out of line so that the caller sees its register use.
#pragma auto_inline(off)
CEmitterAddCellVisitor::CEmitterAddCellVisitor(void* first)
    : Index(reinterpret_cast<unsigned long>(first))
{
}
#pragma auto_inline(on)
void CSequenceTrack::PostFinish(void* argument)
{
    CEmitterAddCellVisitor message(argument);
    ((CUnprovenPKReceiver_00c363e0*)((unsigned char*)this + 0x14))->Receive(&message);   // the receiver embedded at +0x14
}