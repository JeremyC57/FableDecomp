// CDispatcherA_00c2c7e0::Register(CEvent_00c2c7e0*) -- wraps the argument in a CAllocateEmitterVisitor and hands it to the resource worlds embedded at +0x98 (virtual slot 10): every resource world with the event's key allocates for it
// Leaf: ?Register@CDispatcherA_00c2c7e0@@QAEXPAUCEvent_00c2c7e0@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2A7F0, thiscall, `ret 4`, EH state 0 while the visitor lives.
// Identity (descriptive; libpk has no PDB or RTTI): the name its only caller already binds (CCombatEventSource_00c2c7e0::CreateParryBlockEvent 0x00C2C7E0 registers each new event through it).
//   The visitor is the class of table 0x012B4180, whose slot 0 is landed as CAllocateEmitterVisitor::Visit; its constructor is 0x00C2A690.
// Shape: the constructor's body is compiled out of line earlier in this unit, so VC7.1 knows which registers it leaves alone.
// Naming (GEN5, 2026-12-22, kit GEN_VIS_1): the self was ?ApplyFilter@CUnprovenCollectionOwner_00C2A7F0@@QAEXPAX@Z, the visitor CVtable_012b4180.
#include "libpk/CResourceVisitors.h"   // the visitors (descriptive libpk models)
#ifdef _MSC_VER
#define NOINLINE __declspec(noinline)
#else
#define NOINLINE __attribute__((noinline))
#endif

NOINLINE CAllocateEmitterVisitor::CAllocateEmitterVisitor(CAllocationKey* owner)      // 0x00C2A690: this unit is that row's own source too
{
    m_owner = owner;
}

struct CEvent_00c2c7e0;
class CUnprovenVisitorCollection_00C2A7F0 {      // the embedded list; only slot 10 is used here
public:
    virtual void UnknownSlot0() {} virtual void UnknownSlot1() {} virtual void UnknownSlot2() {} virtual void UnknownSlot3() {} virtual void UnknownSlot4() {}
    virtual void UnknownSlot5() {} virtual void UnknownSlot6() {} virtual void UnknownSlot7() {} virtual void UnknownSlot8() {} virtual void UnknownSlot9() {}
    virtual void Apply(CResourceWorldVisitor& visitor);
};
struct CDispatcherA_00c2c7e0 {
    unsigned char _unmodeled00[0x98];
    CUnprovenVisitorCollection_00C2A7F0 Collection;
    void Register(CEvent_00c2c7e0* event);
};

void CDispatcherA_00c2c7e0::Register(CEvent_00c2c7e0* event)
{
    CAllocateEmitterVisitor visitor(reinterpret_cast<CAllocationKey*>(event));
    Collection.Apply(visitor);
}
