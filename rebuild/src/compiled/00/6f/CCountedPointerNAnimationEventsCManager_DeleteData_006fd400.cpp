// CCountedPointer<NAnimationEvents::CManager>::DeleteData(void* data) -- the counted pointer's per-type deleter: destroy the animation-event manager (extra-events map, symbol map) and free it
// Leaf: ?DeleteData@?$CCountedPointer@VCManager@NAnimationEvents@@@@SIXPAX@Z
// Naming (agentNFB12 2026-12-08, run nfb9b): ~CSymbolMap 0x006FD040 binds its self ??1CSymbolMap@@UAE@XZ (Ego_r.pdb + FableWin.pdb: virtual,
//   CSymbolMap : CBaseClassNonCopyable); was the stand-in ??1CSymbolMap@@QAE@XZ. Row-local like 0x006F9BE0: with engine/CSymbolMap.h
//   the TU's reach-only ??_GCManager copy differed from the owner 0x006FD330 (lander post pk, 67 v 65). The NEQ was older than
//   the respell (HEAD's copy had the same extra push ecx / pop ecx): the declared-only __destroy_aux made the __false_type
//   temporary need its own slot. Its STLport model now follows the owner row: __destroy_aux defined (noinline), the vector dtor
//   as one level, and pair / CSmallVector / CEvent complete, so ??_GCManager here is byte-equal to 0x006FD330.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x006FD400, 60 bytes, static __fastcall (data in ecx), `ret`.
// Identity (probable): the CCountedPointer<T>::DeleteData shape (landed CCountedPointer<CCardinalSpline>::DeleteData
//   0x0075F830: `delete (T*)data`); it is stored as the count block's deleter by the landed CCountedPointer Reset
//   0x006FD460 (`mov [eax+4], 6FD400h`). The object is Ego_r NAnimationEvents::CManager (0x4C; retail 0x40):
//   +4 MeshDataBank, CSymbolMap EventSymbolMap +8 (out-of-line ~CSymbolMap 0x006FD040, landed as
//   CStringKeyedTable_006fd040), then AnimToExtraEventsMap +0x2C = CVectorMap<unsigned long, CSmallVector<CEvent,32>>
//   whose element destructor runs through the out-of-line __destroy_aux 0x006FB8A0 (landed: pair<unsigned long,
//   CSmallVector<NAnimationEvents::CEvent,32> >) before the storage is freed. Members destroy in reverse order.
// Callees: __destroy_aux 0x006FB8A0, free 0x00BFEA14, ~CSymbolMap 0x006FD040, operator delete 0x00BFE9BC.
#include "fable_compiler.h"
extern "C" void __cdecl free(void*);                       // 0x00BFEA14
void __cdecl operator delete(void* p);                     // 0x00BFE9BC
void __cdecl operator delete[](void* p);                   // 0x00BFEB1C

namespace std {
struct __false_type { __false_type() {} };
template <class _Tp> class allocator {
public:
    allocator() { }
    void deallocate(_Tp* __p, unsigned int) { free(__p); }
};
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
#pragma auto_inline(off)
template <class _ForwardIterator>
__declspec(noinline) void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&)   // 0x006FB8A0
{
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
#pragma auto_inline(on)
template <class _Tp> inline void _Destroy(_Tp* __first, _Tp* __last) { __destroy_aux(__first, __last, __false_type()); }
template <class _Tp, class _Alloc = allocator<_Tp> >
class vector {
public:
    _Tp* _M_start;                                         // +0x00
    _Tp* _M_finish;                                        // +0x04
    _Tp* _M_end_of_storage;                                // +0x08
    ~vector()
    {
        _Destroy(this->_M_start, this->_M_finish);
        if (this->_M_start)
            free(this->_M_start);
    }
};
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
};
}

namespace NAnimationEvents {
class CEvent { public: long m_a, m_b; };
}
template <class T, int N> class CSmallVector { public:
    T* Start;                                              // +0x00
    int Size;                                              // +0x04
    void Clear()
    {
        delete[] Start;
        Start = 0;
        Size = 0;
    }
    ~CSmallVector() { Clear(); }
};
template <class K, class V> class CKeyPairCompareLess { };
template <class K, class V, class C> class CVectorMap { public:
    std::vector<std::pair<K, V> > Vector;                  // +0x00
    C    Compare;                                          // +0x0C
    bool Dirty;                                            // +0x0D
};
class CSymbolMap { public:                                 // retail 0x24 (Ego_r 0x2C); row-local, see Naming
    virtual ~CSymbolMap();                                 // 0x006FD040 (virtual: CSymbolMap : CBaseClassNonCopyable)
    unsigned char _body[0x20];                             // +0x04
};
class CMeshDataBank;

namespace NAnimationEvents {
typedef CSmallVector<CEvent, 32> TEvents;
class CManager { public:                                   // retail 0x40 (Ego_r.pdb 0x4C)
    unsigned long  _word00;                                // +0x00 (unnamed in Ego_r)
    CMeshDataBank* MeshDataBank;                           // +0x04
    CSymbolMap     EventSymbolMap;                         // +0x08
    CVectorMap<unsigned long, TEvents, CKeyPairCompareLess<unsigned long, TEvents> > AnimToExtraEventsMap;   // +0x2C
    bool           DifferentToSavedCopy;                   // +0x3C
    bool           UseEmbeddedEvents;                      // +0x3D
};
}

#include "engine/CCountedPointer.h"

template class CCountedPointer<NAnimationEvents::CManager>;