// Leaf: ?LoadGameState@CWorldMap@@QAEXAAVCPersistContext@@@Z
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CONSOLE_COMMENT_LIST_OWNER_PASS29
#define FABLE_RETAIL_CPERSISTCONTEXT_CWORLDMAP_FRIEND
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_TRANSFERGAMESTATE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_ISBINARY
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES
#define FABLE_RETAIL_CWORLDMAP_LOADGAMESTATE
#define FABLE_RETAIL_CWORLDMAP_LOADFROMFILE
#define FABLE_RETAIL_CREGION_LOADBINARY
#define FABLE_RETAIL_CREGION_LOADFROMFILE
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER_READQUOTED
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMapInfo.h"
#include "engine/CRegion.h"
#include "engine/CStringParser.h"
#include "engine/CWorldMap.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/NProgressDisplay.h"

void CWorldMap::LoadGameState(CPersistContext& context)
{
    if (context.IsBinary()) {
        unsigned long count = 0;
        {
            context.CheckCRC("");
            CPersistTraits<unsigned long> traits;
            switch (context.Mode) {
            case CPersistContext::MODE_LOAD_BINARY: traits.TransferBinaryIn(*context.PLoadStream, count); break;
            case CPersistContext::MODE_SAVE_BINARY: traits.TransferBinaryOut(*context.PSaveStream, count); break;
            }
        }
        Regions.resize(count);
        for (unsigned long i = 1; i < count; ++i) {
            CCharString name;
            context.Transfer(name);
            Regions[i].Name = name;
            Regions[i].TransferGameState(context);
        }
        return;
    }
    CStringParser* parser = context.GetPParser();
    parser->SkipWhitespace();
    while (!parser->AtEnd()) {
        CCharString keyword = parser->ReadAsStringUntilWhitespace();
        parser->SkipWhitespace();
        CCharString name;
        parser->ReadNextItemAsQuotedString(name);
        long index = GetRegionNumberFromName(name);
        if (index > 0) {
            CCharString body = parser->ReadAsStringUntilPastString("END_REGION");
            CStringParser regionParser(body, 0, CCharString(""), 0);
            CPersistContext regionContext(regionParser, 0, true, 0, 0, 0);
            Regions[index].TransferGameState(regionContext);
        }
        else
            parser->SkipPastString("END_REGION");
        parser->SkipWhitespace();
    }
}
