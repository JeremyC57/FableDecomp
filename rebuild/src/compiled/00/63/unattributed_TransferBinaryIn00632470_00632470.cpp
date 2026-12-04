// Leaf: ?TransferBinaryIn@?$CPersistTraits@W4EEngineGraphicType@@@@QAEXAAVCMemoryDataInputStream@@AAW4EEngineGraphicType@@@Z
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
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


#include "engine/EEngineGraphicType.h"

template<> void CPersistTraits<EEngineGraphicType>::TransferBinaryIn(CMemoryDataInputStream& stream, EEngineGraphicType& value)
{
    value=static_cast<EEngineGraphicType>(stream.ReadSLONG());
}