// public: struct std::pair<unsigned __int64, class CCountedPointer<class CActiveEntityScriptBase>> * __thiscall CVectorMap<unsigned __int64, class CCountedPointer<class CActiveEntityScriptBase>, class C
// Leaf: ?UpperBound@?$CVectorMap@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@V?$CKeyPairCompareLess@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@@@@QAEPAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@AB_K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB98A0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00CB8170 (CScriptBase::RunEntityThreads) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?UpperBound@?$CVectorMap@_KPAVCANavQuadTreeNode@@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@@QAEPAU?$pa....
// Model: the caller 0x00CB8170's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
void __cdecl operator delete(void* block);
extern "C" void __cdecl free(void* block);
extern "C" void* __cdecl malloc(unsigned int size);
class CCharString {
public:
    void* m_pStringData;
};
#include "engine/CCountedPointer.h"
class CASuspendableProcess {
public:
    virtual ~CASuspendableProcess();
    bool  Running;                                          
    bool  StopRunning;                                      
    bool  TerminateUsingExceptions;                         
    float TimeProcessSliceStarted;                          
    float TimesliceLength;                                  
    unsigned long _pad10;                                   
};
class CSpawnedFuncBase : public CASuspendableProcess {
public:
    unsigned long ID;                                       
    long          LastScriptFrame;                          
    long          CurrentScriptFrame;                       
    CCharString   Name;                                     
    CCharString   AssociatedRegionName;                     
    bool          FuncPaused;                               
    bool          Interrupted;                              
    void SetFuncAsInterrupted(bool interrupted) { Interrupted = interrupted; }
};
class CActiveEntityScriptBase : public CSpawnedFuncBase {
};
namespace std {
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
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
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
#pragma auto_inline(off)
template <class _InputIter, class _OutputIter, class _Distance>
__declspec(noinline) _OutputIter __fastcall __copy(_InputIter __first, _InputIter __last, _OutputIter __result, const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
#pragma auto_inline(on)
template <class _Tp>
inline _Tp* __copy_ptrs(const _Tp* __first, const _Tp* __last, _Tp* __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&);
template <class _ForwardIterator, class _Tp>
inline void __destroy(_ForwardIterator __first, _ForwardIterator __last, _Tp*)
{
    __destroy_aux(__first, __last, __false_type());
}
template <class _ForwardIterator>
inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    __destroy(__first, __last, __first);
}
template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&);
template <class _Tp, class _Alloc = allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
public:
    typedef _Tp* iterator;
    typedef _Tp* pointer;
    typedef __false_type _TrivialAss;
    vector(const vector<_Tp, _Alloc>& __x);                                  
    ~vector()
    {
        _Destroy(this->_M_start, this->_M_finish);
        if (this->_M_start)
            free(this->_M_start);
    }
    iterator begin() { return this->_M_start; }
    iterator end() { return this->_M_finish; }
    iterator erase(iterator __first, iterator __last)
    {
        pointer __i = __copy_ptrs(__last, this->_M_finish, __first, _TrivialAss());
        _Destroy(__i, this->_M_finish);
        this->_M_finish = __i;
        return __first;
    }
};
template <class _Tp> struct _List_node_base { _List_node_base* _M_next; _List_node_base* _M_prev; };
template <class _Tp, class _Alloc = allocator<_Tp> >
class list {                                                
public:
    _List_node_base<_Tp>* _M_node;
};
}
template <class K, class V> class CKeyPairCompareLess {     
public:
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};
template <class V> class CCompareString {                   
};
template <class K, class V, class C> class CVectorMap {
public:
    typedef std::pair<K, V> value_type;
    typedef value_type* iterator;
    std::vector<value_type> Vector;                        
    C    Compare;                                           
    bool Dirty;                                             
    iterator LowerBound(const K& key);                      
    iterator UpperBound(const K& key);                      
    iterator begin() { return Vector.begin(); }
    iterator end() { return Vector.end(); }
    iterator Find(const K& key)
    {
        iterator it = LowerBound(key);
        if (it == end() || key < it->first)
            return end();
        return it;
    }
    void Erase(const K& key)
    {
        iterator lower = LowerBound(key);
        if (lower != end())
            Vector.erase(lower, UpperBound(key));
    }
};
#pragma auto_inline(off)
namespace std {
template <class _Tp, class _Alloc>
__declspec(noinline) vector<_Tp, _Alloc>::vector(const vector<_Tp, _Alloc>& __x)
{
    unsigned int __n = __x._M_finish - __x._M_start;
    this->_M_start = __n ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0;
    this->_M_finish = __uninitialized_copy((const _Tp*)__x._M_start, (const _Tp*)__x._M_finish, this->_M_start, __false_type());
    this->_M_end_of_storage._M_data = this->_M_start + __n;
}
}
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
template <class K, class V, class C>
__declspec(noinline) typename CVectorMap<K, V, C>::iterator CVectorMap<K, V, C>::UpperBound(const K& key)
{
    iterator first = Vector.begin();
    int count = Vector.end() - Vector.begin();
    while (count > 0) {
        int half = count / 2;
        iterator middle = first + half;
        if (!(key < middle->first)) {
            first = middle + 1;
            count -= half + 1;
        }
        else
            count = half;
    }
    return first;
}
#pragma auto_inline(on)
class CEntityScriptBindingBase;
typedef CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase>, CKeyPairCompareLess<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > > CEntityScriptMap;
class CScriptBase {
public:
    virtual ~CScriptBase();
    std::list<CCountedPointer<CSpawnedFuncBase> > Threads;                                   
    CEntityScriptMap EntityScripts;                                                           
    CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<CCountedPointer<CEntityScriptBindingBase> > > EntityScriptBindings;    
    unsigned long     LastWorldUpdateFrame;                                                   
    CSpawnedFuncBase* PActiveThread;                                                          
    protected:
    bool UpdateSpawnedFunction(CSpawnedFuncBase* func);
    public:
                                       
    protected:
    void RunEntityThreads();
    public:
};
template std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > * CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase>, CKeyPairCompareLess<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > >::UpperBound(unsigned __int64 const &);
