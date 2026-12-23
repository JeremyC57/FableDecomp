#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CChangingStateComponent.h"
#include "stlport/fable_containers.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; }
// NUISystem::CSpellContainer::CSpellContainer(long owner) -- CChangingStateComponent(owner), the three vtables, empty BaseSpells vector and NewSpell pair, then the position offset copied from the def (GetDataFromDef inlined)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00545720, length 136 bytes (`ret 4`).
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50, the component's virtual slot 108 (+0x1b0,
// GetDef, CDefPointer by hidden pointer into the dead `owner` slot), the def's virtual slot 1 when its count reaches zero.
// Vtables 0x0124786C / 0x01247848 / 0x01247840 = NUISystem::CSpellContainer (rtti-vtables.tsv).
// Layout: Ego_r.pdb CSpellContainer minus 0x30 (retail CChangingStateComponent 0x15C): BaseSpells +0x15c (12-byte vector),
// NewSpell +0x168, EmptySlot +0x170 (not initialised), PositionOffset +0x174; the def's offset C2DVector at +0x142 (packed).
// Shape: the def read sits in an inline GetDataFromDef() helper (a virtual call written in the ctor body itself is bound
// statically); the CDefPointer dtor calls the def's inline ReleaseTemporary() with NO null test, whose DecRef/GetRefCount
// accessors live on the ref-count base at +4 -- that base adjustment is retail's `mov edx,[eax+4] ; mov ecx,eax ; add eax,4 ;
// dec edx ; cmp edx,edi ; mov [eax],edx` release (the shape GOTCHAS lists as a lane gap).
// Leaf: ??0CSpellContainer
namespace NUISystem {



struct C2DVector { float X, Y; };

#pragma pack(push, 1)
struct CSpellContainerDef {
    unsigned char _def[0x142];
    C2DVector     PositionOffset;                // +0x142 (packed def)
};
#pragma pack(pop)

template <class T> struct CRetailVector {
    T* m_start; T* m_finish; T* m_end;
    CRetailVector() : m_start(0), m_finish(0), m_end(0) {}
};
class CComponent;
struct CCountedPointerComponent { CComponent* Data; void* Info; };
struct SNewSpell {
    CComponent*   first;
    unsigned long second;
    SNewSpell() : first(0), second(0) {}
};

class CSpellContainer : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CSpellContainer();
    virtual void Initialise();
    virtual void AddChildDynamically(CCountedPointer<NUISystem::CComponent> &, unsigned long);
    virtual void RemoveChild(unsigned long);
    virtual long AssignSpell(CCountedPointer<NUISystem::CComponent> &, unsigned long);
    virtual void UnAssignSpell(unsigned long);
    virtual void SetEmptySlotDef(unsigned long);
    virtual void AcceptAssignments();
    virtual void AddChildAndSetOffsets(CCountedPointer<NUISystem::CComponent> &);
    virtual std::vector<CCountedPointer<NUISystem::CComponent>,std::allocator<CCountedPointer<NUISystem::CComponent> > > &GetBaseSpells();
 public:   // vtables 0x0124786C / 0x01247848 / 0x01247840
    CRetailVector<CCountedPointerComponent> BaseSpells;   // +0x15c
    SNewSpell     NewSpell;                      // +0x168
    long          EmptySlot;                     // +0x170
    C2DVector     PositionOffset;                // +0x174
    CSpellContainer(long owner);
    void GetDataFromDef()
    {
        CDefPointer<const CUIDef> def = LoadAndReturnDef();
        PositionOffset = ((const CSpellContainerDef*)def.operator->())->PositionOffset;
    }
};

CSpellContainer::CSpellContainer(long owner)
    : CChangingStateComponent(owner)
{
    GetDataFromDef();
}

}