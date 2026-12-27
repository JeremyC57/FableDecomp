#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CPARSEDITEM_ISSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#include "engine/CStringParser.h"
#include "engine/CGenericVar.h"

class CGenericVarRef {                  // the class of all three PDBs; no shared header exists yet
    bool ReadFromParserAsBool(CStringParser& parser);
    EGenericVarType Type;               // +0x00
    union {                             // +0x04
        CCharString* PString;
        long* PSLONG;
        bool* PBool;
        float* PFloat;
    };
};

bool CGenericVarRef::ReadFromParserAsBool(CStringParser& parser)
{
    CParsedItem item;
    if ((parser.ReadNextItem(item), true) && item.IsString()) {
        if (item.GetString().EqualsCaseInsensitive("TRUE")) {
            *PBool = true;
            return true;
        }
        if (item.GetString().EqualsCaseInsensitive("FALSE")) {
            *PBool = false;
            return true;
        }
    }
    return false;
}
