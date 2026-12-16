// std::_Rb_tree<EHeroAbility, pair<const EHeroAbility, SExpSpendUndo> >::erase(iterator pos) -- STLport map erase of one node: unlink and rebalance, destroy the undo record, free the node
// Leaf: ?erase@?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579D55, 61 bytes, thiscall `ret 4` (the iterator by value). The
//   CTCInventoryExperience::UndoableAbilityBuys map (Ego_r.pdb: map<EHeroAbility, SExpSpendUndo>), erased from
//   CTCInventoryExperience::UndoBuyAbility (0x00576C4F). The catalog label is descriptive.
// Callees: _Rb_global<bool>::_Rebalance_for_erase @ 0x0042A34E (static cdecl: node, root&, leftmost&, rightmost&),
//   pair<const EHeroAbility, SExpSpendUndo>::`scalar deleting destructor' @ 0x005799FD (given 0: the value's
//   implicit destructor; it runs the out-of-line ~SExpSpendUndo 0x005797FA on +4), free @ 0x00BFEA14.
// Shape: STLport 4.x verbatim: `_Link_type __y = (_Link_type)_Rb_global_inst::_Rebalance_for_erase(
//   __position._M_node, _M_header._M_data->_M_parent, _M_header._M_data->_M_left, _M_header._M_data->_M_right);
//   _Destroy(&__y->_M_value_field); _M_header.deallocate(__y, 1); --_M_node_count;` -- an explicit destructor call
//   on a pair whose destructor is IMPLICIT and non-trivial goes through its `??_G` with 0 (the pair has no `??1`).
// Layout: node colour +0, parent +4, left +8, right +0xC, key +0x10, SExpSpendUndo +0x14.
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_ERASE, FABLE_RETAIL_STLP_TREE_ERASE_BODY); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?erase@?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@@2@@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
enum EHeroAbility { EHeroAbility_Force32 = 0x7fffffff };
struct SExpSpendUndo {                               // Ego_r.pdb: four list<long> + nine longs (retail lists 12 bytes)
public:
    unsigned char Lists[0x30];                      // Generals, Strengths, Skills, Wills (+0x00..+0x24)
    long Levels;                                    // +0x30
    long General, Strength, Skill, Will;            // +0x34..+0x40
    long aGeneral, aStrength, aSkill, aWill;        // +0x44..+0x50
    ~SExpSpendUndo();                               // 0x005797FA
};
typedef std::pair<const EHeroAbility, SExpSpendUndo> V;
typedef std::_Rb_tree<EHeroAbility, V, std::_Select1st<V>, std::less<EHeroAbility>, std::allocator<V> > CPortTree;
template void CPortTree::erase(CPortTree::iterator);
