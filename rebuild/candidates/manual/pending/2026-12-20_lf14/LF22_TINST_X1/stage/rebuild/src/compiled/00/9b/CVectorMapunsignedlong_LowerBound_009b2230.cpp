// public: struct std::pair<unsigned long, class CDefinitionManager::CDefClassInfo> * __thiscall CVectorMap<unsigned long, class CDefinitionManager::CDefClassInfo, class CKeyPairCompareLess<unsigned long
// Leaf: ?LowerBound@?$CVectorMap@KVCDefClassInfo@CDefinitionManager@@V?$CKeyPairCompareLess@KVCDefClassInfo@CDefinitionManager@@@@@@QAEPAU?$pair@KVCDefClassInfo@CDefinitionManager@@@std@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B2230; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_X1; best evidence, one source): the retail caller 0x009AD350 (CDefinitionManager::GetPDefClassInfo) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?LowerBound@?$CVectorMap@KUSValue20@@V?$CKeyPairCompareLess@KUSValue20@@@@@@QAEPAU?$pair@KUSValue20@@@@ABK@Z.
// Model: the caller 0x009AD350's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at bcbf7b4e7f).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
class CCharStringData { public:
    char*         PData;                         
    unsigned long StringLength;                  
};
class CCharString {
public:
    CCharStringData* PStringData;                
    unsigned long GetLength() const { return PStringData == 0 ? 0 : PStringData->StringLength; }
    const char* GetPString() const { return PStringData == 0 ? "" : PStringData->PData; }
    unsigned long GetCRC() const;
};
struct CCRC {
    static unsigned long __fastcall Calc(unsigned long seed, const void* data, unsigned long byteCount);    
};
inline unsigned long CCharString::GetCRC() const
{
    return CCRC::Calc(0, GetPString(), GetLength());
}
namespace std {
template <class A, class B> struct pair {
    A first;                                     
    B second;                                    
};
}
template <class K, class V> class CKeyPairCompareLess { public:
};
template <class K, class V, class C> class CVectorMap {
public:
    typedef std::pair<K, V> value_type;
    value_type* First;                           
    value_type* Last;                            
    value_type* EndOfStorage;                    
    C           Compare;                         
    value_type* LowerBound(const K& key);        
    value_type* end() { return Last; }
    value_type* Find(const K& key)
    {
        value_type* it = LowerBound(key);
        if (it == end() || key < it->first)
            it = end();
        return it;
    }
};
#pragma auto_inline(off)
template <class K, class V, class C>
__declspec(noinline) typename CVectorMap<K, V, C>::value_type* CVectorMap<K, V, C>::LowerBound(const K& key)
{
    value_type* first = First;
    int count = Last - First;
    while (count > 0) {
        int half = count / 2;
        value_type* middle = first + half;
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
class CDefinitionManager {
public:
    class CDefClassInfo {                        
    public:
        long Data[5];
    };
    unsigned char _pad_0x00[0x78];
    CVectorMap<unsigned long, CDefClassInfo, CKeyPairCompareLess<unsigned long, CDefClassInfo> > DefClassInfo;    
protected:
    CDefClassInfo* GetPDefClassInfo(unsigned long key)    
    {
        std::pair<unsigned long, CDefClassInfo>* it = DefClassInfo.Find(key);
        if (it == DefClassInfo.end())
            return 0;
        return &it->second;
    }
    CDefClassInfo* GetPDefClassInfo(const CCharString& name);
};

template std::pair<unsigned long, CDefinitionManager::CDefClassInfo> * CVectorMap<unsigned long, CDefinitionManager::CDefClassInfo, CKeyPairCompareLess<unsigned long, CDefinitionManager::CDefClassInfo> >::LowerBound(unsigned long const &);
