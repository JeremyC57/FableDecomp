// CStringKeyedRecordMap00cb72a0::Add(const CCharString& key, const SKeyedRecordValue& value) -- append a {key, value} pair to the unsorted pair vector and flag it for re-sorting
// Leaf: ?Add@CStringKeyedRecordMap00cb72a0@@QAEXABVCCharString@@ABUSKeyedRecordValue@@@Z
// Retail: Fable.exe 0x00CB72A0, 105 bytes (`ret 8`).
// Label correction: the catalog "CTCSkeletalMorph::AddSkeletalMorph" is propagated; the body is the add of a sorted
// pair-vector map (CKeyPairCompare family: pair vector at +0, needs-sort flag +0x0D, as the landed
// C3DAnimFile::AddKeyedChunk 0x00A737B0) whose element is the 24-byte {CCharString, long, long, CCharString, long, bool}
// record of the landed push_back 0x00CB7210. No direct callers or address references were found; the owner type is
// not identified, so it is named by address.
// Callees: CCharString copy ctor @ 0x0099EC30 (x2), the pair vector's push_back @ 0x00CB7210 (manifest
// "CParticleSkeletalMorphMap::EmplaceOrAppend" is synthetic), ~CCharString @ 0x0099EAE0 (x2).
// Shape: the 24-byte pair temporary is built by the pair ctor (key copy, then the value's memberwise copy with its
// string copy out of line), pushed by address and destroyed.
class CScriptInfo;
namespace std { template <class A, class B> struct pair; }
namespace std { template <class T> class allocator; }
namespace std { template <class T, class A = allocator<T> > class vector; }
class CCharString { public:
    void* m_pData;
    CCharString(const CCharString& other);          // 0x0099EC30
    ~CCharString();                                 // 0x0099EAE0
};
struct SKeyedRecordValue {                          // 20 bytes
    long        m_00;                               // +0x00
    long        m_04;                               // +0x04
    CCharString m_value;                            // +0x08
    long        m_0c;                               // +0x0c
    bool        m_10;                               // +0x10
};
namespace std {
// Scaffolding: explicit specialisation; the members are the ones of the shared container.
template <>
struct pair<CCharString, CScriptInfo> {                               // 24 bytes (the 0x00CB7210 element)
    CCharString       Key;                          // +0x00
    SKeyedRecordValue Value;                        // +0x04
    pair(const CCharString& key, const SKeyedRecordValue& value) : Key(key), Value(value) { }
};
}
namespace std {
// Scaffolding: explicit specialisation; the members are the ones of the shared container.
template <>
class vector<std::pair<CCharString, CScriptInfo> > {
public:
    std::pair<CCharString, CScriptInfo>* m_pFirst;                         // +0x00
    std::pair<CCharString, CScriptInfo>* m_pLast;                          // +0x04
    std::pair<CCharString, CScriptInfo>* m_pEnd;                           // +0x08
    void push_back(const std::pair<CCharString, CScriptInfo>& record);     // 0x00CB7210
};
}
struct CStringKeyedRecordMap00cb72a0 {
    std::vector<std::pair<CCharString, CScriptInfo> > m_Pairs;                     // +0x00
    unsigned char      m_flag0C;                    // +0x0c
    bool               m_NeedsSort;                 // +0x0d
    void Add(const CCharString& key, const SKeyedRecordValue& value);
};

void CStringKeyedRecordMap00cb72a0::Add(const CCharString& key, const SKeyedRecordValue& value)
{
    m_Pairs.push_back(std::pair<CCharString, CScriptInfo>(key, value));
    m_NeedsSort = true;
}
