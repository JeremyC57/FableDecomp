// NUISystem::CParticleEffect::CParticleEffect(long owner) -- CChangingStateComponent(owner), the three vtables of this class, the effect pointer at +0x15c nulled, then GetDataFromDef()
// Leaf: ??0CParticleEffect@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00544010, length 54 bytes.
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50, GetDataFromDef @ 0x00543FA0 (on `this`, in the constructor body).
// Vtables 0x0124735C / 0x01247338 / 0x01247330 (rtti-vtables.tsv: NUISystem::CParticleEffect): the class overrides virtuals of its primary base and of the two interface
// bases at +4 and +0x18, so its constructor stores three vtables right after the base constructor returns. The bases' sizes are not in
// the PDB; the base is modelled as an opaque block up to the first own member. The chunk label "CDraggableInto::CDraggableInto" names the
// third body of the three; the other two are its ancestors (rtti-vtables.tsv).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CPARTICLEEFFECT_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CParticleEffect.h"
#include "engine/CParticleEmitter.h"
namespace NUISystem {
// inline here, so that the deleting destructor of this unit expands it as 0x005440B0 does
FABLE_FORCEINLINE CParticleEffect::~CParticleEffect()
{
    if (PHandle) {
        PHandle->Kill();
        PHandle = 0;
    }
}

// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks

CParticleEffect::CParticleEffect(long def)
    : CChangingStateComponent(def)
    , PHandle(0)
{
    GetDataFromDef();
}
}
