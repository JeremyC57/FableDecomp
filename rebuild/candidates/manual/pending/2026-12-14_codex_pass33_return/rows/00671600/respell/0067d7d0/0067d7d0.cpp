// Leaf: ?TransferBinaryOut@?$CPersistTraits@VCEngineGraphic@@@@QAEXAAVCDataOutputStream@@ABVCEngineGraphic@@@Z
// Flags: /O2 /Oy
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_ENGINE_GRAPHIC_PASS33
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
void CPersistTraits<CEngineGraphic>::TransferBinaryOut(CDataOutputStream& stream, const CEngineGraphic& value)
{
    stream.WriteSLONG(value.Type);
    stream.WriteULONG(value.BankIndex);
    stream.WriteFloat(value.AnimStep);
    stream.WriteFloat(value.RenderSizeX);
    stream.WriteEBOOL(value.AdditiveAlpha);
}