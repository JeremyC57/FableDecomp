// CPersistTraits<CAppearanceModifierGraphics::CEntry>::TransferIn(CPersistContext* context, CStringParser* parser, CEntry* value) -- text load of one appearance-modifier graphics entry "(long,float,long,long,float,long)"; a missing separator stops the read
// Leaf: ?TransferIn@?$CPersistTraits@UCEntry@CAppearanceModifierGraphics@@@@QAEXPAVCPersistContext@@PAVCStringParser@@PAUCEntry@CAppearanceModifierGraphics@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00686240, 637 bytes (+ int3 padding), `ret 0Ch` (traits `this` unused), no frame.
// Label: the catalog's CPersistTraits<CAppearanceModifierGraphics> names the container; the body reads one CEntry (Ego_r.pdb
//   CAppearanceModifierGraphics = { CArray<CAppearanceModifierGraphics::CEntry> Graphics }; CEntry's members are not in the PDB
//   dump, so they are named by offset and by the reader used: long +0, float +4, long +8, long +0xC, float +0x10, long +0x14).
// Callees: CStringParser::ReadAsSymbol @ 0x009BA790 (hidden CCharString result), CBasicString<char>::operator==(const char*)
//   @ 0x004115A0, ~CCharString @ 0x0099EAE0, TransferIn(CPersistContext*, CStringParser*, long*) @ 0x009E2590 (`__fastcall`),
//   CPersistTraits<float>::TransferIn @ 0x0040F7E0 (its genuine body in the TU, pick-any; HP19). Strings: "(" 0x0122E028, "," 0x0122E024, "" 0x0122D70E.
// Shape: each symbol test is CCharString's inline operator== (a null data pointer compares the literal with "" through the
//   strcmp intrinsic, otherwise CBasicString<char>::operator==); the longs come through the inline by-value TransferInLong()
//   helper (its local in the parser slot); the float traits is a block-local object whose real TransferIn body is in the TU
//   (VC7.1 then homes its `this` on the value slot); the closing ")" is read and discarded. Speed-optimised (default) TU.
// NF136 (2026-11-20, q5199 / q5220): the free stand-in declaration TransferIn(CPersistContext*, CStringParser*, long*) and the local
//   TransferInLong helper replaced by the shared engine/CPersistTraits.h CPersistTraitsSLONG (partial mode FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY):
//   its inline long-returning TransferIn(context, parser) over the static __fastcall Ego_r.pdb / FableWin.pdb
//   ?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z (0x009E2590, the landed self spelling).
#include "fable_compiler.h"
#include <string.h>
#pragma intrinsic(strcmp)
template <class T> class CBasicString { public:
    char*         PData;
    unsigned long StringLength;
    bool operator==(const char* text) const;           // 0x004115A0
};
class CCharString { public:
    CBasicString<char>* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
    FABLE_FORCEINLINE bool operator==(const char* text) const
    {
        if (PStringData == 0)
            return strcmp(text, "") == 0;
        return *PStringData == text;
    }
};
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690
// Literal (NF420, 2026-11-25): made-up data symbol(s) replaced by retail's pooled literal (/GF-merged ??_C@) at each use site:
//   g_msgUnknownSymbol_0122dfe8 (table ?g_msgUnknownSymbol_0122dfe8@@3QBDB -> 0x0122DFE8) -> "Unable to find symbol "
enum EParsedItemType { PARSED_ITEM_STRING = 2 };              // Ego_r / FableWin global enum (engine/CParsedItem.h names 2 PARSED_ITEM_STRING)
class CStringParser { public:
    EParsedItemType PeekNextItemType();                // 0x009BA900
    CCharString ReadAsSymbol();                        // 0x009BA790
    CCharString ReadAsString();                        // 0x009BA6F0
    float ReadAsFloat();                               // 0x009BA650
};
// HP19 (2026-11-30, RHP18-1 / the hp18_transferin form): CPersistContext and CSymbolMap from their shared headers (declarations
//   only; the row keeps its local CCharString / CStringParser models, whose class names the headers forward-declare).
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_PEEKPSYMBOLMAP
#include "engine/CPersistContext.h"
#define FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS
#include "engine/CSymbolMap.h"
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#include "engine/CPersistTraits.h"

