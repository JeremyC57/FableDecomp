// std::copy_if(list<CIntelligentPointer<CThingMarker> >::const_iterator first, list<CIntelligentPointer<CThingMarker> >::const_iterator last, back_insert_iterator<vector<CIntelligentPointer<CThingMarker> > > dest, IsCrateStackOfType pred) -- append to a vector every marker of a list whose crate-stack def has the wanted stack type
// Leaf: ??$copy_if@U?$_List_iterator@V?$CIntelligentPointer@VCThingMarker@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@V?$back_insert_iterator@V?$vector@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@@2@VIsCrateStackOfType@@@std@@YI?AV?$back_insert_iterator@V?$vector@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@@0@U?$_List_iterator@V?$CIntelligentPointer@VCThingMarker@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@0@0V10@VIsCrateStackOfType@@@Z
// Pick-any: this TU also carries unused copies of ?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ (retail 0x00485033, size mode)
// Pick-any: and of ??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ (retail 0x0048550C, size mode), byte for byte those of the landed row 0x0087F3A0.
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B7140, 343 bytes (+ int3 padding), `ret 10h` (__fastcall: the hidden
//   back_insert_iterator result pointer in ecx; first, last, dest and the 4-byte predicate on the stack).
// Name: Lionhead's `copy_if` (FableWin.pdb `copy_if<_List_const_iterator<...CIntelligentPointer<CThingMarker>...>,
//   back_insert_iterator<vector<...>>, IsCrateStackOfType>`; the catalog `_Copy_if<...>` is the VC8 Dinkumware helper
//   of the later build). Caller 0x007B6B35.
// Callees: CBaseIntelligentPointer() @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90 (the predicate's
//   by-value CIntelligentPointer<CThingMarker> copy, vtable 0x0125A860, and push_back's in-place copy),
//   CDefClassBase::GetSubDef<CCrateStackDef const>(CDefPointer<...>*) @ 0x0065F7B4 on the marker's PBaseDef (+0x70),
//   ~CBaseIntelligentPointer @ 0x00A01C10 (the predicate argument), vector::_M_insert_overflow @ 0x007B6EF0 (full
//   vector; the `const __false_type&` tag homed in a dead frame word).
// Layout: CThing interface bitset +0x20 (0xB5 = CTCCrateStack: word 5 bit 21, `test [eax+34h],200000h`), interface map
//   +0x44, PBaseDef +0x70; CCrateStackDef::StackType +0x28 (Ego_r.pdb); CDefClassBase RefCount +4, Delete slot 1.
// Shape: `for (; first != last; ++first) if (pred(*first)) *dest++ = *first; return dest;` with the by-value predicate
//   `__forceinline` (VC7.1 otherwise calls it, building the CIntelligentPointer copy as an argument). The predicate looks
//   the CTCCrateStack up (PeekTC: the binary search survives although its result is unused), then fetches the marker
//   pointer in its own statement BEFORE the GetSubDef call (`GetPItem` precedes `push &def` in retail; the one-line
//   `marker->PBaseDef->GetSubDef(&def)` pushes first) and compares the sub-def's StackType. VC7.1
//   sees the TU's own bodies as retail did: GetSubDef writes only its out slot (the def holder then lives in the dead `dest` slot, is
//   not reloaded, and the holder's null test folds away after the StackType load), and _M_insert_overflow (the STLport body of the
//   landed 0x007B6EF0, called here) never touches its `const __false_type&` tag, so VC7.1 homes the tag in the live `first` slot.
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCRATESTACKDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_WAREHOUSE_MOVE_CRATES_PASS29   // GetSubDef<CCrateStackDef>: the visible body, in the home's mode: this pick-any copy equals 0x0065F7B4
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CBaseObject.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase_GetSubDef.h"
extern "C" void* __cdecl malloc(unsigned int size);                     // 0x00BFEA0E
extern "C" void __cdecl free(void* p);                                  // 0x00BFEA14
inline void* operator new(unsigned int, void* where) throw() { return where; }

class CTCBase;
class CBaseObject;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL        // the copied item is held in a local
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_OWNER_POINTEE CThingMarker          // ??_G 0x0065D863 is size code (30 bytes, `pop ecx`)
#include "engine/CIntelligentPointer_SizeOwner.inl"

struct STCEntry {
    long     m_kind;
    CTCBase* m_pTC;
};

struct CTCMap {                                  // CVectorMap<ETCInterfaceType, CTCBase*> (STLport vector, 12 bytes)
    STCEntry* m_pFirst;
    STCEntry* m_pLast;
    STCEntry* m_pEnd;
    const STCEntry* LowerBound(const unsigned long& kind) const   // 0x004365B0 (inline here)
    {
        const STCEntry* it = m_pFirst;
        int len = int(m_pLast - m_pFirst);
        while (len > 0) {
            int half = len / 2;
            const STCEntry* middle = it + half;
            if (middle->m_kind < (long)kind) {
                it = middle + 1;
                len = len - half - 1;
            } else
                len = half;
        }
        return it;
    }
};

class CThing : public CBaseObject {
public:
    unsigned char  _pad08[0x20 - 0x8];
    unsigned long  m_tcMask[8];                  // +0x20
    unsigned char  _pad40[4];
    CTCMap         m_tcs;                        // +0x44
    unsigned char  _pad50[0x70 - 0x50];
    CDefClassBase* PBaseDef;                     // +0x70 (CDefPointer<const CThingBaseDef>::Data)
    unsigned long HasTC(long kind) const { return m_tcMask[kind >> 5] & (1UL << (kind & 31)); }
    template <class T> FABLE_FORCEINLINE bool PeekTC(const T** out) const
    {
        if (HasTC(T::INTERFACE_TYPE)) {
            const CTCMap* map = &m_tcs;
            const STCEntry* it = map->LowerBound((unsigned long)T::INTERFACE_TYPE);
            *out = (const T*)((it == map->m_pLast || T::INTERFACE_TYPE < it->m_kind) ? map->m_pLast : it)->m_pTC;
            return true;
        }
        return false;
    }
};

class CThingMarker : public CThing {
};

class CTCCrateStack {
public:
    enum { INTERFACE_TYPE = 0xB5 };
};

class IsCrateStackOfType {
public:
    long Type;                                   // +0x0
    explicit IsCrateStackOfType(long type) : Type(type) { }
    FABLE_FORCEINLINE bool operator()(CIntelligentPointer<CThingMarker> marker) const
    {
        const CTCCrateStack* stack;
        if (marker->PeekTC(&stack)) {
            CDefPointer<const CCrateStackDef> def;
            const CThingMarker* thing = marker.operator->();
            thing->PBaseDef->GetSubDef(&def);
            return def->StackType == Type;
        }
        return false;
    }
};

namespace std {

struct __false_type { __false_type() { } };

template <class _Tp> class allocator {
public:
    allocator() { }
    allocator(const allocator&) { }
    _Tp* allocate(unsigned int __n, const void* = 0) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};

template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
    _STLP_alloc_proxy(const _MaybeReboundAlloc& __a, _Value __p) : _MaybeReboundAlloc(__a), _M_data(__p) { }
};

template <class _Tp> inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }

