// CPersistContext::TransferMap<EGameAction, CCharString>(const char* name, map<CCharString, EGameAction>& map, const EGameAction& defaultValue) -- transfer a string-keyed long map in the context's mode: text load ("name[key] value;" entries parsed from a copy of the parser, inserted, the consumed text cleaned), text save (one "name[key] value;\r\n" line per entry), binary load/save through the stream helpers, or clear
// Leaf: ??$TransferMap@W4EGameAction@@VCCharString@@@CPersistContext@@QAEXPBDAAV?$map@VCCharString@@W4EGameAction@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@4@@std@@ABW4EGameAction@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047550F, 850 bytes, `ret 0Ch` (/Os, ebp frame).
// Callees: CPersistContext::CheckCRC 0x00404500, CCharString() 0x0099E4B0 / (const char*, long) 0x0099EBF0 / copy 0x0099EC30 /
//   dtor 0x0099EAE0 / operator+=(const char*) 0x0099F100, CStringParser copy 0x0046381B / dtor 0x004047A0 / SkipPastWholeString
//   0x009B9C00 / ReadAsSymbol 0x009BA790, the CBasicString compare 0x00411570 (__fastcall), CPersistTraits<CCharString>
//   TransferIn 0x0040E510 / TransferOut 0x0040E630, the long transfer helpers 0x009E2590 / 0x009E2560 (__fastcall),
//   the map's tree members _M_find 0x00475861 / erase(key) 0x00475BF6 / insert_unique 0x004758E3 / clear 0x00453630, the tree
//   increment 0x004292C0, the binary map writer 0x00475A51 (mode 2, save stream) and reader 0x00475AA6 (mode 3, load stream) (__fastcall stream, map), CPersistContext::PersistError 0x009BAA90 and
//   the two context helpers SetAsFoundItem 0x009BAB40 (after an entry) / CleanOutLine 0x009BB0D0 (clean the consumed text, start..end).
// Names (2026-10-31, hand621 NAME_FIXES): PersistError / SetAsFoundItem / CleanOutLine / SkipPastWholeString and the
//   reference-parameter CPersistTraits<CCharString>::TransferIn/TransferOut are the Ego_r.pdb spellings; bytes unchanged.
// Layout: CPersistContext per Ego_r.pdb (landed 0x00757160 / 0x009BBA40 models); CStringParser retail 0x28 bytes (landed
//   copy ctor 0x0046381B); STLport map node key +0x10, value +0x14, header pointer at the map's +0.
// Literals: "[" 0x01235434, "]" 0x01235430, ";" 0x0123542C, "] " 0x012353BC, ";\r\n" 0x012353B8, the three error messages
//   0x01235404 / 0x012353E0 / 0x012353C0.
// Shape (RST2 advisor): every switch case ends in `return` (not `break`), so the function-scope key traits' destructor is
//   referenced once per exit and its slot outranks the conditional-temp flag ([ebp-8], as retail); the binary cases are
//   mode 2 = TransferMapIn(PLoadStream) and mode 3 = TransferMapOut(PSaveStream) (the parked source had them swapped,
//   which the masked jump-target diff hid).
// NF136 (2026-11-20, q5199 / q5220): the free stand-in declaration TransferInLong_009e2590(CPersistContext*, CStringParser*, long*) (0x009E2590) replaced by the shared
//   engine/CPersistTraits.h CPersistTraitsSLONG (partial mode FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY): the static __fastcall Ego_r.pdb / FableWin.pdb
//   ?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z (the landed self spelling of 0x009E2590).
// Callee (DEF77, as DEF56 did in the sibling 0x00463334): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind
//   ?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z, witness 0x00595222); called through stlport/fable_map.h
//   (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up, untabled ?_M_increment@@YAPAUSMapNode@@PAU1@@Z. Bytes unchanged.
// Names (NE3, 2026-12-22): Ego_r.pdb / FableWin.pdb hold TransferMap<EGameAction, CCharString>(name, map, const EGameAction&), the landed self of the writer
//   0x00475A51 carries the same map; the local map struct and its made-up members are replaced by std::map<CCharString, EGameAction> of
//   stlport/fable_map.h, the two binary helpers by GFSerialiseMapBinaryIn / Out. Bytes unchanged.
#define FABLE_RETAIL_CUTSCENE_SOUND_KEY_LOOKUP_PASS32   // _M_find(const K&) const declared only
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY      // erase(const K&) declared only
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE          // clear() declared only
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#include <string.h>
#pragma intrinsic(strcmp)
#pragma pack(push, 1)
struct CBasicStringChar {
    char*         PData;
    unsigned long StringLength;
    unsigned long DataLength : 31;
    bool          UseFastExtend : 1;
};
class CCharStringData { public:
    CBasicStringChar Data;
    long             NoRefs;
};
#pragma pack(pop)
template <class T> class CBasicString { public:                       // Ego_r.pdb: the string base of CCharString (data and inline comparisons)
    CCharStringData* PStringData;
protected:
    static long __fastcall Compare(const T* a, const T* b);   // 0x00411570 (Ego_r.pdb ?Compare@?$CBasicString@D@@KIJPBD0@Z, protected static)
public:
    FABLE_FORCEINLINE bool operator==(const char* text) const
    {
        if (PStringData == 0) {
            if (strcmp(text, "") == 0)
                return true;
            return false;
        }
        return Compare(PStringData->Data.PData, text) == 0;
    }
};
class CCharString : public CBasicString<char> {
public:
    CCharString();                                     // 0x0099E4B0
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    CCharString(const CCharString& other);             // 0x0099EC30
    ~CCharString();                                    // 0x0099EAE0
    const CCharString& operator+=(const char* text);         // 0x0099F100
};
struct CBase { virtual ~CBase(); };                    // 0x0099A2E0
struct CStringParserCommentList { void* head; };
struct CCursorPos {
    bool InQuotes;                                     // +0x00
    long StringPos;                                    // +0x04
    long Line;                                         // +0x08
};
class CStringParser : public CBase { public:                         // retail 0x28 bytes
    char*                    String;                   // +0x04
    unsigned long            BaseLineOffset;           // +0x08
    CCharString              Filename;                 // +0x0c
    CCharString              TempCharString;           // +0x10
    CStringParserCommentList Comments;                 // +0x14
    void (*ErrorCallback)(CCharString*);               // +0x18
    CCursorPos               CursorPos;                // +0x1c
    CStringParser(const CStringParser& other);         // 0x0046381B
    ~CStringParser();                                  // 0x004047A0
    bool SkipPastWholeString(const CCharString& name); // 0x009B9C00
    CCharString ReadAsSymbol();                        // 0x009BA790
};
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

