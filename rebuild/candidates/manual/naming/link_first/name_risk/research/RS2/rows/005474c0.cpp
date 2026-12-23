// NUISystem::CSwappingStateComponent::~CSwappingStateComponent() -- store the class's three vtables, free the SwappingStates vector storage, then run ~CChangingStateComponent
// Leaf: ??1CSwappingStateComponent@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005474C0, 50 bytes, thiscall, tail `jmp ~CChangingStateComponent`; no caller (the scalar
//   deleting destructor 0x00547AB0 inlines the same body; an unreferenced COMDAT the linker kept).
// Identity (proven): (1) it stores the three NUISystem::CSwappingStateComponent vtables 0x012485AC (+0x00), 0x01248584 (+0x04),
//   0x0124857C (+0x18) (rtti-vtables.tsv), and the class's ??_G 0x00547AB0 (slot 0 of 0x012485AC) expands exactly this body
//   before its flag test; (2) Ego_r.pdb / FableWin.pdb ??1CSwappingStateComponent@NUISystem@@UAE@XZ (Ego_r donor 0x005C1290, in
//   the class block Initialise / Update / ??1 / GetDataFromDef / ctor that retail keeps at Initialise 0x00547360 / Update 0x00547380 /
//   this row). Its only non-trivial member is SwappingStates (Ego_r vector<pair<unsigned long, float> > at +0x18C, retail +0x15C).
//   The catalog label "CParticleEffect::~CParticleEffect" is propagated.
// Callees: free 0x00BFEA14 (~_Vector_base's deallocate), NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0.
// Shape: a user-declared virtual destructor with an empty body (it stores all three vtables; an implicit one would store none),
//   then the STLport vector frees its block under the null test (trivial pair: no element loop), then the base destructor;
//   the same model as the landed ~CDynamicList 0x00541350.
// Layout: NUISystem::CComponent (CUIInterface, CObserver +4, CActionParam +0x18; retail 0x134 bytes) / CChangingStateComponent
//   (retail 0x15C) as the landed ~CChangingStateComponent 0x0052CCF0; CSwappingStateComponent members from Ego_r.pdb 0x30 lower.
//   No engine header exists for these NUISystem classes.
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
extern "C" void __cdecl free(void* block);                      // 0x00BFEA14
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CChangingStateComponent.h"
// namespace std

namespace NUISystem {



class CSwappingStateComponent : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CSwappingStateComponent();
    virtual void Initialise();
    virtual void Update(float);
    virtual bool IsRandomSwap() const;
   // vtables 0x012485AC / 0x01248584 / 0x0124857C, retail 0x170 bytes
public:
    std::vector<std::pair<unsigned long, float> > SwappingStates;   // +0x15c
    float         LastSwapTime;                             // +0x168
    unsigned long Seed;                                     // +0x16c
};

CSwappingStateComponent::~CSwappingStateComponent()
{
}
} // namespace NUISystem