// Leaf: ?Initialise@CAnimComponentCombatMisc@@UAE_NAAVCPersistContext@@ABVCCharString@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY

#define FABLE_RETAIL_OPINION_FILTER_PASS27
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CPERSISTCONTEXT_PEEKPSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY
#include <string.h>
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"


#include "engine/CAnimComponentCombatMisc.h"

bool CAnimComponentCombatMisc::Initialise(CPersistContext& context, const CCharString& token)
{
    SetDefaultValue();
    CStringParser parser(token, 0, CCharString("", -1), 0);
    {
        CPersistTraits<bool> traits;
        traits.TransferIn(context, parser, MeleeFlourish);
    }
    bool missing;
    {
        CCharString separator(",", -1);
        missing = !parser.SkipPastNextItemIfIs(separator);
    }
    if (missing)
        return false;
    {
        CPersistTraits<bool> traits;
        traits.TransferIn(context, parser, MeleeKnockdown);
    }
    return true;
}
