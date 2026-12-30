#ifndef FABLE_STLPORT_FABLE_LIST_BASE_DECL_H
#define FABLE_STLPORT_FABLE_LIST_BASE_DECL_H
// STLport 4.6 std::list, only as far as its destructor: list is one pointer to the sentinel node, kept by _List_base, whose destructor is out of line in Fable.exe.
// For rows with std models of their own that hold a list member and never touch its nodes (0x00756D00, 0x007AE3D0: CStringParser::Comments, ~_List_base
// 0x004046B0). Not together with stlport/fable_containers.h, which has the whole classes. Declare std::allocator before use.
namespace std {
template <class _Tp> class allocator;
template <class _Tp, class _Alloc> class _List_base {
public:
    ~_List_base();                                     // 0x004046B0 for CStringParserCommentBoundaries
#ifdef FABLE_RETAIL_STLP_LIST_BASE_DECL_CLEAR_ONE
    void clear();                                      // opt-in (rows 0x00CDB530, 0x00CDB730): 0x00CD4DF0 for CScriptThing. Declaration only.
#endif
    void* _M_node;
};
template <class _Tp, class _Alloc = allocator<_Tp> > class list : public _List_base<_Tp, _Alloc> { };
} // namespace std
#endif
