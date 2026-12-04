// Leaf: ?Transfer@CDegradableDef@@UAEXAAVCPersistContext@@@Z
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NODEFAULT
// CDegradableDef::Transfer -- persist degradation stages and sort parsed stages by decreasing health
// Flags: none
// Retail: 0067e290,273 bytes,virtual thiscall.
#define FABLE_RETAIL_CDEGRADABLEDEF_BINARY_GRAPHIC
#define FABLE_RETAIL_CDEGRADABLEDEF_ORIGINAL_FUNCTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT_ISPARSINGTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDegradableDef.h"
#include "engine/CPersistContext.h"

void CDegradableDef::Transfer(CPersistContext& transfer)
{
    {
        bool& value = Degradable;
        transfer.CheckCRC("");
        CPersistTraits<bool> traits;
        switch (transfer.Mode) {
        case CPersistContext::MODE_LOAD_BINARY:
            traits.TransferBinaryIn(*transfer.PLoadStream,value);
            break;
        case CPersistContext::MODE_SAVE_BINARY:
            traits.TransferBinaryOut(*transfer.PSaveStream,value);
            break;
        }
    }
    {
        EEngineGraphicType& graphic = GraphicType;
        transfer.CheckCRC("");
        CPersistTraits<EEngineGraphicType> traits;
        switch (transfer.Mode) {
        case CPersistContext::MODE_LOAD_BINARY:
            traits.TransferBinaryIn(*transfer.PLoadStream,graphic);
            break;
        case CPersistContext::MODE_SAVE_BINARY:
            traits.TransferBinaryOut(*transfer.PSaveStream,graphic);
            break;
        }
    }
    {
        bool& value = InitiallyBlocksNavigation;
        transfer.CheckCRC("");
        CPersistTraits<bool> traits;
        switch (transfer.Mode) {
        case CPersistContext::MODE_LOAD_BINARY:
            traits.TransferBinaryIn(*transfer.PLoadStream,value);
            break;
        case CPersistContext::MODE_SAVE_BINARY:
            traits.TransferBinaryOut(*transfer.PSaveStream,value);
            break;
        }
    }
    transfer.TransferVector(Degradations);
    if (transfer.IsParsingText()) {
        std::sort(Degradations.begin(), Degradations.end(), CIsHealth1GTHealth2());
        std::for_each(Degradations.begin(), Degradations.end(), CSetEngineGraphicType(GraphicType));
    }
}