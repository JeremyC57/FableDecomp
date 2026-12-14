// Retail CStringParser is0x28, proven by landed00404720: Comments one pointer+14, ErrorCallback+18, CursorPos[3]+1c.
// Generated parser header is0x30 because donor Comments occupies12 bytes; its explicit vptr also cannot supply virtual cleanup.
// CAnimComponentCombatMisc::Initialise(CPersistContext&, const CCharString&) -- parse both combat miscellany flags separated by marker
// Retail: Fable.exe @ 0x005DC7B0, 256 bytes. Reset is slot 8; string/parser/list/base
// cleanup callees are 0x0099EBF0, 0x00404720, 0x0099EAE0, 0x004046B0, 0x0099A2E0.
// Header is data-only (size 0x0a), confirming MeleeFlourish +8 and MeleeKnockdown +9;
// the polymorphic local model supplies Initialise at slot 3 and Reset at slot 8.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF245 (2026-11-22, the 0x004046B0 family; nf243 ruling 2 (a)): the row-local std::allocator / std::list stand-ins replaced by the
//   shared STLport list (declaration-only _List_base ctor / dtor): the comment list's destructor call
//   binds ??1?$_List_base@VCStringParserCommentBoundaries@@..@std@@QAE@XZ (0x004046B0; list's own ~list is the 5-byte jmp 0x00404710).
//   bool TransferIn: 00403FF0 (thiscall).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005dc7b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
