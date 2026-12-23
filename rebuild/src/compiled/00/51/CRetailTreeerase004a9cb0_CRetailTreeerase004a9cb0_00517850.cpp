// CStaticMapGenerationVisibiilityInfo::CMapDesc::~CMapDesc() -- the world map visibility descriptor's destructor: its set<long> VisibleMaps
//   is destroyed (STLport clear: erase every node through the out-of-line _M_erase, reset the header; then free the header node)
// Leaf: ??1CMapDesc@CStaticMapGenerationVisibiilityInfo@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00517850, 66 bytes, thiscall `ret`.
// Identity (NFB14 mapdesc, inferred; FLAGS): ~CMapDesc is out of line in both PDB sets (Ego_r 0x004B36E0, FableWin 0x01C92320
//   ??1CMapDesc@CStaticMapGenerationVisibiilityInfo@@QAE@XZ). Retail's only caller is vector<CMapDesc>::_M_fill_insert 0x0051C920 (0x0051CA1C,
//   the __x_copy temporary). The byte-identical set<long> tree destructor has its own address, 0x004AC140 (bound
//   ??1?$_Rb_tree@JJ... by 0x005AD305; callers 0x005AD53E / 0x0065B654 outside this family); retail links without identical-code folding,
//   so this second copy is a different function, and the one CMapDesc-only destructor is ~CMapDesc. Was the made-up
//   ??1CRetailTree_erase004a9cb0@@QAE@XZ (also 0x004AC140's self). The class has no user-written destructor in either PDB layout; the
//   destructor is defined here (empty body) so that this TU emits the out-of-line COMDAT retail kept.
// Callees: _Rb_tree<long>::_M_erase 0x004A9CB0, free 0x00BFEA14.
extern "C" void __cdecl free(void* block);                 // 0x00BFEA14
namespace std {
template <class _Tp> class allocator {
public:
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Tp> struct less { };
template <class _Tp> struct _Identity { };
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};
struct _Rb_tree_node_base {
    bool                _M_color;                          // +0x00
    _Rb_tree_node_base* _M_parent;                         // +0x04
    _Rb_tree_node_base* _M_left;                           // +0x08
    _Rb_tree_node_base* _M_right;                          // +0x0C
};
template <class _Value> struct _Rb_tree_node : public _Rb_tree_node_base {
    _Value _M_value_field;                                 // +0x10
};
template <class _Tp, class _Alloc> struct _Rb_tree_base {
    typedef _Rb_tree_node<_Tp> _Node;
    _STLP_alloc_proxy<_Node*, _Node, allocator<_Node> > _M_header;   // +0x00
    ~_Rb_tree_base() { _M_header.deallocate(_M_header._M_data, 1); }
};
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
class _Rb_tree : public _Rb_tree_base<_Value, _Alloc> {
public:
    typedef _Rb_tree_node<_Value>* _Link_type;
    unsigned int _M_node_count;                            // +0x04
    _Compare _M_key_compare;                               // +0x08
private:
    void _M_erase(_Link_type __x);                         // 0x004A9CB0
public:
    ~_Rb_tree() { clear(); }
    void clear()
    {
        if (_M_node_count != 0) {
            _M_erase((_Link_type)this->_M_header._M_data->_M_parent);
            this->_M_header._M_data->_M_left = this->_M_header._M_data;
            this->_M_header._M_data->_M_parent = 0;
            this->_M_header._M_data->_M_right = this->_M_header._M_data;
            _M_node_count = 0;
        }
    }
};
template <class _Key, class _Compare = less<_Key>, class _Alloc = allocator<_Key> >
class set {
public:
    _Rb_tree<_Key, _Key, _Identity<_Key>, _Compare, _Alloc> _M_t;   // +0x00
};
}
class CStaticMapGenerationVisibiilityInfo {                // Ego_r.pdb: Maps +0x00, SeaBodies +0x10, EstimatedMaxCameraHeightAboveLandscape +0x20
public:
    struct CMapDesc {                                      // Ego_r.pdb / FableWin.pdb: 12 bytes, one member (spelling `Visibiility`: both PDB sets)
        std::set<long> VisibleMaps;                        // +0x00
        ~CMapDesc();
    };
};
inline CStaticMapGenerationVisibiilityInfo::CMapDesc::~CMapDesc()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void ReferenceDestructor(CStaticMapGenerationVisibiilityInfo::CMapDesc& object) { object.CStaticMapGenerationVisibiilityInfo::CMapDesc::~CMapDesc(); }
#pragma inline_depth()
}
