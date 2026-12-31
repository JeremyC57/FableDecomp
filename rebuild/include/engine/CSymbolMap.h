#ifndef FABLE_ENGINE_CSYMBOLMAP_H
#define FABLE_ENGINE_CSYMBOLMAP_H
// CSymbolMap (Ego_r TPI, RTTI base CBaseClassNonCopyable): SLONGMap +0x04 (CVectorMap<CCharString,CSymbolInfo,...>, 0x10),
// NamesUsed +0x14 (std::set<CCharString>, 0x0C), CheckForDuplicateSymbols +0x20; sizeof 0x24 (ctor 0x009E5200; the
// CParticleEmitterDatabase ctor 0x00AE8BF0 places UsingSymbolMap at +0x24). Containers opaque (no row reads them).
#include "engine/CBaseClassNonCopyable.h"
#ifdef FABLE_RETAIL_CSYMBOLMAP
#include "fable_string.h"
#endif
#if defined(FABLE_RETAIL_CSYMBOLMAP) && defined(FABLE_RETAIL_CSYMBOLMAP_SLONGMAP)
#ifndef FABLE_RETAIL_CARRAY_DEALLOCATEUNUSEDMEMORY
#define FABLE_RETAIL_CARRAY_DEALLOCATEUNUSEDMEMORY
#endif
#include "engine/CVectorMap.h"
#ifdef FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
// FableWin 030FC1D0 delegates the two-key comparison to CCharString::FastCompare.
template<class V> class CCompareString {
public:
    bool operator()(const CCharString& a,const CCharString& b) const { return a.FastCompare(b); }
#ifdef FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
    bool operator()(const std::pair<CCharString,V>& a, const std::pair<CCharString,V>& b) const {
        return a.first.FastCompare(b.first);
    }
#endif
};
#else
template<class V> class CCompareString { };
#endif
#endif
#if defined(FABLE_RETAIL_CSYMBOLMAP) && defined(FABLE_RETAIL_CSYMBOLMAP_NAMESUSED)
// NF82 opt-in (row 0x009E5360 CSymbolMap::RemoveSymbolsOfGroupType): NamesUsed typed as the Ego_r.pdb
// std::set<CCharString,std::less<CCharString>,std::allocator<CCharString> > (STLport 4.6 _set.h, 12 bytes in retail).
#include "stlport/fable_map.h"
#endif
#ifdef FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS
class CCharString;                                               // HP18 opt-in: FindSymbol's parameter type (declaration only)
#endif
// The 006FD040 and 00A2D710 destructor TUs omit their own vptr write before member teardown.
#if defined(FABLE_RETAIL_STLP_NAMES_DTOR) && defined(_MSC_VER)
class __declspec(novtable) CSymbolMap : public CBaseClassNonCopyable {
#else
class CSymbolMap : public CBaseClassNonCopyable {
#endif
public:
#ifdef FABLE_RETAIL_SYMBOLMAP_ENUM_PASS29
protected:
    // Ego_r 00B36F60 / FableWin 03094580; protected member at retail 009E55A0.
    bool ParseEnum(CStringParser& parser);
    // Ego_r 00B36950 / FableWin 03094E50; cdecl instance varargs, retail 009E4F80.
    void __cdecl Error(const CWideString&,long,const char*,...);
public:
#endif
#ifdef FABLE_RETAIL_SYMBOLMAP_READ_BUFFER
protected:
    bool ParseBuffer(const char* buffer);
public:
#endif
    CSymbolMap();
#ifdef FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
    bool LoadFromFile(const CWideString&);
#endif
#ifndef FABLE_RETAIL_CSYMBOLMAP_IMPLICIT_DTOR_ONE                     // row 0x009E7BD0: the destructor is the compiler's own, expanded in the deleting one
    virtual ~CSymbolMap();
#endif
#if defined(FABLE_RETAIL_CSYMBOLMAP) && defined(FABLE_RETAIL_CSYMBOLMAP_CURRENTFILENAME)
    // agentFAM09 opt-in (row 0x01224190, its dynamic initializer): Ego_r.pdb / FableWin.pdb `dynamic initializer for
    // 'CSymbolMap::CurrentFilename'' (default CWideString at 0x013CAA34, after the TU's GNullName); protected static per
    // Anniv360 Test PDB (third source) ?CurrentFilename@CSymbolMap@@1VCWideString@@A. Static member: no layout change.
protected:
    static CWideString CurrentFilename;                                  // 0x013CAA34
public:
#endif
#if defined(FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS) && !(defined(FABLE_RETAIL_CSYMBOLMAP) && defined(FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL))
    // HP18 opt-in (2026-11-29; rows 0x00816000 / 0x00816150 / 0x0040F7E0, CPersistTraits<float>::TransferIn): the FindSymbol
    // declaration of FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL (Ego_r.pdb / FableWin.pdb ?FindSymbol@CSymbolMap@@QBE_NABVCCharString@@AAJ@Z,
    // retail 0x009E5170, called out of line at 0x0040F810) without FABLE_RETAIL_CSYMBOLMAP, whose fable_string.h include clashes with
    // a row-local CCharString model. Declaration only: no layout change. Not combined with the FINDSYMBOL branch (that one wins).
    bool FindSymbol(const CCharString& name, long& value) const;
#endif
#ifdef FABLE_RETAIL_CSYMBOLMAP
    // Chunk 740 (row 0x00B027D0 CPSCRenderMesh::DatabaseSerialise): the nested symbol record (Ego_r TPI CSymbolMap::CSymbolInfo,
    // 12 bytes: GroupName +0, EntryName +4, Val +8; FableWin.pdb mangles it `VCSymbolInfo@1@`, nested and class-keyed) and the
    // three lookups retail calls out of line: FindFirstSymbolWithVal(group, value) 0x009E50C0
    // (?FindFirstSymbolWithVal@CSymbolMap@@QBEPBVCSymbolInfo@1@ABVCCharString@@J@Z), SymbolExists 0x009E51C0
    // (?SymbolExists@CSymbolMap@@QBE_NABVCCharString@@@Z), GetSymbolSLONG 0x009E5120 (?GetSymbolSLONG@CSymbolMap@@QBEJABVCCharString@@@Z).
    class CSymbolInfo {
    public:
#ifdef FABLE_RETAIL_CSYMBOLMAP_SYMBOLINFO_CTOR
        // Opt-in (rows 0x009E5420 / 0x009E54E0): FableWin.pdb ??0CSymbolInfo@CSymbolMap@@QAE@ABVCCharString@@0J@Z (0x03093640), expanded in both rows of Fable.exe.
        CSymbolInfo(const CCharString& group, const CCharString& entry, long value) : GroupName(group), EntryName(entry), Val(value) {}
#endif
        CCharString GroupName;       // +0x00
        CCharString EntryName;       // +0x04
        long        Val;             // +0x08
    };
    const CSymbolInfo* FindFirstSymbolWithVal(const CCharString& group, long value) const;
    bool SymbolExists(const CCharString& name) const;
    long GetSymbolSLONG(const CCharString& name) const;
#ifdef FABLE_RETAIL_CSYMBOLMAP_FINDFIRSTSYMBOLWITHVAL_VALUE
    // NF208 opt-in (2026-11-20, FP-VECTORINSERT, row 0x006FC8E0 std::for_each<const NAnimationEvents::CEvent*, CFillEventNames>):
    // the one-argument overload, Ego_r.pdb 0x00B36AA0 / FableWin.pdb 0x03094030 ?FindFirstSymbolWithVal@CSymbolMap@@QBEPBVCSymbolInfo@1@J@Z
    // (retail 0x009E5090, out of line; the two-argument overload above is 0x009E50C0). Declaration only.
    const CSymbolInfo* FindFirstSymbolWithVal(long value) const;
#endif
#ifdef FABLE_RETAIL_CSYMBOLMAP_ADDSYMBOLDIRTY
    // Nested opt-in (wf2, row 0x009ADC90 CDefinitionManager::InstantiateDef): Ego_r.pdb / FableWin.pdb
    // ?AddSymbolDirty@CSymbolMap@@QAEXABVCCharString@@J@Z 0x009E5420 and ?AddSymbolDirty@CSymbolMap@@QAEXABVCCharString@@0J@Z
    // 0x009E54E0 (group, entry, value), both out of line in retail (landed). Declarations only.
    void AddSymbolDirty(const CCharString& name, long value);                                   // 0x009E5420
    void AddSymbolDirty(const CCharString& group, const CCharString& name, long value);         // 0x009E54E0
#endif
#ifdef FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
    // Nested opt-in (chunk 1020, row 0x009E81E0 via CPersistTraits<float>::TransferIn 0x0040F7E0): Ego_r.pdb / FableWin.pdb
    // ?FindSymbol@CSymbolMap@@QBE_NABVCCharString@@AAJ@Z = 0x009E5170 (Ego_r donor order GetSymbolSLONG 0x00B36AD0, FindSymbol 0x00B36B20,
    // SymbolExists 0x00B36B80 = retail 0x009E5120, 0x009E5170, 0x009E51C0). Landed local models spell it `Lookup(name, long*)`.
    bool FindSymbol(const CCharString& name, long& value) const;
#endif
#endif
#if defined(FABLE_RETAIL_CSYMBOLMAP) && defined(FABLE_RETAIL_CSYMBOLMAP_SLONGMAP)
    // Chunk 767 (row 0x009E5350): Ego_r.pdb ?DeallocateUnusedMemory@CSymbolMap@@QAEXXZ (donor 0x00B376D0, after Clear 0x00B376B0) and the
    // typed SLONGMap (Ego_r CVectorMap<CCharString,CSymbolMap::CSymbolInfo,CCompareString<CSymbolMap::CSymbolInfo> >, the 11 PDB
    // manglings) whose CArray base DeallocateUnusedMemory retail calls (0x009E7C70). CCompareString is empty (an Ego_r functor).
    void DeallocateUnusedMemory();                               // 0x009E5350
protected:
    CVectorMap<CCharString,CSymbolInfo,CCompareString<CSymbolInfo> > SLONGMap;   // +0x04
#else
protected:
    unsigned char SLONGMap[16];      // CVectorMap<CCharString,CSymbolInfo,CCompareString<CSymbolInfo> >
#endif
#if defined(FABLE_RETAIL_CSYMBOLMAP) && defined(FABLE_RETAIL_CSYMBOLMAP_NAMESUSED)
public:
    // Ego_r.pdb / FableWin.pdb ?RemoveSymbolsOfGroupType@CSymbolMap@@QAEXABVCCharString@@@Z (0x009E5360, public).
    void RemoveSymbolsOfGroupType(const CCharString& group_name);
protected:
    std::set<CCharString> NamesUsed;                             // +0x14
#else
    unsigned char NamesUsed[12];     // std::set<CCharString,std::less<CCharString>,std::allocator<CCharString> >
#endif
    bool CheckForDuplicateSymbols;
};
FABLE_STATIC_ASSERT_AT(72, sizeof(CSymbolMap)==0x24);
#ifdef FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL_BODY
// Per-TU opt-in (rows 0x009E5170, its home, and 0x006FA4E0 NAnimationEvents::CManager::Load, which matches only when the compiler sees this
// body): FindSymbol as an inline member that stays out of line, so that every object emits the same pick-any copy. Needs
// FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL, _SLONGMAP and the comparator opt-ins of the row 0x009E6910 (LowerBound).
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline bool CSymbolMap::FindSymbol(const CCharString& name, long& value) const
{
    CVectorMap<CCharString, CSymbolInfo, CCompareString<CSymbolInfo> >::const_iterator it = SLONGMap.Find(name);
    if (it != SLONGMap.end()) {
        value = it->second.Val;
        return true;
    }
    return false;
}
#endif
#endif