template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _T1, class _T2> inline void _Copy_Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator> inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}

template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last,
                                                                  _ForwardIter __result, const __false_type&)
{                                                                                              // 0x007B6D20
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}

template <class _ForwardIter, class _Size, class _Tp>
_ForwardIter __fastcall __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x,
                                                                    const __false_type&)
{                                                                                              // 0x007B6D70
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}

template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;
};

template <class _Tp, class _Alloc = allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
public:
    typedef _Tp value_type;
    void push_back(const _Tp& __x)
    {
        if (this->_M_finish != this->_M_end_of_storage._M_data) {
            _Construct(this->_M_finish, __x);
            ++this->_M_finish;
        }
        else
            _M_insert_overflow(this->_M_finish, __x, __false_type(), 1UL, true);
    }
    typedef unsigned int size_type;
    typedef _Tp* pointer;
    size_type size() const { return size_type(this->_M_finish - this->_M_start); }
    protected:
    void _M_clear()
    {
        _Destroy(this->_M_start, this->_M_finish);
        this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    }
    public:
    protected:
    void _M_set(pointer __s, pointer __f, pointer __e)
    {
        this->_M_start = __s;
        this->_M_finish = __f;
        this->_M_end_of_storage._M_data = __e;
    }
    public:
    protected:
    void _M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len,
                            bool __atend = false);
    public:
};

