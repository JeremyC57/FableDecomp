// CPersistTraits<bool>::TransferIn(CPersistContext* context, CStringParser* parser, bool* value) -- text persist read of a bool: the next string token matched case-insensitively against TRUE/BTRUE and FALSE/BFALSE, otherwise an "Unknown boolean value entry" error
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00403FF0, 521 bytes, `ret 0Ch` (traits `this` unused).
// Identity: called as CPersistTraits<bool>::TransferIn by the landed CPersistContext::TransferMap<CCharString,bool>
//   0x007AE3D0 (which carries a YES/NO stand-in of this body) and by the bool component reader 0x00403FC0.
// Callees: CStringParser::ReadAsString @ 0x009BA6F0 (by-value CCharString through a hidden pointer), CCharString(const char*,
//   long) @ 0x0099EBF0 ("TRUE" 0x0122D6D4, "BTRUE" 0x0122D704, "FALSE" 0x0122D6CC, "BFALSE" 0x0122D6FC), ~CCharString
//   @ 0x0099EAE0, _stricmp @ 0x00BFEBA8, operator+(const char*, const CCharString&) @ 0x0099F690 (`__fastcall`, hidden
//   result in ecx; "Unknown boolean value entry " 0x0122D6DC), CPersistContext::PersistError(const CStringParser&, const
//   CCharString&) @ 0x009BAA90. the conversion's empty string is the CCharString header's "" @ 0x0129AAF4.
// Shape: the spellings are compared as `token == "TRUE"` -- the implicit converting-ctor temporary bound to the
//   case-insensitive operator== reference, which VC7.1 re-reads from its frame slot (an explicit CCharString("TRUE")
//   functional cast instead dereferences the ctor's returned eax and keeps the flags only in ebx: 498v521). Each `||` builds its CCharString literal temporaries conditionally, so VC7.1 tracks them in a flags word (bits
//   1/2 for TRUE/BTRUE, 4/8 for FALSE/BFALSE, spilled to the frame) and destroys them after the test; the condition bool
//   of the first test is parked in the dead `parser` slot (parser lives in esi); each accepted branch stores the value,
//   destroys the token and returns on its own tail. No EH frame (the TU has no /EHsc). Speed-optimised (default) TU.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CCharString equality is case-insensitive (same inline as the landed CGenericVarRef::ReadFromParserAsBool 0x00A63DB0).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00677970/respell/00403ff0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?TransferIn@?$CPersistTraits@_N@@QAEXAAVCPersistContext@@AAVCStringParser@@AA_N@Z
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_EMPTY_DTOR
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

template<> inline void CPersistTraits<bool>::TransferIn(CPersistContext& context, CStringParser& parser, bool& value)
{
    CCharString token = parser.ReadAsString();
    if (token.EqualsCaseInsensitive("TRUE") || token.EqualsCaseInsensitive("BTRUE"))
        value = true;
    else if (token.EqualsCaseInsensitive("FALSE") || token.EqualsCaseInsensitive("BFALSE"))
        value = false;
    else
        context.PersistError(parser, "Unknown boolean value entry " + token);
}


template void CPersistTraits<bool>::TransferIn(CPersistContext&,CStringParser&,bool&);
