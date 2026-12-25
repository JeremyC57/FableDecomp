#ifndef FABLE_ENGINE_NUISYSTEM_CPARTICLEEFFECT_H
#define FABLE_ENGINE_NUISYSTEM_CPARTICLEEFFECT_H
#ifdef FABLE_RETAIL_CPARTICLEEFFECT_OVERRIDES
#ifndef FABLE_RETAIL_CPARTICLEEFFECT_FORWARDS
#define FABLE_RETAIL_CPARTICLEEFFECT_FORWARDS
#endif
#endif
// NUISystem::CParticleEffect (new, chunk 765): RTTI .?AVCParticleEffect@NUISystem@@, single direct base NUISystem::CChangingStateComponent at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x0124735C (+0, slot 0 the ??_G 0x005440B0), 0x01247338 (+4, CObserver) and 0x01247330 (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CParticleEffect@NUISystem@@QAE@J@Z, ??0CParticleEffect@NUISystem@@QAE@ABV01@@Z, ??1CParticleEffect@NUISystem@@UAE@XZ.
// Ego_r.pdb members PHandle (CParticleEmitter*) +396, EffectIndex +400 (struct_layouts_egor.tsv) sit 0x30 lower in retail
// (retail CChangingStateComponent is 0x15C): the constructor 0x00544010 clears +0x15C before GetDataFromDef 0x00543FA0.
// Overrides are not declared (no row calls them).
#include "engine/NUISystem_CChangingStateComponent.h"
#ifdef FABLE_RETAIL_CPARTICLEEFFECT_OVERRIDES
namespace NParticleEngine { class CParticleEmitter; }                   // Ego_r.pdb: the emitter is in this namespace (Kill 0x00AEE8C0)
#else
class CParticleEmitter;
#endif
namespace NUISystem {
class CParticleEffect : public CChangingStateComponent {
public:
    CParticleEffect(long);
    CParticleEffect(const CParticleEffect&);
    virtual ~CParticleEffect();
#ifdef FABLE_RETAIL_CPARTICLEEFFECT_OVERRIDES
    // Opt-in (kit C_UITABLES_2): the slots in which the table 0x0124735C differs from the base class's, as in Fable.exe;
    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change. It takes the older switches for the other slots along (top of the file).
    virtual void Draw(CIEngine&, CEnginePrimitiveHandle*, long, long*, CComponent*);//   2 0x00543EE0
    virtual void Initialise();                                          //  43 0x00543D30
    virtual void ChangeState(unsigned long);                            //  48 0x00543DF0
#endif
    void GetDataFromDef();                                          // 0x00543FA0
protected:
#ifdef FABLE_RETAIL_CPARTICLEEFFECT_OVERRIDES
    NParticleEngine::CParticleEmitter* PHandle;                     // +0x15c
#else
    CParticleEmitter* PHandle;                                      // +0x15c
#endif
    unsigned long EffectIndex;                                      // +0x160
#ifdef FABLE_RETAIL_CPARTICLEEFFECT_FORWARDS
    // Opt-in (PLAN6 producer P3, kit P3_NUIFWD; F1-H1, override of an existing NUISystem::CChangingStateComponent slot, declaration only, no new slot, no layout change):
    // Ego_r.pdb + FableWin.pdb ?Update@CParticleEffect@NUISystem@@UAEXM@Z: vtable slot 1 = 0x00543ED0, a jmp to the base body.
public:
    virtual void Update(float);                                         // 1 0x00543ED0
#endif
};
}
FABLE_STATIC_ASSERT_AT(29, sizeof(NUISystem::CParticleEffect) == 0x164);
#endif
