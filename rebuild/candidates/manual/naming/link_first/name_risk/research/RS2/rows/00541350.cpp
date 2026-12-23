// NUISystem::CDynamicList::~CDynamicList() -- store the class's three vtables, free the ScrollingChildren vector storage, then run ~CChangingStateComponent
// Leaf: ??1CDynamicList@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00541350, 50 bytes, thiscall, tail `jmp ~CChangingStateComponent`; no caller (the
//   scalar deleting destructor inlines it; an unreferenced COMDAT the linker kept).
// Identity (proven): (1) it stores the three NUISystem::CDynamicList vtables 0x01246E44 (+0x00), 0x01246E20 (+0x04), 0x01246E18
//   (+0x18) (rtti-vtables.tsv), and CDynamicList's scalar deleting destructor 0x00541870 (slot 0 of 0x01246E44; the +4 / +0x18
//   thunks 0x00541850 / 0x00541860 adjust into it) inlines exactly this body before its flag test; (2) Ego_r.pdb spells
//   ??1CDynamicList@NUISystem@@UAE@XZ (donor 0x005BA8C0) inside the CDynamicList block (SetSelectionIndex, Update, ??1,
//   RemoveChild, DeleteChild, GetDataFromDef, ctor), and retail keeps that block here (SetSelectionIndex 0x00540F50 ..
//   DeleteChild 0x00541230, this row, GetDataFromDef 0x00541390, ctor 0x005415F0); its only non-trivial member is
//   ScrollingChildren (vector<CComponent*>, Ego_r +0x1A4, retail +0x174 as the landed Initialise 0x00540DF0 / ??_G pin it). The
//   catalog label "CParticleEffect::~CParticleEffect" is propagated.
// Callees: free 0x00BFEA14 (~_Vector_base's deallocate), NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0.
// Shape: a user-declared empty virtual destructor (it stores all three vtables; an implicit one would store none), the
//   ScrollingChildren STLport vector of pointers frees its block under the null test, then the base destructor.
// Layout: NUISystem::CComponent (CUIInterface, CObserver +4, CActionParam +0x18; retail 0x134 bytes) / CChangingStateComponent
//   (retail 0x15C) as the landed ~CChangingStateComponent 0x0052CCF0; CDynamicList members from Ego_r.pdb 0x30 lower. No engine
//   header exists for these NUISystem classes (engine/CObserver.h is a flattened global-namespace layout).
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
extern "C" void __cdecl free(void* block);                      // 0x00BFEA14
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CChangingStateComponent.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; enum EEvent; }
// namespace std
// namespace std

namespace NUISystem {


class C2DVector {
public:
    float X;
    float Y;
};

class CDynamicList : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CDynamicList();
    virtual void Update(float);
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void ChangeState(unsigned long);
    virtual void ResetPositions();
    virtual unsigned long GetSelectedIndex();
    virtual void SetSelectionIndex(unsigned long);
    virtual void ScrollSelectionUp();
    virtual void ScrollSelectionDown();
    virtual void RemoveChild(unsigned long);
    virtual void InsertChild(unsigned long, CCountedPointer<NUISystem::CComponent> &);
    virtual void DeleteChild(unsigned long);
    virtual std::vector<NUISystem::CComponent *,std::allocator<NUISystem::CComponent *> > &GetScrollingChildren();
       // vtables 0x01246E44 / 0x01246E20 / 0x01246E18, retail 0x180 bytes
public:
    CDynamicList(long id);                                  // 0x005415F0
    int                       BInitialised;                 // +0x15c
    C2DVector                 PositionOffset;               // +0x160
    long                      TopIndex;                     // +0x168
    long                      SelectionIndex;               // +0x16c
    long                      NumVisible;                   // +0x170
    std::vector<CComponent*>  ScrollingChildren;            // +0x174
};

CDynamicList::~CDynamicList()
{
}
} // namespace NUISystem