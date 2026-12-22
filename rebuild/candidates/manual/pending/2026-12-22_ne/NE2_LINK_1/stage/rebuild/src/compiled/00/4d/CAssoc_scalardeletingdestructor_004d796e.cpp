// std::pair<CCharString, CTCBase::CRegisteredTCInfo>::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x004D6902, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D796E, 28 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/tc_register.obj, symbol 6692); one PDB set is enough.
// Callees: ??1?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@QAE@XZ 0x004D6902, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCBase.h"
typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> TSelf;

namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
