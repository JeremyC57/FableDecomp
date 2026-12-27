#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_READQUOTED
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_READFROMPARSERAS
#include "engine/CStringParser.h"
#include "engine/CGenericVar.h"

inline bool CGenericVar::ReadFromParserAsString(CStringParser& parser)
{
    return parser.ReadNextItemAsQuotedString(*(CCharString*)&ValBool);
}

bool CGenericVar::ReadFromParser(CStringParser& parser)
{
    switch (Type) {
    case GENERIC_VAR_FLOAT:
        return ReadFromParserAsFloat(parser);
    case GENERIC_VAR_STRING:
        return ReadFromParserAsString(parser);
    case GENERIC_VAR_BOOL:
        return ReadFromParserAsBool(parser);
    case GENERIC_VAR_SLONG:
        return ReadFromParserAsSLONG(parser);
    case GENERIC_VAR_ULONG:
        return ReadFromParserAsULONG(parser);
    default:
        return false;
    }
}
