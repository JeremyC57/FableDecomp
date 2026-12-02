// Leaf: ?SetCODASourceProperty@CCodaEAX@@AAEHIW4EAXGUID@@IPAXI@Z
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
// SDK CODAApi/Dbg identifies this method. TLC writes a full integer 0/1 on return.
#define FABLE_RETAIL_EAX30_LISTENER_ORIGINAL_TAG
#define FABLE_RETAIL_CCODAEAX_DISPATCH
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CCodaEAX.h"
#include "engine/CCoda2DSource.h"
#include "engine/CCoda3DSource.h"
#include <stddef.h>
#include <string.h>
#ifdef _MSC_VER
#pragma intrinsic(memset)
#endif
// v clamped to [lo, hi] (the bound on the side it fell out of).
#define EAX_CLAMP(v, lo, hi) (((v) <= (hi) && (v) >= (lo)) ? (v) : (((v) > (hi)) ? (hi) : (lo)))
// Store v clamped to [lo, hi] into both the voice's applied copy and the parameter block.
#define EAX_CLAMP_TO(applied, parameter, v, lo, hi) \
    if ((v) <= (hi) && (v) >= (lo)) { applied = (v); parameter = (v); } \
    else { applied = ((v) > (hi)) ? (hi) : (lo); parameter = ((v) > (hi)) ? (hi) : (lo); }

int CCodaEAX::SetCODASourceProperty(unsigned int source, EAXGUID guid, unsigned int id, void* data, unsigned int size)
{
    EAXSOURCE_tag* voice = reinterpret_cast<EAXSOURCE_tag*>(static_cast<size_t>(source));
    int result = 0;
    CCodaSource* owner = static_cast<CCodaSource*>(voice->CODA_hSource);
    if (!owner)
        return 0;
    if (!id || data) {
        _C3DSOURCEENVFX parameters;
        memset(&parameters, 0, sizeof(parameters));
        if (guid == EAX3B) {
            long direct = EAX_CLAMP(voice->EAX30BP.lDirect, -10000, 0);
            long directHF = EAX_CLAMP(voice->EAX30BP.lDirectHF, -10000, 0);
            EAX_CLAMP_TO(voice->CODA_Environment.iEnvironment, parameters.iEnvironment, voice->EAX30BP.lRoom, -10000, 0)
            EAX_CLAMP_TO(voice->CODA_Environment.iEnvironmentHF, parameters.iEnvironmentHF, voice->EAX30BP.lRoomHF, -10000, 0)
            EAX_CLAMP_TO(voice->CODA_Environment.iObstruction, parameters.iObstruction, voice->EAX30BP.lObstruction, -10000, 0)
            EAX_CLAMP_TO(voice->CODA_Environment.fObstructionLFRatio, parameters.fObstructionLFRatio,
                         voice->EAX30BP.flObstructionLFRatio, 0.0f, 1.0f)
            EAX_CLAMP_TO(voice->CODA_Environment.iOcclusion, parameters.iOcclusion, voice->EAX30BP.lOcclusion, -10000, 0)
            EAX_CLAMP_TO(voice->CODA_Environment.fOcclusionLFRatio, parameters.fOcclusionLFRatio,
                         voice->EAX30BP.flOcclusionLFRatio, 0.0f, 1.0f)
            EAX_CLAMP_TO(voice->CODA_Environment.fRolloffFactor, parameters.fRolloffFactor,
                         voice->EAX30BP.flRoomRolloffFactor, 0.0f, 10.0f)
            EAX_CLAMP_TO(voice->CODA_Environment.fAirAbsorptionFactor, parameters.fAirAbsorptionFactor,
                         voice->EAX30BP.flAirAbsorptionFactor, 0.0f, 10.0f)
            EAX_CLAMP_TO(voice->CODA_Environment.iExclusion, parameters.iExclusion, voice->EAX30BP.lExclusion, -10000, 0)
            EAX_CLAMP_TO(voice->CODA_Environment.fExclusionLFRatio, parameters.fExclusionLFRatio,
                         voice->EAX30BP.flExclusionLFRatio, 0.0f, 1.0f)
            result = 1;
            if (owner->Is3D()) {
                CCoda3DSource* object = owner->Get3D();
                object->SetDirect(direct);
                object->SetDirectHF(directHF);
                object->SetEnvFxParams(parameters);
            } else {
                owner->Get2D()->SetDirectLevel(direct);
                owner->Get2D()->SetReverbLevel(parameters.iEnvironment);
            }
        }
    }
    return result;
}
