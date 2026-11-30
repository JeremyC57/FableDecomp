// Leaf: ?GetAnimationTransitionInTime@CCreatureActionBase@@UBEJXZ
// Naming (NF544, 2026-11-30): callee 0x005DC230 is CAnimationEntry::GetTimeToBlendIn, ?GetTimeToBlendIn@CAnimationEntry@@QBEJABVCThing@@@Z
//   (Ego_r.pdb / FableWin.pdb): the +0x74 member is the action's animation entry and the argument the owner thing the intelligent pointer
//   at +0x04 holds, passed by const reference (unit 005dc230, F541-3). Was the stand-in ?Method@Foo@@QAEJJ@Z (struct Foo removed).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThing;
class CAnimationEntry { public: long GetTimeToBlendIn(const CThing& thing) const; };   // 0x005DC230
struct Sub { };

class CCreatureActionBase { public:
    char pad0[0x4];
    Sub  sub;
    char pad1[0x74 - 8 - sizeof(Sub)];
    CAnimationEntry* f74;
    virtual long GetAnimationTransitionInTime() const;
};

long CCreatureActionBase::GetAnimationTransitionInTime() const
{
    CCreatureActionBase* action = const_cast<CCreatureActionBase*>(this);
    CAnimationEntry* f = action->f74;
    long r = ((__declspec(noinline) long)(((CBaseIntelligentPointer*)(&action->sub))->GetPItem()));
    return f->GetTimeToBlendIn(*(const CThing*)r);
}
// Flatten route (flatten_pilot v4, NF324): CCreatureActionBase_GetAnimationTransitionInTime -> CCreatureActionBase::GetAnimationTransitionInTime, the RTTI-placed PDB member; class model: the row's local class model.
