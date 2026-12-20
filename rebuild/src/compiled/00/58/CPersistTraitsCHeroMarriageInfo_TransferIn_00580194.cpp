// CPersistTraits<CHeroMarriageInfo>::TransferIn(CPersistContext& context, CStringParser& parser, CHeroMarriageInfo& value) -- text load of the hero's marriage record "(wifeUID,homeUID,state,gay)" into a defaulted record
// Name (kit LF10_PERSISTVEC_3, link-first): self respelt to ?TransferIn@?$CPersistTraits@VCHeroMarriageInfo@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCHeroMarriageInfo@@@Z (Ego_r.pdb + FableWin.pdb; was pointer parameters). Reference parameters: the same ABI and bytes.
// Leaf: ?TransferIn@?$CPersistTraits@VCHeroMarriageInfo@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCHeroMarriageInfo@@@Z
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
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#include "fable_compiler.h"
#include "fable_string.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#include <string.h>
#pragma intrinsic(strcmp)
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690
extern "C" int __cdecl _stricmp(const char* a, const char* b);                 // 0x00BFEBA8
FABLE_FORCEINLINE bool EqualsNoCase(const CCharString& a, const CCharString& b) { return _stricmp(a.GetAsCharArray(), b.GetAsCharArray()) == 0; }
class CStringParser {
public:
    unsigned __int64 ReadAsUHUGE();   // 0x009BA5B0 (Ego_r.pdb ?ReadAsUHUGE@CStringParser@@QAE_KXZ)
private: public:
    CCharString ReadAsString();                        // 0x009BA6F0
    CCharString ReadAsSymbol();                        // 0x009BA790
};
class CPersistContext { public:
    void PersistError(const CStringParser& parser, const CCharString& message) const; // 0x009BAA90
};
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#include "engine/CPersistTraits.h"

enum EMarriageState { MARRIAGE_STATE_NONE = 0 };
class CHeroMarriageInfo {                              // 0x18 bytes
public:
    unsigned __int64 WifeUID;                          // +0x00
    unsigned __int64 MaritalHomeUID;                   // +0x08
    EMarriageState   State;                            // +0x10
    bool             GayMarriage;                      // +0x14
    CHeroMarriageInfo() : WifeUID(0), MaritalHomeUID(0), State(MARRIAGE_STATE_NONE), GayMarriage(false) {}
};

template <class T> struct CPersistTraits;
template <> struct CPersistTraits<bool> {
    void TransferIn(CPersistContext* context, CStringParser* parser, bool* value);   // 0x00403FF0
};
// CPersistTraits<bool>::TransferIn 0x00403FF0 with its real body in the TU (GOTCHAS 24l recipe: auto_inline(off) +
// noinline): with the body visible VC7.1 homes the empty traits `this` on the dead-for-writes parser slot as retail does
// (an extern declaration puts it on the value slot). Graded on its own as 0x00403FF0; not landed from here.
#pragma auto_inline(off)
__declspec(noinline) void CPersistTraits<bool>::TransferIn(CPersistContext* context, CStringParser* parser, bool* value)
{
    CCharString token = parser->ReadAsString();
    if (EqualsNoCase(token, "TRUE") || EqualsNoCase(token, "BTRUE"))
        *value = true;
    else if (EqualsNoCase(token, "FALSE") || EqualsNoCase(token, "BFALSE"))
        *value = false;
    else
        context->PersistError(*parser, "Unknown boolean value entry " + token);
}
#pragma auto_inline(on)
template <> struct CPersistTraits<CHeroMarriageInfo> {
    void TransferIn(CPersistContext& context, CStringParser& parser, CHeroMarriageInfo& value);
};

void CPersistTraits<CHeroMarriageInfo>::TransferIn(CPersistContext& context, CStringParser& parser, CHeroMarriageInfo& value)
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
                        boolTraits.TransferIn(&context, &parser, &value.GayMarriage);
                    }
                    parser.ReadAsSymbol();
                }
            }
        }
    }
}