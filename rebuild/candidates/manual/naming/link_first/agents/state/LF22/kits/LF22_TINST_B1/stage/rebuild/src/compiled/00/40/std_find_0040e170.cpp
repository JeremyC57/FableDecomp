// enum ETutorialCategory const * __fastcall std::__find<enum ETutorialCategory const *, enum ETutorialCategory>(enum ETutorialCategory const *, enum ETutorialCategory const *, enum ETutorialCategory con
// Leaf: ??$__find@PBW4ETutorialCategory@@W41@@std@@YIPBW4ETutorialCategory@@PBW41@0ABW41@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0040E170; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00407330 (CUserProfileManager::IsTutorialCategoryGiven) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__find@PAJJ@std@@YIPAJPAJ0ABJABUrandom_access_iterator_tag@0@@Z.
// Model: the caller 0x00407330's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
enum ETutorialCategory { TUTORIAL_CATEGORY_NONE = 0 };
namespace std {
struct input_iterator_tag {};
struct forward_iterator_tag : public input_iterator_tag {};
struct bidirectional_iterator_tag : public forward_iterator_tag {};
struct random_access_iterator_tag : public bidirectional_iterator_tag {};
template <class _Tp> class allocator { public: };
#pragma auto_inline(off)
template <class RandomAccessIter, class T>
__declspec(noinline) RandomAccessIter __fastcall __find(RandomAccessIter first, RandomAccessIter last, const T& val, const random_access_iterator_tag&)    
{
    int trip_count = (last - first) >> 2;
    for ( ; trip_count > 0 ; --trip_count) {
        if (*first == val) return first;
        ++first;
        if (*first == val) return first;
        ++first;
        if (*first == val) return first;
        ++first;
        if (*first == val) return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        if (*first == val) return first;
        ++first;
    case 2:
        if (*first == val) return first;
        ++first;
    case 1:
        if (*first == val) return first;
    case 0:
    default:
        return last;
    }
}
#pragma auto_inline(on)
template <class _InputIter, class _Tp>
inline _InputIter find(_InputIter __first, _InputIter __last, const _Tp& __val)
{
    return __find(__first, __last, __val, random_access_iterator_tag());
}
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc { public: _Value _M_data; };
template <class _Tp, class _Alloc>
class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;
};
template <class _Tp, class _Alloc = allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
public:
    typedef const _Tp* const_iterator;
    const_iterator begin() const { return this->_M_start; }
    const_iterator end() const { return this->_M_finish; }
};
}
class CUserProfileManager {
public:
    virtual ~CUserProfileManager();
    unsigned char _pad04[0x88];
    std::vector<ETutorialCategory> GivenTutorialCategories;       
    bool IsTutorialCategoryGiven(ETutorialCategory category) const;
};
template ETutorialCategory const * __fastcall std::__find<ETutorialCategory const *, ETutorialCategory>(ETutorialCategory const *, ETutorialCategory const *, ETutorialCategory const &, std::random_access_iterator_tag const &);
