// Leaf: ?Init@CPhysicalPrimitiveSphere@NHitLocations@@UAE_NAAVCPersistContext@@ABVCCharString@@@Z
// PDB-recovered CPhysicalPrimitiveSphere::Init. It reads a base-name and a
// radius from the persisted text; an empty string resets both fields.
#include <string.h>
#define CStringParser CStringParserPdb
#include "engine/CStringParser.h"
#undef CStringParser
#pragma pack(push, 1)
template <class T> class CBasicString { public:
    char* PData;
    unsigned long StringLength;
    unsigned long DataLength : 31;
    bool UseFastExtend : 1;
    bool operator==(const char*) const;
};
class CCharStringData { public: CBasicString<char> Data; long NoRefs; };
#pragma pack(pop)
class CCharString {
public:
    CCharStringData* PStringData;
    CCharString(const char*, long);
    ~CCharString();
    bool operator==(const char* text) const {
        if (PStringData == 0) {
            if (strcmp(text, "") == 0) return true;
            return false;
        }
        return PStringData->Data == text;
    }
};
class CPersistContext;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CStringParserCommentBoundaries;
// NF245 (2026-11-22, the 0x004046B0 family; nf243 ruling 2 (a)): the row-local std::allocator / std::list stand-ins replaced by the
//   shared STLport list (declaration-only _List_base ctor / dtor): the comment list's destructor call
//   binds ??1?$_List_base@VCStringParserCommentBoundaries@@..@std@@QAE@XZ (0x004046B0; list's own ~list is the 5-byte jmp 0x00404710).
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "stlport/fable_containers.h"
// Layout: donor CStringParser is0x30 with12B Comments; retail list is4B.
// Retail parser is0x28: Comments14,ErrorCallback18,CursorPos1c.
enum EParsedItemType { PARSED_ITEM_SYMBOL = 2 };              // Ego_r / FableWin global enum (enumerator name descriptive; as 0x0040F7E0)
class CStringParser : public CBaseClass { public:
    char* String; unsigned long BaseLineOffset; CCharString Filename;
    CCharString TempCharString; std::list<CStringParserCommentBoundaries> Comments;
    void (*ErrorCallback)(CCharString*); long CursorPos[3];
    CStringParser(const CCharString&, void (__fastcall*)(const CCharString&), const CCharString&, long);
    bool SkipPastNextItemIfIs(const CCharString&);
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
    void TransferIn(CPersistContext&, CStringParser&, T*);
};
// HP17 (2026-11-29, R502-2): the same-TU instantiation now has the genuine body of CPersistTraits<float>::TransferIn (the landed owner
//   0x0040F7E0's statements: a symbol item is looked up in the context's symbol map, a miss reported through PersistError, anything
//   else read as a float), so the copy this TU emits is the retail function (pk EQ at 0x0040F7E0) where the 27-byte stand-in that
//   called ParseFloatItem_X was not. Its spelling and storage are HEAD's. The visible body still tells VC7.1 that `out` is only
//   written through (the frame word the traits temporary shares with the value; a declaration-only member grows the frame by 4).
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690 (hidden result in ecx)
class CSymbolMap { public:
    bool FindSymbol(const CCharString& name, long& value) const;   // 0x009E5170
};
class CPersistContext { public:                                       // Ego_r.pdb, 0x2C bytes (the members 0x0040F7E0 reads)
    void* PDefinitionManager;                                  // +0x00
    const CSymbolMap* PSymbolMap;                              // +0x04
    void PersistError(const CStringParser& parser, const CCharString& message) const; // 0x009BAA90
    const CSymbolMap* PeekPSymbolMap() const { return PSymbolMap; }   // FableWin.pdb ?PeekPSymbolMap@CPersistContext@@QBEPBVCSymbolMap@@XZ (inline; engine/CPersistContext.h)
};
#pragma auto_inline(off)
template<> __declspec(noinline) void CPersistTraits<float>::TransferIn(CPersistContext& context, CStringParser& parser, float* out)
{
    CStringParser& p = parser;
    if (p.PeekNextItemType() == PARSED_ITEM_SYMBOL) {
        CCharString name = p.ReadAsString();
        long value;
        if (!context.PeekPSymbolMap()->FindSymbol(name, value))
            context.PersistError(parser, "Unable to find symbol " + name);
        *out = (float)value;
    }
    else
        *out = p.ReadAsFloat();
}
#pragma auto_inline(on)
template<> struct CPersistTraits<CDefString> {
    CPersistTraits() {}
    void TransferIn(CPersistContext&, CStringParser&, CDefString&);
};

namespace NHitLocations {
struct CPhysicalPrimitiveSphere {
    virtual ~CPhysicalPrimitiveSphere();
    CDefString BaseName; // +0x04
    float Radius;        // +0x08
    virtual bool Init(CPersistContext&, const CCharString&);
};
bool CPhysicalPrimitiveSphere::Init(CPersistContext& context,
                                    const CCharString& text)
{
    if (text == "") {
        Radius = -1.0f;
        BaseName = CDefString();
        return true;
    }
    CStringParser parser(text, 0, CCharString("", -1), 0);
    CPersistTraits<CDefString>().TransferIn(context, parser, BaseName);
    bool notFound;
    { CCharString marker(",", -1); notFound = !parser.SkipPastNextItemIfIs(marker); }
    if (notFound) return false;
    float value;
    CPersistTraits<float>().TransferIn(context, parser, &value);
    Radius = value;
    return true;
}
}