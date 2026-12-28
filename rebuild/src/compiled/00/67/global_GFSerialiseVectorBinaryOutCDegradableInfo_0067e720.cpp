// Leaf: ??$GFSerialiseVectorBinaryOut@VCDegradableInfo@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCDegradableInfo@@V?$allocator@VCDegradableInfo@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3 /Gr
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
template<> inline void CPersistTraits<CDegradableInfo>::TransferBinaryOut(CDataOutputStream& stream,const CDegradableInfo& value)
{
    stream.WriteFloat(value.HealthPercentage);
    stream.Write(&value.EngineGraphic,sizeof(value.EngineGraphic));
    stream.WriteSLONG(value.SmashParticleEmitter);
    stream.WriteEBOOL(value.BlocksNavigation);
    stream.WriteSLONG(0x01ab6ce3);
}
template<class T>
void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream& stream,std::vector<T>& value)
{
    CPersistTraits<T> traits;
    long count=value.size();
    stream.WriteSLONG(count);
    for(long i=0;i<count;++i)
        traits.TransferBinaryOut(stream,value[i]);
}
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream&,std::vector<CDegradableInfo>&);