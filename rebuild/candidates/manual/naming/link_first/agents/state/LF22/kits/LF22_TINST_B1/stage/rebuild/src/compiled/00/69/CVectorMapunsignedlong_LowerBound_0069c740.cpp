// public: struct pair<unsigned long, class CDefString> const * __thiscall CVectorMap<unsigned long, class CDefString, class CKeyPairCompareLess<unsigned long, class CDefString>>::LowerBound(unsigned lon
// Leaf: ?LowerBound@?$CVectorMap@KVCDefString@@V?$CKeyPairCompareLess@KVCDefString@@@@@@QBEPBU?$pair@KVCDefString@@@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069C740; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x0069D090 (CSoundMap::GetPCriteriaString) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?LowerBound@?$CVectorMap@KVCDefString@@V?$CKeyPairCompareLess@KVCDefString@@@@@@QBEPAU?$pair@KVCDefString@@@@A....
// Model: the caller 0x0069D090's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "fable_compiler.h"
class CCRC {
public:
    static unsigned long __fastcall Calc(unsigned long seed, const void* data, unsigned long length);    
};
class CCharStringData { public:
    char*         PData;                                     
    unsigned long StringLength;                              
};
extern const char g_EmptyString[];
class CCharString {
public:
    CCharStringData* PStringData;
    const char* GetPString() const { return PStringData == 0 ? g_EmptyString : PStringData->PData; }
    unsigned long GetLength() const { return PStringData == 0 ? 0 : PStringData->StringLength; }
    unsigned long GetCRC() const { return CCRC::Calc(0, GetPString(), GetLength()); }
};
class CSoundPair {                                           
public:
    long FirstSound;                                         
    long LastSound;                                          
};
class CDefString { public: long Index; };
template <class A, class B> struct pair {
    A first;
    B second;
};
template <class K, class V> class CKeyPairCompareLess { public:
    bool operator()(const pair<K, V>& entry, const K& key) const { return entry.first < key; }
    bool operator()(const K& key, const pair<K, V>& entry) const { return key < entry.first; }
};
template <class K, class V, class C> class CVectorMap {
public:
    typedef pair<K, V> value_type;
    typedef const value_type* const_iterator;
    value_type* First;                                       
    value_type* Last;                                        
    value_type* EndOfStorage;                                
    C           Compare;                                     
    const_iterator end() const { return Last; }
    const_iterator LowerBound(const K& key) const;           
    FABLE_FORCEINLINE const_iterator Find(const K& key) const
    {
        const_iterator it = LowerBound(key);
        if (it == end() || Compare(key, *it))
            return end();
        return it;
    }
};
#pragma auto_inline(off)
template <class K, class V, class C>
typename CVectorMap<K, V, C>::const_iterator CVectorMap<K, V, C>::LowerBound(const K& key) const
{
    int count = Last - First;
    const value_type* first = First;
    C comp;
    while (count > 0) {
        int half = count / 2;
        const value_type* middle = first + half;
        if (comp(*middle, key)) {
            first = middle + 1;
            count -= half + 1;
        } else
            count = half;
    }
    return first;
}
#pragma auto_inline(on)
class CSoundMap {
public:
    CVectorMap<unsigned long, CSoundPair, CKeyPairCompareLess<unsigned long, CSoundPair> > SoundMap;       
    CVectorMap<unsigned long, CDefString, CKeyPairCompareLess<unsigned long, CDefString> > CriteriaMap;    
    const CDefString* GetPCriteriaString(const CCharString& name) const;
};
template pair<unsigned long, CDefString> const * CVectorMap<unsigned long, CDefString, CKeyPairCompareLess<unsigned long, CDefString> >::LowerBound(unsigned long const &) const;
