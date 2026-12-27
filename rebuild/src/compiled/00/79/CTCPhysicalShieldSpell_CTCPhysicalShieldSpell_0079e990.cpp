// CTCPhysicalShieldSpell::~CTCPhysicalShieldSpell() -- lets the two effects of the shield fade out when they live, then the members
// Leaf: ??1CTCPhysicalShieldSpell@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079E990, 268 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CTCDParticleEmitter::EnterTimelineEnd 0x006E05F0, free 0x00BFEA14,
//   CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10, CTCBase::~CTCBase 0x00686830.
// Class table: 0x0126C53C.
// Unit: the file also has 0x0079F510, as in Fable.exe.
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_BRIAR_ROSE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCPhysicalShieldSpell.h"

// Class records of Ego_r.pdb and FableWin.pdb: protected FadeOutEffect(CThing*). Expanded twice in retail.
inline void CTCPhysicalShieldSpell::FadeOutEffect(CThing* thing)
{
    if (thing && !thing->IsDead()) {
        CTCDParticleEmitter* emitter = 0;
        thing->GetTC(TCI_PARTICLE_EMITTER, &emitter);
        emitter->EnterTimelineEnd();
    }
}

CTCPhysicalShieldSpell::~CTCPhysicalShieldSpell()
{
    FadeOutEffect(ShieldEffect.Get());
    FadeOutEffect(SwirlyEffect.Get());
}
