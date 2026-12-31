import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
N9='?clear@?$map@JVCCharString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@3@@std@@QAEXXZ'
new(S,'009f9a50','''// std::map<long, CCharString>::clear() -- STLport 4.6 _map.h clear(): _M_t.clear() inline (when the tree holds nodes, _M_erase 0x00451B4B on the root,
//   then the header's left / parent / right reset and the count zeroed)
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F9A50, 51 bytes, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Name: the callee 0x00451B4B is _M_erase of map<long, CCharString>; the address stands among the functions of CProfileManager, whose member IDToProfileName is
//   that map (Ego_r.pdb +0x58). The tree's own clear is 0x00453607, so this is the clear of the container (the pair 0x004AC190 / 0x00708DD0 of set<CCharString> is the same case).
// Form: a local text of STLport's map and tree with the tree's clear written in the map's: the shared stlport/fable_map.h would also write the tree's own clear, a speed copy
//   that differs from its home 0x00453607 (size unit).
class CCharString;
namespace std {
template <class _Tp> class allocator { };
template <class _Tp> struct less { };
template <class _T1, class _T2> struct pair;
template <class _Pair> struct _Select1st { };
template <class _Value> struct _Rb_tree_node;
struct _Rb_tree_node_base {
    bool _M_color;                       // +0x00
    _Rb_tree_node_base* _M_parent;       // +0x04
    _Rb_tree_node_base* _M_left;         // +0x08
    _Rb_tree_node_base* _M_right;        // +0x0c
};
template <class _Key, class _Tp, class _Compare, class _Alloc> class map;
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc> class _Rb_tree {
    template <class _K, class _T, class _C, class _A> friend class map;
    _Rb_tree_node_base* _M_header;       // +0x00
    unsigned int _M_node_count;          // +0x04
    void _M_erase(_Rb_tree_node<_Value>* __x);   // 0x00451B4B
};
template <class _Key, class _Tp, class _Compare = less<_Key>, class _Alloc = allocator<pair<const _Key, _Tp> > > class map {
public:
    void clear() {                       // _M_t.clear()
        if (_M_t._M_node_count != 0) {
            _M_t._M_erase((_Rb_tree_node<pair<const _Key, _Tp> >*)_M_t._M_header->_M_parent);
            _M_t._M_header->_M_left = _M_t._M_header;
            _M_t._M_header->_M_parent = 0;
            _M_t._M_header->_M_right = _M_t._M_header;
            _M_t._M_node_count = 0;
        }
    }
private:
    _Rb_tree<_Key, pair<const _Key, _Tp>, _Select1st<pair<const _Key, _Tp> >, _Compare, _Alloc> _M_t;
};
}
template void std::map<long, CCharString>::clear();
'''%N9)
NA='??1CAnimationStateBlock@CMeshBankStateBlock@@QAE@XZ'
new(S,'00a2d090','''// CMeshBankStateBlock::CAnimationStateBlock::~CAnimationStateBlock() -- the set of excluded bones destroyed (its tree cleared through 0x004ABA70, the header freed)
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2D090, 66 bytes; unreferenced (expanded in ~CMeshBankStateBlock 0x00A2D710).
// Name: FableWin.pdb; compiler-generated there and in Ego_r.pdb. The one member is std::set<CCharString> ExcludedBones, and 0x004ABA70 is that set's _M_erase; the address
//   stands beside the destructor of the sister block CLODStateBlock 0x00A2CFE0.
#define FABLE_RETAIL_CMESHBANKSTATEBLOCK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CMeshBankStateBlock.h"
namespace {
// Fidelity: scaffolding, not retail. Its use makes the compiler write the destructor; internal to this unit, never called.
void DestroyBlock(CMeshBankStateBlock::CAnimationStateBlock* block) { block->~CAnimationStateBlock(); }
void (*const DestroyBlockUse)(CMeshBankStateBlock::CAnimationStateBlock*) = &DestroyBlock;
}
'''%NA)
c={l.split('\t')[0] for l in open('choice.tsv')}
with open('choice.tsv','a') as f:
    for a,n in (('009f9a50',N9),('00a2d090',NA)):
        if a not in c: f.write('%s\t%s\n'%(a,n))
