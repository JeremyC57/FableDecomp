// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCEngineGraphic@@@@QAEXAAVCMemoryDataInputStream@@AAVCEngineGraphic@@@Z
// Flags: /O2 /Oy
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_ENGINE_GRAPHIC_PASS33
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
void CPersistTraits<CEngineGraphic>::TransferBinaryIn(CMemoryDataInputStream& stream, CEngineGraphic& value)
{
    value.Type = static_cast<unsigned char>(stream.ReadSLONG());
    value.BankIndex = stream.ReadULONG();
    value.AnimStep = stream.ReadFloat();
    value.RenderSizeX = stream.ReadFloat();
    value.AdditiveAlpha = stream.ReadEBOOL();
}
