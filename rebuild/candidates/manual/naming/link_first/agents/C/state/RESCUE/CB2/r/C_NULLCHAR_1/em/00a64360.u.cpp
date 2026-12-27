// CGenericVar::ReadFromParser(CStringParser& parser) -- read the variable's value from the parser according to its type (1 long, 2 unsigned long, 3 float, 4 bool, 5 quoted string); false for an unknown type
// Leaf: ?ReadFromParser@CGenericVar@@QAE_NAAVCStringParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A64360, 80 bytes incl. the 5-entry jump table, `ret 4`.
// Callees (all tail jumps but the string arm): ReadFromParserAsSLONG 0x00A640D0, ReadFromParserAsULONG 0x00A64130,
//   ReadFromParserAsFloat 0x00A641A0, ReadFromParserAsBool 0x00A64230, and for the string arm the inlined
//   ReadFromParserAsString = CStringParser::ReadNextItemAsQuotedString(&ValString) 0x009BA1D0.
// Shape: the arms are laid out float, string, bool, long, ulong, as in the landed CGenericVarRef::ReadFromParser 0x00A63FC0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_READQUOTED
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_READFROMPARSERAS
#include "engine/CStringParser.h"
#include "engine/CGenericVar.h"

// lib_generic_var.cpp 152-154 in FableWin.pdb: an ordinary function there; Fable.exe has it expanded in
// ReadFromParser; its own copy in Fable.exe is 0x00A64190, which has no row yet.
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
