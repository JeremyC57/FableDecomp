// CPersistTraits<CHeroMarriageInfo>::TransferIn(CPersistContext& context, CStringParser& parser, CHeroMarriageInfo& value) -- text load of the hero's marriage record "(wifeUID,homeUID,state,gay)" into a defaulted record
// Leaf: ?TransferIn@?$CPersistTraits@VCHeroMarriageInfo@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCHeroMarriageInfo@@@Z
// Name (kit LF10_PERSISTVEC_3, link-first): self respelt to ?TransferIn@?$CPersistTraits@VCHeroMarriageInfo@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCHeroMarriageInfo@@@Z (Ego_r.pdb + FableWin.pdb; was pointer parameters). Reference parameters: the same ABI and bytes.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00580194, 440 bytes, `ret 0Ch` (traits `this` unused).
// Ego_r.pdb: CHeroMarriageInfo (0x18) = { unsigned __int64 WifeUID +0, unsigned __int64 MaritalHomeUID +8, EMarriageState
//   State +0x10, bool GayMarriage +0x14 }; the binary twin is 0x0057F9E9.
// Callees: CStringParser::ReadAsSymbol @ 0x009BA790 (hidden CCharString result), CStringParser::ReadAsUHUGE @ 0x009BA5B0
//   (edx:eax), CBasicString<char>::Compare @ 0x00411570 (`__fastcall` (a, b), long), ~CCharString @ 0x0099EAE0,
//   TransferIn(CPersistContext*, CStringParser*, long*) @ 0x009E2590 (`__fastcall`), CPersistTraits<bool>::TransferIn
//   @ 0x00403FF0 (real body in the TU as a noinline stand-in). Strings: "(" 0x0122E028, "," 0x0122E024, "" 0x0122D70E.
// Shape: the record is defaulted through a zeroed temporary copied with `rep movsd`; each symbol test is CCharString's
//   inline operator== (a null data pointer compares the literal with "" through the strcmp intrinsic, otherwise the
//   inline CBasicString<char>::operator== calls Compare) and the symbol temporary dies before its test; the state comes
//   through the inline by-value TransferInLong() helper of the landed 0x00755F40; the empty bool traits lives in its own
//   block (dead before the closing read, so it shares the parser slot with the closing symbol temporary as `this`; a
//   `CPersistTraits<bool>()` temporary would zero its byte); the closing ")" is read and discarded. EBP frame + size TU (`#pragma optimize("y", off)` +
//   `("s", on)`).
// NF52 (round 7): CCharString is fable_string.h's (FABLE_RETAIL_CCHARSTRING): the symbol tests are its operator==(const char*) expanded
// in place (FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ) over CBasicString<char>::operator==(const char*) = Compare(PData, text) == 0
// (FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO), binding the protected static ?Compare@?$CBasicString@D@@KIJPBD0@Z (0x00411570).
// Were local CBasicStringChar / CCharString models (Compare as a public static of the stand-in). The local CStringParser /
// CPersistContext models are pre-existing.
// NF136 (2026-11-20, q5199 / q5220): the free stand-in declaration TransferIn(CPersistContext*, CStringParser*, long*) and the local
//   TransferInLong helper replaced by the shared engine/CPersistTraits.h CPersistTraitsSLONG (partial mode FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY):
//   its inline long-returning TransferIn(context, parser) over the static __fastcall Ego_r.pdb / FableWin.pdb
//   ?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z (0x009E2590, the landed self spelling).
// B_STRONG_21 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x00403FF0 is called under the home row's own name.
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
