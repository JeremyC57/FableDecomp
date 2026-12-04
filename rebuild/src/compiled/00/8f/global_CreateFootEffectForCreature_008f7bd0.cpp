// Leaf: ?CreateFootEffectForCreature@NCombatActionHelpers@@YIXAAVCThingCreatureBase@@JABVCWorldMap@@ABVCGameDefinitionManager@@ABVC3DVector@@PAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_CTOR_FORCEINLINE
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_VECTORKEY_PASS26
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"

template<> inline void std::vector<CCharString>::_M_insert_overflow(CCharString*, const CCharString&, const std::__false_type&, unsigned int, bool);

class CWorldMap;
class CGameDefinitionManager;
namespace NGlobalConsole { extern bool CombatParticleEffects; }
namespace NCombatActionHelpers {
extern CCharString WeaponPosLeftFootHelperName;
extern CCharString WeaponPosRightFootHelperName;
__declspec(noinline) bool FABLE_FASTCALL GetDustCreationHelperNames(const CThing&, std::vector<CCharString>& names)
{
    names.push_back(WeaponPosLeftFootHelperName);
    names.push_back(WeaponPosRightFootHelperName);
    return true;
}

void FABLE_FASTCALL CreateFootEffectForCreature(CThingCreatureBase& creature, long effect,
                                               const CWorldMap&, const CGameDefinitionManager&,
                                               const C3DVector& direction, std::vector<CThing*>* output)
{
    if (!NGlobalConsole::CombatParticleEffects || !effect)
        return;

    std::vector<CCharString> bones;
    if (GetDustCreationHelperNames(creature, bones)) {
        for (std::vector<CCharString>::iterator it = bones.begin(); it != bones.end(); ++it) {
            CThing* emitter = CTCDParticleEmitter::Create(effect, creature.GetPos(), false);
            if (emitter) {
                if (output)
                    output->push_back(emitter);
                CTCDParticleEmitter* driver = 0;
                emitter->PeekTCDriver(&driver);
                driver->AttachToThing(creature, 12, *it, 0, 0.0f);
                std::pair<unsigned long, C3DVector> parameter(NParticleEngine::MAKE_VECTOR_PARAM_FROM_BASE(0, "DIRECTION"), direction);
                NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> parameters;
                parameters.VectorParams.push_back(parameter);
                driver->SetEmitterUpdateParameters(parameters);
            }
        }
    }
}
}