template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::_M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&,
                                             size_type __fill_len, bool __atend)
{
    const size_type __old_size = size();
    const size_type __len = __old_size + (max)(__old_size, __fill_len);

    pointer __new_start = this->_M_end_of_storage.allocate(__len);
    pointer __new_finish = __new_start;
    __new_finish = __uninitialized_copy(this->_M_start, __position, __new_start, __false_type());
    // handle insertion
    if (__fill_len == 1) {
        _Copy_Construct(__new_finish, __x);
        ++__new_finish;
    } else
        __new_finish = __uninitialized_fill_n(__new_finish, __fill_len, __x, __false_type());
    if (!__atend)
        // copy remainder
        __new_finish = __uninitialized_copy(__position, this->_M_finish, __new_finish, __false_type());
    _M_clear();
    _M_set(__new_start, __new_finish, __new_start + __len);
}

template <class _Container> class back_insert_iterator {
protected:
    _Container* container;
public:
    typedef typename _Container::value_type value_type;
    explicit back_insert_iterator(_Container& __x) : container(&__x) {}
    back_insert_iterator<_Container>& operator=(const value_type& __value)
    {
        container->push_back(__value);
        return *this;
    }
    back_insert_iterator<_Container>& operator*() { return *this; }
    back_insert_iterator<_Container>& operator++() { return *this; }
    back_insert_iterator<_Container> operator++(int) { return *this; }
};

struct _List_node_base {
    _List_node_base* _M_next;
    _List_node_base* _M_prev;
};

template <class _Tp> struct _List_node : public _List_node_base {
    _Tp _M_data;
};

struct _List_iterator_base {
    _List_node_base* _M_node;
    _List_iterator_base(_List_node_base* __x) : _M_node(__x) {}
    void _M_incr() { _M_node = _M_node->_M_next; }
    bool operator==(const _List_iterator_base& __y) const { return _M_node == __y._M_node; }
    bool operator!=(const _List_iterator_base& __y) const { return _M_node != __y._M_node; }
};

template <class _Tp> struct _Const_traits {
    typedef const _Tp& reference;
};

template <class _Tp, class _Traits> struct _List_iterator : public _List_iterator_base {
    typedef _List_node<_Tp> _Node;
    _List_iterator(_Node* __x) : _List_iterator_base(__x) {}
    _List_iterator(const _List_iterator<_Tp, _Traits>& __x) : _List_iterator_base(__x._M_node) {}
    typename _Traits::reference operator*() const { return ((_Node*)_M_node)->_M_data; }
    _List_iterator<_Tp, _Traits>& operator++() { this->_M_incr(); return *this; }
};

template <class _InputIter, class _OutputIter, class _Predicate>
_OutputIter __fastcall copy_if(_InputIter __first, _InputIter __last, _OutputIter __result, _Predicate __pred)
{
    for ( ; __first != __last; ++__first)
        if (__pred(*__first))
            *__result++ = *__first;
    return __result;
}

typedef CIntelligentPointer<CThingMarker> CMarkerPtr;
template back_insert_iterator<vector<CMarkerPtr> > __fastcall
copy_if(_List_iterator<CMarkerPtr, _Const_traits<CMarkerPtr> >, _List_iterator<CMarkerPtr, _Const_traits<CMarkerPtr> >,
        back_insert_iterator<vector<CMarkerPtr> >, IsCrateStackOfType);
}
