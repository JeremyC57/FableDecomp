// Flags: 
// CPersistContext::TransferMultiMap<long, CCharString>(const char* name, multimap<CCharString, long>& map, const long& defaultValue) -- transfer a string-keyed long map in the context's mode: text load ("name[key] value;" entries parsed from a copy of the parser, inserted, the consumed text cleaned), text save (one "name[key] value;\r\n" line per entry), binary load/save through the stream helpers, or clear
// Leaf: ??$TransferMultiMap@JVCCharString@@@CPersistContext@@QAEXPBDAAV?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABJ@Z
// Name: Ego_r.pdb and FableWin.pdb; the only caller 0x0046329E passes CSoundThemeDef::AtmosGroupMap, a multimap<CCharString, long> (entries go in with insert_equal).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00463334, 838 bytes, `ret 0Ch` (/Os, ebp frame).
// Callees: CPersistContext::CheckCRC 0x00404500, CCharString() 0x0099E4B0 / (const char*, long) 0x0099EBF0 / copy 0x0099EC30 /
//   dtor 0x0099EAE0 / operator+=(const char*) 0x0099F100, CStringParser copy 0x0046381B / dtor 0x004047A0 / SkipPastWholeString
//   0x009B9C00 / ReadAsSymbol 0x009BA790, the CBasicString compare 0x00411570 (__fastcall), CPersistTraits<CCharString>
//   TransferIn 0x0040E510 / TransferOut 0x0040E630, the long transfer helpers 0x009E2590 / 0x009E2560 (__fastcall),
//   the tree of multimap<CCharString,long>: _M_find 0x0042B467 (multimap::find) / insert_equal 0x004636CF (multimap::insert) / clear 0x0043027A, the tree increment 0x004292C0,
//   GFSerialiseMultiMapBinaryIn 0x00463732 (mode 2, load stream) and GFSerialiseMultiMapBinaryOut 0x0046367A (mode 3, save stream) (__fastcall stream, map), CPersistContext::PersistError 0x009BAA90 and
//   the two context helpers SetAsFoundItem 0x009BAB40 (after an entry) / CleanOutLine 0x009BB0D0 (clean the consumed text, start..end).
// Names (2026-10-31, hand621 NAME_FIXES): PersistError / SetAsFoundItem / CleanOutLine / SkipPastWholeString and the
//   reference-parameter CPersistTraits<CCharString>::TransferIn/TransferOut are the Ego_r.pdb spellings; bytes unchanged.
// Layout: CPersistContext per Ego_r.pdb (landed 0x00757160 / 0x009BBA40 models); the shared CPersistContext.h does not declare TransferMultiMap, so the class stays
//   local; CStringParser is engine/CStringParser.h; STLport map node key +0x10, value +0x14, header pointer at the map's +0.
// Literals: "[" 0x01235434, "]" 0x01235430, ";" 0x0123542C, "] " 0x012353BC, ";\r\n" 0x012353B8, the three error messages
//   0x01235404 / 0x012353E0 / 0x012353C0.
// Shape (RST2 advisor): every switch case ends in `return` (not `break`), so the function-scope key traits' destructor is
//   referenced once per exit and its slot outranks the conditional-temp flag ([ebp-8], as retail); the binary cases are
//   mode 2 = the reader (PLoadStream) and mode 3 = the writer (PSaveStream) (the parked source had them swapped,
//   which the masked jump-target diff hid).
// Fixed (rename1, 2026-10-24): the tree insert 0x004636CF was declared as `insert` (find-or-insert); it is the landed
//   STLport _Rb_tree<..>::insert_equal(const value_type&) (walk to a leaf with no uniqueness test, then _M_insert), so the
//   declaration now says insert_equal. Bytes unchanged.
// NF136 (2026-11-20, q5199 / q5220): the free stand-in declaration TransferInLong_009e2590(CPersistContext*, CStringParser*, long*) (0x009E2590) replaced by the shared
//   engine/CPersistTraits.h CPersistTraitsSLONG (partial mode FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY): the static __fastcall Ego_r.pdb / FableWin.pdb
//   ?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z (the landed self spelling of 0x009E2590).
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h instead of the made-up ?_M_increment@@YAPAUSMapNode@@PAU1@@Z.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // std::_Rb_global<bool>::_M_increment with the size body of its home 0x004292C0
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#include <string.h>
#pragma intrinsic(strcmp)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#pragma optimize("", on)   // Compare 0x00411570 and operator== 0x004115A0 have speed bodies in Fable.exe
#include "fable_string.h"
template<> inline long FABLE_FASTCALL CBasicString<char>::Compare(const char* a, const char* b)
{
    while (*a || *b) {
        if (*a < *b) return -1;
        else if (*a > *b) return 1;
        ++a;
        ++b;
    }
    return 0;
}
// Inline-budget: __forceinline CBasicString<char>::operator==(const char*) and FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ -- the three token tests
// (0x00463334 "[", "]", ";") call Compare 0x00411570; with plain inline the size-built row calls operator== 0x004115A0 (814 bytes; without the switch 715, for 838).
template<> FABLE_FORCEINLINE bool CBasicString<char>::operator==(const char* text) const { return Compare(PData, text) == 0; }
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_DTOR_OUTOFLINE
#include "engine/CStringParser.h"
class CPersistContext;
template <class T> struct CPersistTraits {
    T DefaultVal;
    void TransferIn(CPersistContext& context, CStringParser& parser, T& value);   // 0x0040E510 for CCharString
    void TransferOut(CPersistContext& context, CCharString& out, const T& value); // 0x0040E630 for CCharString
};
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"
// Naming (DEF76): 0x009E2560 ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (Ego_r.pdb + FableWin.pdb; static __fastcall: context ecx, out edx,
//   the value pushed by reference). Was the free stand-in `TransferOutLong_009e2560`; bytes unchanged.

