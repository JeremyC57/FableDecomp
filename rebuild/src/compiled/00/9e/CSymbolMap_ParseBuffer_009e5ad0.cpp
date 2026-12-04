// Leaf: ?ParseBuffer@CSymbolMap@@IAE_NPBD@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_SYMBOLMAP_READ_BUFFER
#define FABLE_RETAIL_SYMBOLMAP_ENUM_PASS29
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#include "engine/CStringParser.h"
#include "engine/CSymbolMap.h"

bool CSymbolMap::ParseBuffer(const char* buffer)
{
    CStringParser parser(buffer, 0, CCharString(""), 0);
    CParsedItem item;
    while (parser.SkipPastString("enum")) {
        if (!ParseEnum(parser))
            return false;
    }
    return true;
}
