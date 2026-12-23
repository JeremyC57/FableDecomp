// NUISystem::CParticleEffect::~CParticleEffect() -- store the class's three vtables, kill the owned particle emitter and clear the pointer, then run ~CChangingStateComponent
// Leaf: ??1CParticleEffect@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00543CF0, 56 bytes, thiscall, tail `jmp ~CChangingStateComponent`; no caller (the scalar
//   deleting destructor 0x005440B0 inlines the same body; an unreferenced COMDAT the linker kept).
// Identity (proven): (1) it stores the three NUISystem::CParticleEffect vtables 0x0124735C (+0x00), 0x01247338 (+0x04), 0x01247330
//   (+0x18) (rtti-vtables.tsv), and the class's ??_G 0x005440B0 (slot 0 of 0x0124735C) expands exactly this body before its flag
//   test; (2) Ego_r.pdb / FableWin.pdb ??1CParticleEffect@NUISystem@@UAE@XZ (Ego_r donor 0x005BD500, first of the class block
//   ??1 / Update / Draw / Initialise / ChangeState / GetDataFromDef / ctor; retail keeps this row first, then Initialise 0x00543D30,
//   ChangeState 0x00543DF0, Update 0x00543ED0, Draw 0x00543EE0, GetDataFromDef 0x00543FA0, ctor 0x00544010).
//   The catalog label "CParticleEffect::~CParticleEffect" lacks the NUISystem namespace.
// Callees: NParticleEngine::CParticleEmitter::Kill() 0x00AEE8C0 (Ego_r ?Kill@CParticleEmitter@NParticleEngine@@QAEXXZ; the
//   landed CTCDParticleEmitter::OnKill 0x006E0A60 calls it on its CIntelligentPointer<NParticleEngine::CParticleEmitter>),
//   NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0.
// Shape: a user virtual destructor `if (PHandle) { PHandle->Kill(); PHandle = 0; }`; VC7.1 hoists the PHandle load above the
//   three vtable stores (as the ??_G 0x005440B0).
// Layout: NUISystem::CComponent / CChangingStateComponent (retail 0x15C) as the landed ~CChangingStateComponent 0x0052CCF0;
//   CParticleEffect members from Ego_r.pdb 0x30 lower: PHandle (CParticleEmitter*) +0x15C, EffectIndex +0x160 (retail 0x164 bytes).
//   No engine header exists for these NUISystem classes.
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
extern "C" void __cdecl free(void* block);                      // 0x00BFEA14
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CChangingStateComponent.h"
class CEnginePrimitiveHandle; class CIEngine;
namespace NUISystem { class CComponent; }
// namespace std

namespace NUISystem {


} // namespace NUISystem

namespace NParticleEngine {
class CParticleEmitter {
public:
    void Kill();                                            // 0x00AEE8C0
};
}

namespace NUISystem {
class CParticleEffect : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CParticleEffect();
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
    virtual void Initialise();
    virtual void ChangeState(unsigned long);
    virtual void Update(float);
    // vtables 0x0124735C / 0x01247338 / 0x01247330
public:
    NParticleEngine::CParticleEmitter* PHandle;             // +0x15c
    unsigned long                      EffectIndex;         // +0x160
};

CParticleEffect::~CParticleEffect()
{
    if (PHandle) {
        PHandle->Kill();
        PHandle = 0;
    }
}
} // namespace NUISystem