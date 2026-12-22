// Leaf: ?TransferIn@?$CPersistTraits@VCHeroMarriageInfo@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCHeroMarriageInfo@@@Z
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
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CSTRINGPARSER_READASUHUGE
#define FABLE_RETAIL_CHEROMARRIAGEINFO_CTOR
#include <string.h>
#include "fable_string.h"
#include "engine/EMarriageState.h"
#include "engine/CHeroMarriageInfo.h"
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

template<> void CPersistTraits<CHeroMarriageInfo>::TransferIn(CPersistContext& context, CStringParser& parser, CHeroMarriageInfo& value)
{
    value = CHeroMarriageInfo();
    if (parser.ReadAsSymbol() == "(") {
        value.WifeUID = parser.ReadAsUHUGE();
        if (parser.ReadAsSymbol() == ",") {
            value.MaritalHomeUID = parser.ReadAsUHUGE();
            if (parser.ReadAsSymbol() == ",") {
                value.State = (EMarriageState)CPersistTraitsSLONG::TransferIn(context, parser);
                if (parser.ReadAsSymbol() == ",") {
                    {
                        CPersistTraits<bool> boolTraits;
                        boolTraits.TransferIn(context, parser, value.GayMarriage);
                    }
                    parser.ReadAsSymbol();
                }
            }
        }
    }
}
