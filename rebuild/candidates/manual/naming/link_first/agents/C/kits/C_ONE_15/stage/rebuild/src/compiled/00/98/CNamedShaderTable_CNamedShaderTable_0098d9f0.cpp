// CIndexedArray<CCharString>::~CIndexedArray() -- implicit destructor: clear and free the index map, then destroy the names and free their storage
// Leaf: ??1?$CIndexedArray@VCCharString@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0098D9F0, 113 bytes. Caller: ~CShaderRenderManager 0x0098ABF0, on its member at +0x3B4.
// Identity: FableWin.pdb; members (engine/CIndexedArray.h): the vector Array +0x00, the map IndexMap +0x0C.
// Callees: _Rb_tree<CCharString, pair<const CCharString, long>, ..>::_M_erase 0x0043020A, ~CCharString 0x0099EAE0 (per name), free 0x00BFEA14.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CINDEXEDARRAY_DTOR_ONE
#include "fable_string.h"
#include "engine/CIndexedArray.h"
typedef std::_Rb_tree<CCharString, std::pair<const CCharString, long>, std::_Select1st<std::pair<const CCharString, long> >, std::less<CCharString>, std::allocator<std::pair<const CCharString, long> > > CNameTree;
// Both are expanded in the destructor below; their own copies have the size form of their homes (clear: 0x0043027A).
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template <> inline void CNameTree::clear()
{
    if (_M_node_count != 0) {
        _M_erase(static_cast<_Rb_tree_node<pair<const CCharString, long> >*>(this->_M_header._M_data->_M_parent));
        this->_M_header._M_data->_M_left = this->_M_header._M_data;
        this->_M_header._M_data->_M_parent = 0;
        this->_M_header._M_data->_M_right = this->_M_header._M_data;
        _M_node_count = 0;
    }
}
template <> inline CNameTree::~_Rb_tree() { clear(); }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
template CIndexedArray<CCharString>::~CIndexedArray();
