// Leaf: ??$TransferMap@_NVCCharString@@@CPersistContext@@QAEXPBDAAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@AB_N@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_TRANSFERIN_BODY
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_TRANSFEROUT_BODY
#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
#define FABLE_RETAIL_CPERSISTCONTEXT_SETASFOUNDITEM
#define FABLE_RETAIL_GFSERIALISEMAPBINARY_DECL
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_CONSOLE_COMMENT_LIST_OWNER_PASS29
#include <string.h>
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
template<> void CPersistTraits<CCharString>::TransferIn(CPersistContext& context, CStringParser& parser, CCharString& value);
template<> void CPersistTraits<CCharString>::TransferOut(CPersistContext& context, CCharString& out, const CCharString& value);

template<> void CPersistContext::TransferMap<bool, CCharString>(const char* name, std::map<CCharString, bool>& map, const bool& defaultValue)
{
    CheckCRC(name);
    CPersistTraits<CCharString> keyTraits;
    switch (Mode) {
    case MODE_CLEAR:
        map.clear();
        return;
    case MODE_SAVE_BINARY:
        GFSerialiseMapBinaryOut(*PSaveStream, map);
        return;
    case MODE_LOAD_BINARY:
        GFSerialiseMapBinaryIn(*PLoadStream, map);
        return;
    case MODE_SAVE_TEXT: {
        for (std::map<CCharString, bool>::iterator it = map.begin(); it != map.end(); ++it) {
            std::map<CCharString, bool>::iterator entry = it;
            *PStringToSaveTo += name;
            *PStringToSaveTo += "[";
            keyTraits.TransferOut(*this, *PStringToSaveTo, (*entry).first);
            *PStringToSaveTo += "] ";
            CPersistTraits<bool> valueTraits;
            valueTraits.TransferOut(*this, *PStringToSaveTo, (*entry).second);
            *PStringToSaveTo += ";\r\n";
        }
        return;
    }
    default: {
        CStringParser parser(*PParser);
        long nameLength = strlen(name);
        while (!Finished && parser.SkipPastWholeString(name)) {
            long start = parser.GetStringPos() - nameLength;
            if (parser.ReadAsSymbol() == "[") {
                CPersistTraits<CCharString> traits;
                CCharString key;
                traits.TransferIn(*this, parser, key);
                if (parser.ReadAsSymbol() == "]") {
                    bool value;
                    std::map<CCharString, bool>::iterator old = map.find(key);
                    if (old != map.end())
                        value = (*old).second;
                    else if (UseDefaults)
                        value = defaultValue;
                    CPersistTraits<bool> valueTraits;
                    valueTraits.TransferIn(*this, parser, value);
                    SetAsFoundItem();
                    map.erase(key);
                    map.insert(std::map<CCharString, bool>::value_type(key, value));
                    if (parser.ReadAsSymbol() == ";")
                        CleanOutLine(start, parser.GetStringPos());
                    else
                        PersistError(parser, "Unable to find terminating semicolon.");
                } else
                    PersistError(parser, "Unable to find terminating bracket.");
            } else
                PersistError(parser, "Unable to find opening bracket.");
        }
        return;
    }
    }
}
