// Leaf: ??$GFSerialiseVectorBinaryIn@VCDegradableInfo@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCDegradableInfo@@V?$allocator@VCDegradableInfo@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDegradableInfo.h"
#include "engine/CPersistTraits.h"

inline CDegradableInfo::CDegradableInfo() {}
template<> __declspec(noinline) void CPersistTraits<CDegradableInfo>::TransferBinaryIn(CMemoryDataInputStream& stream,CDegradableInfo& value)
{
    value.HealthPercentage=stream.ReadFloat();
    stream.Read(&value.EngineGraphic,sizeof(value.EngineGraphic));
    value.SmashParticleEmitter=stream.ReadSLONG();
    value.BlocksNavigation=stream.ReadEBOOL();
    stream.ReadSLONG();
}
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream&,std::vector<CDegradableInfo>&);