class CAppearanceModifierGraphics {
public:
    struct CEntry {                                    // 0x18 bytes
        long  Long00;                                  // +0x00
        float Float04;                                 // +0x04
        long  Long08;                                  // +0x08
        long  Long0C;                                  // +0x0C
        float Float10;                                 // +0x10
        long  Long14;                                  // +0x14
    };
};

template <class T> struct CPersistTraits;
template <> struct CPersistTraits<float> {
    float DefaultVal;
    void TransferIn(CPersistContext& context, CStringParser& parser, float& value);   // 0x0040F7E0
};
// HP19 (2026-11-30, RHP18-1): the same-TU instantiation carries the genuine body of Ego_r.pdb / FableWin.pdb
//   ?TransferIn@?$CPersistTraits@M@@QAEXAAVCPersistContext@@AAVCStringParser@@AAM@Z (retail 0x0040F7E0: a string item is looked up in
//   the context's symbol map through CSymbolMap::FindSymbol 0x009E5170, a miss reported through PersistError 0x009BAA90, anything
//   else read as a float), the statements of engine/CPersistTraits.h FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY over this
//   row's local parser / string models. Pick-any (inline, noinline) like every other copy of that name (was a strong same-TU
//   definition on the stand-ins PeekNextItemType returning long and Lookup(name, long*)); the visible body is what lets VC7.1 home
//   the never-initialised traits `this` on the value slot as retail does (GOTCHAS 24l recipe: auto_inline(off) + noinline).
#pragma auto_inline(off)
inline __declspec(noinline) void CPersistTraits<float>::TransferIn(CPersistContext& context, CStringParser& parser, float& value)
{
    if (parser.PeekNextItemType() == PARSED_ITEM_STRING) {
        CCharString name = parser.ReadAsString();
        long symbolValue;
        if (!context.PeekPSymbolMap()->FindSymbol(name, symbolValue))
            context.PersistError(parser, "Unable to find symbol " + name);
        value = (float)symbolValue;
    }
    else
        value = parser.ReadAsFloat();
}
#pragma auto_inline(on)
template <> struct CPersistTraits<CAppearanceModifierGraphics::CEntry> {
    void TransferIn(CPersistContext* context, CStringParser* parser, CAppearanceModifierGraphics::CEntry* value);
};

void CPersistTraits<CAppearanceModifierGraphics::CEntry>::TransferIn(CPersistContext* context, CStringParser* parser,
                                                                     CAppearanceModifierGraphics::CEntry* value)
{
    if (parser->ReadAsSymbol() == "(") {
        value->Long00 = CPersistTraitsSLONG::TransferIn(*context, *parser);
        if (parser->ReadAsSymbol() == ",") {
            {
                CPersistTraits<float> floatTraits;
                floatTraits.TransferIn(*context, *parser, value->Float04);
            }
            if (parser->ReadAsSymbol() == ",") {
                value->Long08 = CPersistTraitsSLONG::TransferIn(*context, *parser);
                if (parser->ReadAsSymbol() == ",") {
                    value->Long0C = CPersistTraitsSLONG::TransferIn(*context, *parser);
                    if (parser->ReadAsSymbol() == ",") {
                        {
                            CPersistTraits<float> floatTraits;
                            floatTraits.TransferIn(*context, *parser, value->Float10);
                        }
                        if (parser->ReadAsSymbol() == ",") {
                            value->Long14 = CPersistTraitsSLONG::TransferIn(*context, *parser);
                            parser->ReadAsSymbol();
                        }
                    }
                }
            }
        }
    }
}