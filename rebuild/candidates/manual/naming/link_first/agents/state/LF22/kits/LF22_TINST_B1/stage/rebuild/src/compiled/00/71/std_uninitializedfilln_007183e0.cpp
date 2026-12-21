// class CSubtitledMessage::CCameraTag * __fastcall std::__uninitialized_fill_n<class CSubtitledMessage::CCameraTag *, unsigned int, class CSubtitledMessage::CCameraTag>(class CSubtitledMessage::CCameraT
// Leaf: ??$__uninitialized_fill_n@PAVCCameraTag@CSubtitledMessage@@IV12@@std@@YIPAVCCameraTag@CSubtitledMessage@@PAV12@IABV12@ABU__false_type@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007183E0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x007196D0 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__uninitialized_fill_n@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@IU12@@std@@YIPAU?$pair@W4EHer....
// Model: the caller 0x007196D0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
inline void* operator new(unsigned int, void* where) { return where; }
struct __false_type { __false_type() {} };
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* block);
enum EConversationProtagonist { CONVERSATION_PROTAGONIST_DUMMY };
enum EConversationCameraPosition { CONVERSATION_CAMERA_POSITION_DUMMY };
enum EConversationCameraFocus { CONVERSATION_CAMERA_FOCUS_DUMMY };
enum EConversationCameraZoomType { CONVERSATION_CAMERA_ZOOM_TYPE_DUMMY };
enum EConversationCameraView { CONVERSATION_CAMERA_VIEW_DUMMY };
class CSubtitledMessage {
public:
    class CCameraTag {                                   
    public:
        EConversationProtagonist CameraPositionPerson;   
        EConversationCameraPosition CameraPosition;      
        EConversationProtagonist CameraFocusPerson;      
        EConversationCameraFocus CameraFocusPosition;    
        EConversationCameraZoomType CameraZoomType;      
        EConversationCameraView CameraView;              
    };
};
namespace std {
template <class _Tp>
inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }
template <class _T1, class _T2>
inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _Tp>
inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator>
inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    for ( ; __first != __last; ++__first)
        _Destroy(&*__first);
}
#pragma auto_inline(off)
template <class _InputIter, class _ForwardIter>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&)    
{
    _ForwardIter __cur = __result;
    for ( ; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template <class _ForwardIter, class _Size, class _Tp>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&)    
{
    _ForwardIter __cur = __first;
    for ( ; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
#pragma auto_inline(on)
template <class _Tp> class allocator {                   
public:
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Value, class _Alloc> class _STLP_alloc_proxy : public _Alloc {    
public:
    _Value _M_data;
};
template <class _Tp> class vector {                      
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, allocator<_Tp> > _M_end_of_storage;
    unsigned int size() const { return (unsigned int)(_M_finish - _M_start); }
    void _M_clear()
    {
        _Destroy(_M_start, _M_finish);
        _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
    }
    void _M_set(_Tp* __s, _Tp* __f, _Tp* __e)
    {
        _M_start = __s;
        _M_finish = __f;
        _M_end_of_storage._M_data = __e;
    }
    void _M_insert_overflow(_Tp* __position, const _Tp& __x, const __false_type&, unsigned int __fill_len, bool __atend);
};
template <class _Tp>
void vector<_Tp>::_M_insert_overflow(_Tp* __position, const _Tp& __x, const __false_type&, unsigned int __fill_len, bool __atend)
{
    const unsigned int __old_size = size();
    const unsigned int __len = __old_size + (max)(__old_size, __fill_len);

    _Tp* __new_start = _M_end_of_storage.allocate(__len);
    _Tp* __new_finish = __new_start;
    __new_finish = __uninitialized_copy(_M_start, __position, __new_start, __false_type());
    if (__fill_len == 1) {
        _Construct(__new_finish, __x);
        ++__new_finish;
    } else
        __new_finish = __uninitialized_fill_n(__new_finish, __fill_len, __x, __false_type());
    if (!__atend)
        __new_finish = __uninitialized_copy(__position, _M_finish, __new_finish, __false_type());
    _M_clear();
    _M_set(__new_start, __new_finish, __new_start + __len);
}
}
template CSubtitledMessage::CCameraTag * __fastcall std::__uninitialized_fill_n<CSubtitledMessage::CCameraTag *, unsigned int, CSubtitledMessage::CCameraTag>(CSubtitledMessage::CCameraTag *, unsigned int, CSubtitledMessage::CCameraTag const &, __false_type const &);
