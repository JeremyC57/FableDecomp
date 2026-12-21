// struct std::pair<unsigned __int64, class CCountedPointer<class CActiveEntityScriptBase>> * __fastcall std::__copy<struct std::pair<unsigned __int64, class CCountedPointer<class CActiveEntityScriptBase
// Leaf: ??$__copy@PBU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@PAU12@H@std@@YIPAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@0@PBU10@0PAU10@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBB120; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00CB7F60 (CScriptBase::KillAllThreads) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Copy_PairUInt64CountedPointer_00cbb120@@YIPAUPairUInt64CountedPointer@@PAU1@00USRandomAccessIteratorTag@@PAJ@....
// Model: the caller 0x00CB7F60's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include <stddef.h>
void __cdecl operator delete(void* block);
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CScriptBase.h"
#include "fable_string.h"                                
#include "engine/CActiveEntityScriptBase.h"
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() { }
inline CScriptThing CActiveEntityScriptBase::GetEntity() const { return Entity; }
namespace std {
template <class T> class allocator {
public:
    allocator() { }
};
template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
};
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
#pragma auto_inline(off)
template <class InputIter, class OutputIter, class Distance>
__declspec(noinline) OutputIter __fastcall __copy(InputIter first, InputIter last, OutputIter result, const random_access_iterator_tag&, Distance*)
{
    for (Distance n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}
#pragma auto_inline(on)
template <class T>
inline T* __copy_ptrs(const T* first, const T* last, T* result, const __false_type&)
{
    return __copy(first, last, result, random_access_iterator_tag(), (int*)0);
}
template <class ForwardIterator>
void __fastcall __destroy_aux(ForwardIterator first, ForwardIterator last, const __false_type&);
template <class ForwardIterator>
inline void _Destroy(ForwardIterator first, ForwardIterator last)
{
    __destroy_aux(first, last, __false_type());
}
template <class T, class Alloc = allocator<T> >
class vector {                                              
public:
    typedef T* iterator;
    T* _M_start;                                            
    T* _M_finish;                                           
    T* _M_end_of_storage;                                   
    iterator begin() { return _M_start; }
    iterator end() { return _M_finish; }
    iterator erase(iterator first, iterator last)
    {
        T* i = __copy_ptrs(last, _M_finish, first, __false_type());
        _Destroy(i, _M_finish);
        _M_finish = i;
        return first;
    }
    void clear() { erase(begin(), end()); }
};
template <class T> struct _List_node {
    _List_node* _M_next;                                    
    _List_node* _M_prev;                                    
    T           _M_data;                                    
};
template <class T, class Alloc> class _List_base {         
public:
    _List_node<T>* _M_node;
    void clear();                                           
};
template <class T, class Alloc = allocator<T> >
class list : public _List_base<T, Alloc> {
public:
    typedef _List_node<T>* iterator;
    iterator begin() { return this->_M_node->_M_next; }
    iterator end() { return this->_M_node; }
};
}
template <class K, class V> class CKeyPairCompareLess { };
template <class K, class V, class C> class CVectorMap {    
public:
    std::vector<std::pair<K, V> > Vector;                   
    C    Compare;                                           
    bool Dirty;                                             
};
typedef std::list<CCountedPointer<CSpawnedFuncBase> > CThreadList;
typedef CVectorMap<FableNScriptUInt64, CCountedPointer<CActiveEntityScriptBase>,
                   CKeyPairCompareLess<FableNScriptUInt64, CCountedPointer<CActiveEntityScriptBase> > > CEntityScriptMap;
template std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > * __fastcall std::__copy<std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > const *, std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > *, int>(std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > const *, std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > const *, std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > *, std::random_access_iterator_tag const &, int *);