#include "stlport/fable_map.h"
enum EGameAction { EGameAction_Force32 = 0x7fffffff };
typedef std::map<CCharString, EGameAction, std::less<CCharString>, std::allocator<std::pair<const CCharString, EGameAction> > > CGameActionMap;
class CMemoryDataInputStream;
class CDataOutputStream;
template <class V, class K, class C> void __fastcall GFSerialiseMapBinaryIn(CMemoryDataInputStream& is, std::map<K, V, C, std::allocator<std::pair<const K, V> > >& m);          // 0x00475AA6
template <class V, class K, class C> void __fastcall GFSerialiseMapBinaryOut(CDataOutputStream& os, const std::map<K, V, C, std::allocator<std::pair<const K, V> > >& m);      // 0x00475A51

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
    template <class V, class K> void TransferMap(const char* name, std::map<K, V, std::less<K>, std::allocator<std::pair<const K, V> > >& map, const V& defaultValue);
};

template <> void CPersistContext::TransferMap<EGameAction, CCharString>(const char* name, CGameActionMap& map, const EGameAction& defaultValue)
{
    CheckCRC(name);
    CPersistTraits<CCharString> keyTraits;
    switch (Mode) {
    case 1:
        for (CGameActionMap::iterator it = map.begin(); it._M_node != map.end()._M_node; ++it) {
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
        GFSerialiseMapBinaryIn(*PLoadStream, map);
        return;
    case 3:
        GFSerialiseMapBinaryOut(*PSaveStream, map);
        return;
    case 4:
        map.clear();
        return;
    default: {
        CStringParser parser(*PParser);
        long nameLength = strlen(name);
        while (!Finished && parser.SkipPastWholeString(name)) {
            long start = parser.CursorPos.StringPos - nameLength;
            if (parser.ReadAsSymbol() == "[") {
                CPersistTraits<CCharString> traits;
                CCharString key;
                traits.TransferIn(*this, parser, key);
                if (parser.ReadAsSymbol() == "]") {
                    map.find(key);
                    long value;
                    CPersistTraitsSLONG::TransferIn(*this, parser, value);
                    SetAsFoundItem();
                    map.erase(key);
                    map.insert(std::pair<const CCharString, EGameAction>(key, (EGameAction&)value));
                    if (parser.ReadAsSymbol() == ";")
                        CleanOutLine(start, parser.CursorPos.StringPos);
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