#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_MULTIMAP_BEGIN_END
#define FABLE_RETAIL_STLP_MULTIMAP_CONSTFIND
#pragma optimize("", on)   // the iterator members (0x0041C830, 0x0050DEA0) have speed bodies in Fable.exe
#include "stlport/fable_map.h"
// Fidelity: the text of the shared header, written out for this one type so that its copy is the speed code of its home 0x0050DEA0.
// Inline-budget: __forceinline operator++ -- the size-built row calls _M_increment 0x004292C0 itself; with plain inline it calls 0x0050DEA0.
namespace std {
template<> FABLE_FORCEINLINE _Rb_tree_iterator<pair<const CCharString, long>, _Nonconst_traits<pair<const CCharString, long> > >&
_Rb_tree_iterator<pair<const CCharString, long>, _Nonconst_traits<pair<const CCharString, long> > >::operator++()
{
    this->_M_node = _Rb_global_inst::_M_increment(this->_M_node);
    return *this;
}
}
#pragma optimize("y", off)
#pragma optimize("s", on)
typedef std::multimap<CCharString, long, std::less<CCharString>, std::allocator<std::pair<const CCharString, long> > > CStringLongMultiMap;
class CMemoryDataInputStream;
class CDataOutputStream;
template <class V, class K, class C>
void __fastcall GFSerialiseMultiMapBinaryIn(CMemoryDataInputStream& stream, std::multimap<K, V, C>& map);            // 0x00463732
template <class V, class K, class C>
void __fastcall GFSerialiseMultiMapBinaryOut(CDataOutputStream& stream, const std::multimap<K, V, C>& map);          // 0x0046367A

class CDefinitionManager;
class CSymbolMap;
class CPersistContext { public:
    CDefinitionManager*     PDefinitionManager;           // +0x00
    CSymbolMap*             PSymbolMap;                   // +0x04
    CStringParser*          PParser;                      // +0x08
    void (__cdecl*          ErrorCallback)(CCharString*); // +0x0c
    CCharString*            PStringToClean;               // +0x10
    bool                    UseDefaults;                  // +0x14
    bool                    UseCRCCheck;                  // +0x15
    bool                    SingleTransfer;               // +0x16
    bool                    Finished;                     // +0x17
    long                    Mode;                         // +0x18
    bool                    Binary;                       // +0x1c
    CCharString*            PStringToSaveTo;              // +0x20
    CMemoryDataInputStream* PLoadStream;                  // +0x24
    CDataOutputStream*      PSaveStream;                  // +0x28
    protected: void CheckCRC(const char* name); public:                      // 0x00404500
    void PersistError(const CStringParser& parser, const CCharString& message) const;   // 0x009BAA90
    void SetAsFoundItem();                                // 0x009BAB40
    protected: void CleanOutLine(long start, long end); public:   // 0x009BB0D0
    template <class V, class K> void TransferMultiMap(const char* name, std::multimap<K, V, std::less<K>, std::allocator<std::pair<const K, V> > >& map, const V& defaultValue);
};

template <> void CPersistContext::TransferMultiMap<long, CCharString>(const char* name, std::multimap<CCharString, long, std::less<CCharString>, std::allocator<std::pair<const CCharString, long> > >& map, const long& defaultValue)
{
    CheckCRC(name);
    CPersistTraits<CCharString> keyTraits;
    switch (Mode) {
    case 1:
        for (CStringLongMultiMap::iterator it = map.begin(); it != map.end(); ++it) {
            *PStringToSaveTo += name;
            *PStringToSaveTo += "[";
            keyTraits.TransferOut(*this, *PStringToSaveTo, it->first);
            *PStringToSaveTo += "] ";
            long value = it->second;
            CPersistTraitsSLONG::TransferOut(*this, *PStringToSaveTo, value);
            *PStringToSaveTo += ";\r\n";
        }
        return;
    case 2:
        GFSerialiseMultiMapBinaryIn<long, CCharString, std::less<CCharString> >(*PLoadStream, map);
        return;
    case 3:
        GFSerialiseMultiMapBinaryOut<long, CCharString, std::less<CCharString> >(*PSaveStream, map);
        return;
    case 4:
        map.clear();
        return;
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
                    map.find(key);
                    long value;
                    CPersistTraitsSLONG::TransferIn(*this, parser, value);
                    map.insert(CStringLongMultiMap::value_type(key, value));
                    SetAsFoundItem();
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