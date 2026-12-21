// public: struct std::pair<unsigned __int64, class NScript::CRuntimeScriptedEntityPersist::CPersistInfo> * __thiscall CVectorMap<unsigned __int64, class NScript::CRuntimeScriptedEntityPersist::CPersistI
// Leaf: ?LowerBound@?$CVectorMap@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@@QAEPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@AB_K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB9740; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00CB82F0 (NScript::CRuntimeScriptedEntityPersist::SetEntityPersistScript) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?LowerBound@?$CVectorMap@_KUCPersistInfo@@V?$CKeyPairCompareLess@_KUCPersistInfo@@@@@@QAEPAU?$pair@_KUCPersist....
// Model: the caller 0x00CB82F0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "fable_compiler.h"
class CCharString {
public:
    void* m_pStringData;
    CCharString(const CCharString& other);               
    ~CCharString();                                      
    const CCharString& operator=(const CCharString& other);    
};
namespace std {
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
    pair(const _T1& __a, const _T2& __b) : first(__a), second(__b) { }
};
template <class _Tp> class allocator {
public:
    allocator() { }
};
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;                                                     
    _Tp* _M_finish;                                                    
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;            
};
template <class _Tp, class _Alloc = allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
public:
    typedef _Tp* iterator;
    iterator begin() { return this->_M_start; }
    iterator end() { return this->_M_finish; }
    void push_back(const _Tp& __x);                                    
};
template <class _RandomAccessIter, class _Compare>
void __fastcall sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp);
}
template <class K, class V> class CKeyPairCompareLess {     
public:
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};
template <class K, class V, class C> class CVectorMap {
public:
    typedef std::pair<K, V> value_type;
    typedef value_type* iterator;
    std::vector<value_type> Vector;                        
    C    Compare;                                           
    bool Dirty;                                             
    iterator LowerBound(const K& key);                      
    iterator end() { return Vector.end(); }
    iterator Find(const K& key)
    {
        iterator it = LowerBound(key);
        if (it == end() || key < it->first)
            return end();
        return it;
    }
    FABLE_FORCEINLINE void Sort()
    {
        std::sort(Vector.begin(), Vector.end(), Compare);
        Dirty = false;
    }
    FABLE_FORCEINLINE void Add(const K& key, const V& value)
    {
        Vector.push_back(value_type(key, value));
        Dirty = true;
        Sort();
    }
};
#pragma auto_inline(off)
template <class K, class V, class C>
__declspec(noinline) typename CVectorMap<K, V, C>::iterator CVectorMap<K, V, C>::LowerBound(const K& key)
{
    iterator first = Vector.begin();
    int count = Vector.end() - Vector.begin();
    while (count > 0) {
        int half = count / 2;
        iterator middle = first + half;
        if (middle->first < key) {
            first = middle + 1;
            count -= half + 1;
        }
        else
            count = half;
    }
    return first;
}
#pragma auto_inline(on)
namespace NScript {
class CRuntimeScriptedEntityPersist {
public:
    class CPersistInfo {                                    
    public:
        unsigned __int64 UID;                               
        CCharString      PersistScript;                     
        CPersistInfo(unsigned __int64 uid, const CCharString& script) : UID(uid), PersistScript(script) { }
    };
    CVectorMap<unsigned __int64, CPersistInfo, CKeyPairCompareLess<unsigned __int64, CPersistInfo> > PersistScripts;    
    void SetEntityPersistScript(unsigned __int64 entityID, const CCharString& script);
};
}
template std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> * CVectorMap<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo, CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> >::LowerBound(unsigned __int64 const &);
