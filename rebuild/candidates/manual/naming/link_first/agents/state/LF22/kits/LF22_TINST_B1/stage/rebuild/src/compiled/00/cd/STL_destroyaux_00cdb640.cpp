// void __fastcall std::__destroy_aux<struct NScript::CQ_BountyHuntScript::TeleportData *>(struct NScript::CQ_BountyHuntScript::TeleportData *, struct NScript::CQ_BountyHuntScript::TeleportData *, struct
// Leaf: ??$__destroy_aux@PAUTeleportData@CQ_BountyHuntScript@NScript@@@std@@YIXPAUTeleportData@CQ_BountyHuntScript@NScript@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDB640; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00CDBC90 (NScript::CQ_BountyHuntScript::TeleportData>>) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__destroy_aux@PAVTeleportData@@@std@@YIXPAVTeleportData@@0ABU__false_type@0@@Z.
// Model: the caller 0x00CDBC90's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void __cdecl free(void* block);
namespace std {
struct __true_type { };
struct __false_type { };
template <class _Tp> struct __type_traits { typedef __false_type has_trivial_destructor; };
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
#pragma auto_inline(off)
template <class _ForwardIterator>
__declspec(noinline) void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&)
{
    for ( ; __first != __last; ++__first)
        _Destroy(&*__first);
}
#pragma auto_inline(on)
template <class _ForwardIterator>
inline void __destroy_aux(_ForwardIterator, _ForwardIterator, const __true_type&) { }
template <class _Tp> inline void _Destroy(_Tp* __first, _Tp* __last)
{
    typedef typename __type_traits<_Tp>::has_trivial_destructor _Trivial_destructor;
    __destroy_aux(__first, __last, _Trivial_destructor());
}
template <class _Tp> class allocator {
public:
    allocator() { }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Value, class _Tp, class _MaybeReboundAlloc> class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Vector_base() : _M_start(0), _M_finish(0) { _M_end_of_storage._M_data = 0; }
    ~_Vector_base()
    {
        if (_M_start != 0)
            _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
    }
    _Tp* _M_start;                                               
    _Tp* _M_finish;                                              
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;      
};
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    ~vector() { _Destroy(this->_M_start, this->_M_finish); }
protected:
    void _M_clear()
    {
        _Destroy(this->_M_start, this->_M_finish);
        this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    }
};
}
class CCharString {                                   
public:
    void* PStringData;
    ~CCharString();                                    
};
namespace NScript {
class CQ_BountyHuntScript {
public:
    struct TeleportData {                              
        CCharString   defName;                         
        unsigned long appearanceSeed;                  
        float         health;                          
        CCharString   scriptName;                      
        CCharString   teleportTo;                      
        CCharString   teleportMkr;                     
    };
};
}
template void __fastcall std::__destroy_aux<NScript::CQ_BountyHuntScript::TeleportData *>(NScript::CQ_BountyHuntScript::TeleportData *, NScript::CQ_BountyHuntScript::TeleportData *, std::__false_type const &);
