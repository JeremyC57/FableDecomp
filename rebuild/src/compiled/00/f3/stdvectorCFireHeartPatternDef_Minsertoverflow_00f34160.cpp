// std::vector<CFireHeartPatternDef>::_M_insert_overflow(pointer position, const CFireHeartPatternDef& x, const __false_type&, size_type fill_len, bool atend) -- STLport growth insert of the Fire Heart pattern defs: allocate size + max(size, fill_len) elements, copy-construct the head, x (once, or fill_len times) and the tail unless atend, destroy (virtual destructors) and free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@VCFireHeartPatternDef@@V?$allocator@VCFireHeartPatternDef@@@std@@@std@@IAEXPAVCFireHeartPatternDef@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F34160, 330 bytes, thiscall, `ret 14h` (five arguments).
// Identity (proven): element CFireHeartPatternDef -- 0x34 stride (0x4EC4EC4F reciprocal, `imul ecx,ecx,34h`); the per-element
//   copies call _Construct 0x00D34EC0 (bound ??$_Construct@VCFireHeartPatternDef@@V1@@std@@YIX... by the landed
//   vector<CFireHeartPatternDef>::_M_allocate_and_copy 0x00D35020) and the inline single copy runs the CDefClassBase copy
//   constructor 0x0046644C, stores the CFireHeartPatternDef vtable 0x012CCC50 (slot 18 Transfer 0x00D35070, slot 19 Copy
//   0x00D34FB0, slot 20 GetSizeofClass 0x00D34EF0) and copies PadActive (vector<bool> copy ctor 0x00D34F00) at +0x28.
//   Only caller 0x00F340FD (the vector's fill insert). STLport 4.6 protected member (IAE), as the landed
//   vector<CArenaRoundDef> / vector<CConversation> / vector<CFeatDef> rows. Catalog "vector_reallocate_insert_ThingBuildingDef_map" is wrong.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, _Construct 0x00D34EC0 (__fastcall, out of line in the three loops),
//   CDefClassBase::CDefClassBase(const CDefClassBase&) 0x0046644C, vector<bool>::vector(const vector&) 0x00D34F00, the element's
//   virtual destructor (vtable slot 0, flags 0).
// Shape: STLport 4.6 vector.c _M_insert_overflow with _M_clear's _Destroy loop inlined. Retail calls _Construct out of line inside the __uninitialized_copy / __uninitialized_fill_n loops but expands
//   the fill_len == 1 construct in place (the landed sibling vector<CArenaRoundDef> 0x00F34FB0 has the same split): the loops'
//   _Construct is the out-of-line __fastcall declaration and the single construct is written as its placement-new body.
//   With the header's own body (a _Construct call there as well) the row has 308 bytes; with a visible _Construct every copy is expanded (399).
// Layout: the retail polymorphic def-class chain from the shared header (FABLE_RETAIL_DEF_CLASS_BASE: CDefClassBase :
//   CDefPointeeBase : CResource : CIVCountedPointeeBase, 0x28 bytes); CFireHeartPatternDef has no user ctor/dtor in either PDB.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_COPY
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "engine/CFireHeartPatternDef.h"

namespace std {
template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::_M_insert_overflow(iterator __position, const _Tp& __x, const __false_type&,
                                             size_type __fill_len, bool __atend)
{
    const size_type __old_size = size();
    const size_type __len = __old_size + (max)(__old_size, __fill_len);

    iterator __new_start = this->_M_end_of_storage.allocate(__len);
    iterator __new_finish = __new_start;
    __new_finish = __uninitialized_copy(this->_M_start, __position, __new_start, __false_type());
    // handle insertion
    if (__fill_len == 1) {
        new ((void*)__new_finish) _Tp(__x);             // _Construct(__new_finish, __x), expanded in place
        ++__new_finish;
    } else
        __new_finish = __uninitialized_fill_n(__new_finish, __fill_len, __x, __false_type());
    if (!__atend)
        // copy remainder
        __new_finish = __uninitialized_copy(__position, this->_M_finish, __new_finish, __false_type());
    _M_clear();
    _M_set(__new_start, __new_finish, __new_start + __len);
}

template void vector<CFireHeartPatternDef>::_M_insert_overflow(CFireHeartPatternDef*, const CFireHeartPatternDef&, const __false_type&, unsigned int, bool);
}   // namespace std
