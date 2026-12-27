// CGenericVar::ReadFromParserAsBool(CStringParser& parser) -- the words TRUE and FALSE, in any letters, set ValBool
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A64230. Callees: CStringParser::ReadNextItem 0x009BA080, CParsedItem::GetString 0x009B9880.
// Name: protected (IAE) in the PDBs.
// Leaf: ?ReadFromParserAsBool@CGenericVar@@IAE_NAAVCStringParser@@@Z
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
    if (parser.ReadNextItem(item) && item.IsString()) {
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
