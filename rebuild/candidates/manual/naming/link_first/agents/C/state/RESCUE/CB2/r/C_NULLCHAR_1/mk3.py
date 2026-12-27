exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NULLCHAR_1/mk2.py').read().split("ov('CConsoleCommandLine.h'")[0])
ov('CGenericVar.h',[('''    float GetFloat() const { return ValFloat; }
''','''#if defined(FABLE_RETAIL_CGENERICVAR_READFROMPARSERAS) && !defined(FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29)
    bool ReadFromParser(class CStringParser& parser);                      // 0x00A64360, all three PDBs (public)
#endif
    float GetFloat() const { return ValFloat; }
'''),('''protected:
    EGenericVarType Type;
''','''protected:
#ifdef FABLE_RETAIL_CGENERICVAR_READFROMPARSERAS
    // Opt-in (rows 0x00A64230, 0x00A64360): the five protected readers, one per type, as all three PDBs have them. ReadFromParserAsString is
    // inline in 0x00A64360 and has no address of its own; it needs FABLE_RETAIL_CSTRINGPARSER_READQUOTED. The others are declarations only.
    bool ReadFromParserAsFloat(class CStringParser& parser);               // 0x00A641A0
    bool ReadFromParserAsBool(class CStringParser& parser);                // 0x00A64230
    bool ReadFromParserAsSLONG(class CStringParser& parser);               // 0x00A640D0
    bool ReadFromParserAsULONG(class CStringParser& parser);               // 0x00A64130
    bool ReadFromParserAsString(class CStringParser& parser);
#endif
    EGenericVarType Type;
''')])
B='''    CParsedItem item;
    if (parser.ReadNextItem(item) && item.IsString()) {
        if (item.GetString().EqualsCaseInsensitive("TRUE")) {
            %s = true;
            return true;
        }
        if (item.GetString().EqualsCaseInsensitive("FALSE")) {
            %s = false;
            return true;
        }
    }
    return false;
}
'''
D='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CPARSEDITEM_ISSTRING
'''
open(R+'e/00a64230.cpp','w').write(D+'''#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_READFROMPARSERAS
#include "engine/CStringParser.h"
#include "engine/CGenericVar.h"

bool CGenericVar::ReadFromParserAsBool(CStringParser& parser)
{
'''+B%('ValBool','ValBool'))
open(R+'e/00a63db0.cpp','w').write(D+'''#define FABLE_RETAIL_CGENERICVAR_PASS27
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
'''+B%('*PBool','*PBool'))

open(R+'e/00a64360.cpp','w').write("""#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_READQUOTED
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_READFROMPARSERAS
#include "engine/CStringParser.h"
#include "engine/CGenericVar.h"

inline bool CGenericVar::ReadFromParserAsString(CStringParser& parser)
{
    return parser.ReadNextItemAsQuotedString(ValString);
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
""")
