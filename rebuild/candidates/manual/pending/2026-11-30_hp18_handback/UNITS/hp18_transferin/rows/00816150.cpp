// NHitLocations::CPhysicalPrimitiveCylinder::Init(CPersistContext& context, const CCharString& text) -- parse "BaseName,Radius,Height" from the def text; an empty text gives the null base name and -1 radius/height
// Retail: Fable.exe (TLC, VC7.1) @ 0x00816150, 406 bytes, ret 8.
// Callees: CBasicString<char>::operator==(const char*) 0x004115A0, CCharString(const char*, long) 0x0099EBF0, ~CCharString
//   0x0099EAE0, CStringParser ctor 0x00404720, CPersistTraits<CDefString>::TransferIn 0x007E3820, CPersistTraits<float>::TransferIn
//   0x0040F7E0, CStringParser::SkipPastNextItemIfIs 0x009B9E00, comment-list dtor 0x004046B0, CBaseClass::~CBaseClass 0x0099A2E0.
// Shape: CPersistTraits<T> is an EMPTY class (landed 0x005DCA60); its temporaries sit on the dead `text` argument slot together
//   with the parsed float. One function-scope `float value` declared after the first ',' test receives both floats, so the
//   second ',' marker cannot reuse its word and takes the dead `context` slot as retail. The float TransferIn instantiation is
//   given a same-TU noinline body (template instantiation compiled in retail's TU): with it VC7.1 knows &value does not
//   escape and lays the traits temporary and the value on the same word (two separate lea's, as retail).
// Leaf: ?Init@CPhysicalPrimitiveCylinder@NHitLocations@@UAE_NAAVCPersistContext@@ABVCCharString@@@Z
#include <string.h>
#pragma pack(push, 1)
template <class T> class CBasicString { public:
    char*         PData;
    unsigned long StringLength;
    unsigned long DataLength : 31;
    bool          UseFastExtend : 1;
    bool operator==(const char* text) const;    // 0x004115A0
};
class CCharStringData { public:
    CBasicString<char> Data;
    long             NoRefs;
};
#pragma pack(pop)
class CCharString {
public:
    CCharStringData* PStringData;
    CCharString(const char* text, long length); // 0x0099EBF0
    ~CCharString();                             // 0x0099EAE0
    bool operator==(const char* text) const
    {
        if (PStringData == 0) {
            if (strcmp(text, "") == 0)
                return true;
            return false;
        }
        return PStringData->Data == text;
    }
};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CStringParserCommentBoundaries;
// NF245 (2026-11-22, the 0x004046B0 family; nf243 ruling 2 (a)): the row-local std::allocator / std::list stand-ins replaced by the
//   shared STLport list (declaration-only _List_base ctor / dtor): the comment list's destructor call
//   binds ??1?$_List_base@VCStringParserCommentBoundaries@@..@std@@QAE@XZ (0x004046B0; list's own ~list is the 5-byte jmp 0x00404710).
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "stlport/fable_containers.h"
// HP18 (2026-11-29, RHP17-2): CPersistContext and CSymbolMap from their shared headers (declarations only; the row keeps its local
//   CCharString / CStringParser models, whose class names the headers forward-declare).
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_PEEKPSYMBOLMAP
#include "engine/CPersistContext.h"
#define FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS
#include "engine/CSymbolMap.h"
enum EParsedItemType { PARSED_ITEM_STRING = 2 };              // Ego_r / FableWin global enum (engine/CParsedItem.h names 2 PARSED_ITEM_STRING)
class CStringParser : public CBaseClass { public:
    char* String; unsigned long BaseLineOffset; CCharString Filename; CCharString TempCharString;
    std::list<CStringParserCommentBoundaries> Comments; void (*ErrorCallback)(CCharString*); long CursorPos[3];
    CStringParser(const CCharString&, void (__fastcall*)(const CCharString&), const CCharString&, long);   // 0x00404720
    bool SkipPastNextItemIfIs(const CCharString&);  // 0x009B9E00
    CCharString ReadAsString();                                // 0x009BA6F0
    EParsedItemType PeekNextItemType();                        // 0x009BA900
    float ReadAsFloat();                                       // 0x009BA650
};
class CDefString { public:
    long Index;
    CDefString() : Index(-1) {}
};
template<class T> struct CPersistTraits {
    CPersistTraits() {}
    void TransferIn(CPersistContext&, CStringParser&, T&);  // CDefString 0x007E3820, float 0x0040F7E0
};
// HP17 / HP18 (2026-11-29, R502-2 / RHP17-2): the same-TU instantiation carries the genuine body of Ego_r.pdb / FableWin.pdb
//   ?TransferIn@?$CPersistTraits@M@@QAEXAAVCPersistContext@@AAVCStringParser@@AAM@Z (retail 0x0040F7E0: a symbol item is looked up in
//   the context's symbol map, a miss reported through PersistError 0x009BAA90, anything else read as a float), the statements of
//   engine/CPersistTraits.h FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY over this row's local parser / string models. Pick-any
//   (inline, noinline) like every other copy of that name; the visible body tells VC7.1 that the value is only written through.
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690 (hidden result in ecx)
#pragma auto_inline(off)
template<> inline __declspec(noinline) void CPersistTraits<float>::TransferIn(CPersistContext& context, CStringParser& parser, float& value)
{
    CStringParser& p = parser;
    if (p.PeekNextItemType() == PARSED_ITEM_STRING) {
        CCharString name = p.ReadAsString();
        long symbolValue;
        if (!context.PeekPSymbolMap()->FindSymbol(name, symbolValue))
            context.PersistError(parser, "Unable to find symbol " + name);
        value = (float)symbolValue;
    }
    else
        value = p.ReadAsFloat();
}
#pragma auto_inline(on)

template<> struct CPersistTraits<CDefString> {   // DefaultVal not modelled: retail never initialises it here
    CPersistTraits() {}
    void TransferIn(CPersistContext&, CStringParser&, CDefString&);   // 0x007E3820
};
namespace NHitLocations {
struct CPhysicalPrimitiveCylinder {
    virtual ~CPhysicalPrimitiveCylinder();
    CDefString BaseName;                        // +0x04
    float      Radius;                          // +0x08
    float      Height;                          // +0x0c
    virtual bool Init(CPersistContext& context, const CCharString& text);
};

bool CPhysicalPrimitiveCylinder::Init(CPersistContext& context, const CCharString& text)
{
    if (text == "") {
        Height = Radius = -1.0f;
        BaseName = CDefString();
        return true;
    }
    CStringParser parser(text, 0, CCharString("", -1), 0);
    CPersistTraits<CDefString>().TransferIn(context, parser, BaseName);
    bool notFound;
    { CCharString marker(",", -1); notFound = !parser.SkipPastNextItemIfIs(marker); }
    if (notFound) return false;
    float value;
    CPersistTraits<float>().TransferIn(context, parser, value);
    Radius = value;
    { CCharString marker(",", -1); notFound = !parser.SkipPastNextItemIfIs(marker); }
    if (notFound) return false;
    CPersistTraits<float>().TransferIn(context, parser, value);
    Height = value;
    return true;
}
}