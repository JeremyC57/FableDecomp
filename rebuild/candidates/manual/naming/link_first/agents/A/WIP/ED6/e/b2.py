import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
ed(S,'006b9530',('template <class V> struct _Rb_tree_iterator {\n','template <class V> struct _Nonconst_traits {};\ntemplate <class V, class Traits = _Nonconst_traits<V> > struct _Rb_tree_iterator {\n'))
SET='''namespace std {
template <class T1, class T2> struct pair {        // STLport pair
    T1 first;
    T2 second;
    pair() { }
    FABLE_FORCEINLINE pair(const T1& a, const T2& b) : first(a), second(b) {}
};
template <class T> struct less { };
template <class T> struct _Identity { };
template <class T> class allocator { };
template <class V> struct _Nonconst_traits { };
template <class V, class Traits> struct _Rb_tree_iterator { void* _M_node; };
template <class K, class V, class KeyOfValue, class Compare, class Alloc> class _Rb_tree { public:   // the tree of std::set<CCharString> (12 bytes in retail)
    void*         _M_header;
    unsigned int  _M_node_count;
    unsigned long _M_key_compare;
    pair<_Rb_tree_iterator<V, _Nonconst_traits<V> >, bool> insert_unique(const V& value);        // 0x004AC380
};
'''
OLD='''struct SSetIterator { void* m_pNode; };
struct SSetInsertResult {                          // pair<iterator, bool>
    SSetIterator first;
    bool         second;
    SSetInsertResult() { }
};
struct CCharStringSet {                            // std::set<CCharString> (12 bytes in retail)
    unsigned char m_comp[4];
    void*         m_pHead;
    unsigned long m_size;
    SSetInsertResult insert(const CCharString& value);        // 0x004AC380
};
'''
INFO='''struct CSymbolInfo {                               // CSymbolMap::CSymbolInfo (12 bytes)
    CCharString GroupName;                         // +0x00
    CCharString EntryName;                         // +0x04
    long        Val;                               // +0x08
    FABLE_FORCEINLINE CSymbolInfo(const CCharString& group, const CCharString& entry, long val) : GroupName(group), EntryName(entry), Val(val) {}
    FABLE_FORCEINLINE CSymbolInfo(const CSymbolInfo& other) : GroupName(other.GroupName), EntryName(other.EntryName), Val(other.Val) {}
};
'''
PAIR='''template <class T1, class T2> struct pair {        // STLport pair
    T1 first;
    T2 second;
    FABLE_FORCEINLINE pair(const T1& a, const T2& b) : first(a), second(b) {}
};
'''
VEC=('template <class T> struct vector {                 // retail STLport vector: 12 bytes\n','template <class T, class A = allocator<T> > class vector { public:                 // retail STLport vector: 12 bytes\n')
ind=lambda t:''.join('    '+l+'\n' for l in t.splitlines())
for a in ('009e54e0','009e5420'):
    ed(S,a,(OLD,SET),(INFO,''),(PAIR,''),VEC,('    void push_back(const T& value);                // 0x009E7AB0 for pair<CCharString,CSymbolInfo>\n};\n','    void push_back(const T& value);                // 0x009E7AB0 for pair<CCharString,CSymbolInfo>\n};\n}\n'),
    ('    vector< pair<K, V> > Data; ','    std::vector< std::pair<K, V> > Data; '),('Data.push_back(pair<K, V>(key, value));','Data.push_back(std::pair<K, V>(key, value));'),
    ('class CSymbolMap { public:\n','class CSymbolMap { public:\n'+ind(INFO.replace('struct CSymbolInfo {                               // CSymbolMap::CSymbolInfo (12 bytes)','class CSymbolInfo { public:                        // 12 bytes'))),
    ('    CCharStringSet                                          NamesUsed; ','    std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCharString>, std::allocator<CCharString> > NamesUsed; '),('NamesUsed.insert(name)','NamesUsed.insert_unique(name)'))
