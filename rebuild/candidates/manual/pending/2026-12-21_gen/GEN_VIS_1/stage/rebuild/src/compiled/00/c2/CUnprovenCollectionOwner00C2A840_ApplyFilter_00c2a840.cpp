// CAgentA_00c2c8f0::Handle(CEvent_00c2c8f0*) -- wraps the argument in a CReleaseEmitterVisitor and hands it to the resource worlds embedded at +0x98 (virtual slot 10): every resource world with the event's key frees its allocation
// Leaf: ?Handle@CAgentA_00c2c8f0@@QAEXPAUCEvent_00c2c8f0@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2A840, thiscall, `ret 4`, EH state 0 while the visitor lives.
// Identity (descriptive; libpk has no PDB or RTTI): the name its only caller already binds (CCombat_00c2c8f0::HandleBlockParryEvent 0x00C2C8F0 hands the event over through it before it is deleted).
//   The visitor is the class of table 0x012B4188, whose slot 0 is landed as CReleaseEmitterVisitor::Visit; its constructor is 0x00C2A6B0.
// Shape: the constructor's body is compiled out of line earlier in this unit, so VC7.1 knows which registers it leaves alone.
// Naming (GEN5, 2026-12-22, kit GEN_VIS_1): the self was ?ApplyFilter@CUnprovenCollectionOwner_00C2A840@@QAEXPAX@Z, the visitor CVtable_012b4188.
#include "libpk/CResourceVisitors.h"   // the visitors (descriptive libpk models)
#ifdef _MSC_VER
#define NOINLINE __declspec(noinline)
#else
#define NOINLINE __attribute__((noinline))
#endif

NOINLINE CReleaseEmitterVisitor::CReleaseEmitterVisitor(CAllocationKey* owner)      // 0x00C2A6B0: this unit is that row's own source too
{
    m_owner = owner;
}

struct CEvent_00c2c8f0;
class CUnprovenVisitorCollection_00C2A840 {      // the embedded list; only slot 10 is used here
public:
    virtual void UnknownSlot0() {} virtual void UnknownSlot1() {} virtual void UnknownSlot2() {} virtual void UnknownSlot3() {} virtual void UnknownSlot4() {}
    virtual void UnknownSlot5() {} virtual void UnknownSlot6() {} virtual void UnknownSlot7() {} virtual void UnknownSlot8() {} virtual void UnknownSlot9() {}
    virtual void Apply(CResourceWorldVisitor& visitor);
};
struct CAgentA_00c2c8f0 {
    unsigned char _unmodeled00[0x98];
    CUnprovenVisitorCollection_00C2A840 Collection;
    void Handle(CEvent_00c2c8f0* event);
};

void CAgentA_00c2c8f0::Handle(CEvent_00c2c8f0* event)
{
    CReleaseEmitterVisitor visitor(reinterpret_cast<CAllocationKey*>(event));
    Collection.Apply(visitor);
}
