#ifndef FABLE_STLPORT_FABLE_LIST_RESIZE_DECL_H
#define FABLE_STLPORT_FABLE_LIST_RESIZE_DECL_H
// std::list with declared members only, for a unit that calls clear and resize out of line for one list and has the same members in place for another (in the
// manner of stlport/fable_list_base_decl.h; the switches of stlport/fable_containers.h hold for every list of a unit). STLport 4.6 names and layout.
// Rows: 0x00BBD200 CEngineInternalPrimitiveParticleGroup::ClearAllChildPrimitives, 0x00BBDCB0 list<CEnginePrimitiveHandle>::resize(size_type).
namespace std {
template <class _Tp> class allocator;
template <class _Tp> struct _List_node {
    _List_node* _M_next;                               // +0x00
    _List_node* _M_prev;                               // +0x04
    _Tp         _M_data;                               // +0x08
};
template <class _Tp, class _Alloc> class _List_base {
public:
    void clear();                                      // 0x00834F90 for CEnginePrimitiveHandle
    _List_node<_Tp>* _M_node;
};
template <class _Tp, class _Alloc = allocator<_Tp> > class list : public _List_base<_Tp, _Alloc> {
public:
    void resize(unsigned int new_size, const _Tp& x);  // 0x00BBDC60 for CEnginePrimitiveHandle, 0x00BBDA70 for long
#ifdef FABLE_RETAIL_STLP_LIST_RESIZE_DECL_DEFAULT_BODY
    void resize(unsigned int new_size) { resize(new_size, _Tp()); }
#else
    void resize(unsigned int new_size);                // 0x00BBDCB0 for CEnginePrimitiveHandle
#endif
};
} // namespace std
#endif
