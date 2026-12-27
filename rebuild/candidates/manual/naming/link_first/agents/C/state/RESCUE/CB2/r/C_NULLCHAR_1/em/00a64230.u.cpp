#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CPARSEDITEM_ISSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_READFROMPARSERAS
#include "engine/CStringParser.h"
#include "engine/CGenericVar.h"

bool CGenericVar::ReadFromParserAsBool(CStringParser& parser)
{
    CParsedItem item;
    if ((parser.ReadNextItem(item), true) && item.IsString()) {
        if (item.GetString().EqualsCaseInsensitive("TRUE")) {
            ValBool = true;
            return true;
        }
        if (item.GetString().EqualsCaseInsensitive("FALSE")) {
            ValBool = false;
            return true;
        }
    }
    return false;
}
