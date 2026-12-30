// NParticleEngine::CPSCAttractor::DatabaseSerialise(CPersistContext& context, const CEmitterDatabaseSerialiseInfo&) -- persist the attractor settings by name
// Leaf: ?DatabaseSerialise@CPSCAttractor@NParticleEngine@@UAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B18110, 640 bytes, slot 17 of the CPSCAttractor vtable 0x012A04AC.
// Name: Ego_r.pdb and FableWin.pdb.
// Data: names "AttractorEnabled" .. "AttractorUserPointsArray" 0x012A060C..0x012A052C.
// Shape: the zero default of the points is made once inside the guard of the loop (`if (i < size) { ... do ... while }`); the point names are the
//   literal advanced by the index, as in retail.
// Model: engine/CPSCAttractor.h, engine/CPersistContext.h and engine/CPersistTraits.h; no class of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY
#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
#define FABLE_RETAIL_CPSCATTRACTOR_INTERPOLATE_PASS30
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CPSCAttractor.h"

namespace NParticleEngine {
void CPSCAttractor::DatabaseSerialise(CPersistContext& context, const CEmitterDatabaseSerialiseInfo&)
{
    {
        bool temp = AttractorEnabled;
        context.Transfer("AttractorEnabled", temp);
        AttractorEnabled = temp;
    }
    {
        bool temp = AttractorUseParamPosition;
        context.Transfer("AttractorUseParamPosition", temp);
        AttractorUseParamPosition = temp;
    }
    if (context.IsSaving()) {
        context.Transfer("AttractorPositionParam", AttractorPositionParam);
        context.Transfer("AttractorPositionParamName", AttractorPositionParamName);
    } else {
        CCharString temp;
        context.Transfer("AttractorPositionParam", temp);
        AttractorPositionParam = temp.GetCRC();
        context.Transfer("AttractorPositionParamName", temp);
        AttractorPositionParamName = temp.GetCRC();
    }
    context.Transfer("AttractorInfluenceRadius", AttractorInfluenceRadius);
    context.Transfer("AttractorInfluenceForce", AttractorInfluenceForce);
    context.Transfer("AttractorInfluenceFallOffType", AttractorInfluenceFallOff);
    long size = AttractorUserPointsArray.size();
    context.Transfer("AttractorUserPointsArraySize", size);
    AttractorUserPointsArray.resize(size);
    long i = 0;
    if (i < size) {
        C3DVector zero(0.0f, 0.0f, 0.0f);
        do {
            context.Transfer("AttractorUserPointsArray" + i, AttractorUserPointsArray[i], zero);
        } while (++i < size);
    }
}
}
