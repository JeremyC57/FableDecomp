// CTCCreatureTintEffect::CTCCreatureTintEffect(CThing* parent) -- constructor: CTCBase, null def, zero timers and fade flag, an empty tint vector; load SPECIAL_ABILITIES_CREATURE_TINT_DEF, collect the things the parent carries into TintList, then Reset()
// Leaf: ??0CTCCreatureTintEffect@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCCreatureTintEffect@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CF110, 278 bytes. `ret 4`; vtable 0x0126F13C (manifest labels the row CTCBurntEffect: wrong, see Reset 0x007CEDE0).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800; CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0;
//   CGameDefinitionManager::Get 0x0044C6B0 (__fastcall, twice); CDefinitionManager::GetGlobalIndexFromClassIndex
//   0x009AD390; CDefinitionManager::GetDef<CSpecialAbilitiesCreatureTintDef> 0x007CF2E0;
//   CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (non-const); CTCCarrying member filling a
//   vector<CThing*> with the carried things 0x006A2220 (descriptive name; manifest label RemapGroups is propagated);
//   vector<CIntelligentPointer<CThing> >::reserve 0x0077E580; STLport `__copy` into a back_insert_iterator 0x007CE1F0
//   (/Gr __fastcall: hidden result in ecx, first in edx); free 0x00BFEA14; CTCCreatureTintEffect::Reset 0x007CEDE0 (landed).
// Layout (retail, as in the landed Reset 0x007CEDE0): CTCBase +0x00..+0x0b, PDef +0x0c, CurTime +0x10, FadeInTime +0x14,
//   StartFadeOut +0x18, FadeOutTimeStart +0x1c, FadeOutTime +0x20, TintList +0x24 (12-byte STLport vector of 8-byte
//   CIntelligentPointer<CThing>; Ego_r.pdb has a 16-byte vector), Color[4] +0x30. No engine header.
// Tried (beyond 4 grades, also on the 0x007CDFE0 twin): out-parameter GetInterface vs HasTC + ternary GetTC (fixed),
//   carrying local before the vector (fixed), __copy_aux/__false_type layer, iterator_category()/distance_type()
//   helpers, tag with/without user ctor or as a tag hierarchy, named tag local, named copy result, index block-scoped,
//   things at function scope, an inline AppendThings helper: the result temporary always takes the `index` slot.
// Shape: the landed CTCDrainLife constructor (0x007C30E0) pattern: init-list zeroes after the vtable store, the def name
//   a named CCharString in its own block (homed in the dead `parent` slot, like the interface key, the copy's tag and
//   its result). Interface 0x46 is CTCCarrying (bitset byte +0x28 bit 6). The local vector<CThing*> lives in the `if`
//   block: GetAllCarriedThings, reserve(size()), copy(begin, end, back_inserter(TintList)), then its null-tested free.
//   The copy loop __copy (0x007CE1F0, same TU, back_insert_iterator returned by hidden pointer in ecx) has a
//   same-TU stand-in body (AppendThing = push_back of the converted CIntelligentPointer): with only a declaration
//   VC7.1 homes the hidden result in the dead `index` slot instead of the dead `parent` slot.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
#include "fable_compiler.h"
class CCharString; enum ETCInterfaceType;
extern "C" void __cdecl free(void* block);           // 0x00BFEA14

class CThing;
class CBaseObject;
class CTCBase;

class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length);     // 0x0099EBF0
    ~CCharString();                                 // 0x0099EAE0
};

class CSpecialAbilitiesCreatureTintDef;

template<class T> class CDefPointer {
public:
    T* Object;
    CDefPointer() : Object(0) {}
};

class CDefinitionManager {
public:
    long GetGlobalIndexFromClassIndex(const CCharString& className, long classIndex) const;   // 0x009AD390
    template<class T> bool GetDef(long index, CDefPointer<const T>* out) const;            // 0x007CE100 for this def
};
class CGameDefinitionManager : public CDefinitionManager {
public:
    static CGameDefinitionManager& __fastcall Get();                                     // 0x0044C6B0
};

