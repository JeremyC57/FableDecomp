// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@V?$allocator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@1@@Z


#pragma optimize("s", on)
#include <stdlib.h>
enum EOpinionDeedType;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _Tp> class allocator { };
template <class _Tp> struct less { };
template <class _Tp> struct _Select1st;
template <class _Tp> struct _Identity;
struct _Rb_tree_node_base {
    bool                _M_color;
    unsigned char       _pad[3];
    _Rb_tree_node_base* _M_parent;
    _Rb_tree_node_base* _M_left;
    _Rb_tree_node_base* _M_right;
};
template <class _Tp, class _Alloc> struct _Rb_tree_base {
    _Rb_tree_node_base* _M_header;
    _Rb_tree_base(const _Alloc& __a);
};
template <class _Tp, class _Alloc> _Rb_tree_base<_Tp, _Alloc>::_Rb_tree_base(const _Alloc&)
{
    *(unsigned long*)&_M_header &= 0;
    _M_header = (_Rb_tree_node_base*)malloc(0x18);
}
template struct _Rb_tree_base<pair<const EOpinionDeedType, bool>, allocator<pair<const EOpinionDeedType, bool> > >;
}
