// CTCAnimatingObject::CTCAnimatingObject(CThing* owner) -- thing-component base, not animating, priority -1, the queued-animation list built
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DE839, length 47 bytes. Callees: CTCBase::CTCBase(CThing&) @ 0x00686800
// (manifest label "CEngineSubPrimitive2DClockSprite", propagated), the std::list<CAnimInit> constructor @ 0x004DB674
// (landed as ListNode_InitSelfLinked_34: one 0x34-byte sentinel node).
// Label correction: the manifest calls this a CTCGraphicAppearanceAnimatedMesh constructor; the vtable it stores,
// 0x012417E4, is CTCAnimatingObject's (rtti-vtables.tsv) and the PDB CTCAnimatingObject (32 bytes) fits every store.
// Its only caller is the factory @ 0x004E0C1E (operator new(0x18) -- the retail list is one sentinel pointer).
// Layout from Ego_r.pdb: the CTCBase part +0x00..+0x0b, Animating (bool) +0x0c, CurrentAnimationPriority (long) +0x10,
// QueuedAnims (std::list<CAnimInit>) +0x14.
// Shape: frame-pointer size TU (`push ebp ; mov ebp,esp`, `push dword ptr [ebp+8]`, `or dword ptr [..],-1`):
// `optimize("y",off)` + `("s",on)`. The list takes its allocator by const reference: the empty allocator temporary
// (user constructor, writes nothing) is homed in the high byte of the dead `owner` slot (`lea eax,[ebp+0Bh]`).
// The engine header CTCBase.h is a flattened POD (`void* __vftable`), unusable as a polymorphic base: local model. [superseded 2026-11-16: the header's FABLE_RETAIL_CTCBASE branch is polymorphic; see the Ported note]
// Leaf: ??0CTCAnimatingObject@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCAnimatingObject@@QAE@AAVCThing@@@Z).
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CCharString; enum ETCInterfaceType;
class CThing;

struct CRetailAllocator { CRetailAllocator() { } };

struct CRetailList_CAnimInit {                          // retail std::list<CAnimInit>, one sentinel-node pointer
    void* head;
    CRetailList_CAnimInit(const CRetailAllocator& al = CRetailAllocator());   // 0x004DB674
};

class CTCAnimatingObject : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void BulletTimeFrameUpdate();
    virtual void OnInitialActivate();
 public:
    bool                  Animating;                    // +0x0c
    long                  CurrentAnimationPriority;     // +0x10
    CRetailList_CAnimInit QueuedAnims;                  // +0x14
    CTCAnimatingObject(CThing& owner);
};

CTCAnimatingObject::CTCAnimatingObject(CThing& owner)
    : CTCBase(owner), Animating(false), CurrentAnimationPriority(-1), QueuedAnims()
{
}