template <class T> struct SRetailAllocProxy {       // STLport _STLP_alloc_proxy
    T* _M_data;
    SRetailAllocProxy(T* data) : _M_data(data) {}
};
template <class T> struct CRetailVector {           // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    SRetailAllocProxy<T> _M_end_of_storage;
    CRetailVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    ~CRetailVector()
    {
        if (_M_start)
            free(_M_start);
    }
    T* begin() { return _M_start; }
    T* end() { return _M_finish; }
    unsigned long size() const { return _M_finish - _M_start; }
    void AppendThing(CThing* thing);                // stand-in for push_back(CIntelligentPointer<CThing>(thing))
    void reserve(unsigned long n);                  // 0x0077E580 for vector<CIntelligentPointer<CThing> >
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

struct input_iterator_tag {};
struct forward_iterator_tag : public input_iterator_tag {};
struct bidirectional_iterator_tag : public forward_iterator_tag {};
struct random_access_iterator_tag : public bidirectional_iterator_tag {};
template <class C> struct back_insert_iterator {
    C* container;
    explicit back_insert_iterator(C& x) : container(&x) {}
};
template <class C> inline back_insert_iterator<C> back_inserter(C& x) { return back_insert_iterator<C>(x); }

template <class I, class O, class D>
__declspec(noinline) O __fastcall __copy(I first, I last, O result, const random_access_iterator_tag&, D*)
{
    for (D n = last - first; n > 0; --n) {
        result.container->AppendThing(*first);
        ++first;
    }
    return result;
}
template <class T> inline random_access_iterator_tag iterator_category(const T*) { random_access_iterator_tag tag; return tag; }
template <class T> inline long* distance_type(const T*) { return (long*)0; }
struct __false_type {
    __false_type() {}
};
template <class I, class O>
inline O __copy_aux(I first, I last, O result, const __false_type&)
{
    return __copy(first, last, result, iterator_category(first), distance_type(first));
}
template <class I, class O>
inline O copy(I first, I last, O result)
{
    return __copy_aux(first, last, result, __false_type());
}

#include "stlport/fable_containers.h"                // std::vector<CThing*> (STLport 4.6, 12 bytes; NF125 q5137)
class CTCCarrying {
public:
    void GetAllCarriedThings(std::vector<CThing*>& things) const;   // 0x006A2220 (Ego_r.pdb; NF125 q5137)
};

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                 // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                     // +0x44
    FABLE_FORCEINLINE bool HasTC(long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)))
            return true;
        return false;
    }
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
};

class CTCCreatureTintEffect : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCCreatureTintEffect();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
             // vtable 0x0126EFBC
public:
    CDefPointer<const CSpecialAbilitiesCreatureTintDef> PDef;  // +0x0c
    long CurTime;                                   // +0x10
    long FadeInTime;                                // +0x14
    bool StartFadeOut;                              // +0x18
    long FadeOutTimeStart;                          // +0x1c
    long FadeOutTime;                               // +0x20
    CRetailVector< CIntelligentPointer<CThing> > TintList;   // +0x24
    long Color[4];                                  // +0x30
    CTCCreatureTintEffect(CThing& parent);
    void Reset();                                   // 0x007CDD10
};

CTCCreatureTintEffect::CTCCreatureTintEffect(CThing& parent)
    : CTCBase(parent), CurTime(0), FadeInTime(0), StartFadeOut(false), FadeOutTimeStart(0), FadeOutTime(0)
{
    long index;
    {
        CCharString name("SPECIAL_ABILITIES_CREATURE_TINT_DEF", -1);
        index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(name, 1);
    }
    CGameDefinitionManager::Get().GetDef(index, &PDef);
    if (ParentThing->HasTC(0x46)) {
        CTCCarrying* carrying = ParentThing->GetTC<CTCCarrying>(0x46);
        std::vector<CThing*> things;
        carrying->GetAllCarriedThings(things);
        TintList.reserve(things.size());
        copy(things.begin(), things.end(), back_inserter(TintList));
    }
    Reset();
}