// std::list<NPlayerGui::CMultiStatBar::CStatUpdate>::_M_create_node(const CStatUpdate& __x) -- allocate a list node and copy the record into it
// Leaf: ?_M_create_node@?$list@VCStatUpdate@CMultiStatBar@NPlayerGui@@V?$allocator@VCStatUpdate@CMultiStatBar@NPlayerGui@@@std@@@std@@IAEPAU?$_List_node@VCStatUpdate@CMultiStatBar@NPlayerGui@@@2@ABVCStatUpdate@CMultiStatBar@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655495, 29 bytes, thiscall, `ret 4`.
// Identity (proven): its only caller is the list's insert(iterator, const value_type&) 0x00655B84, called only by the
//   push_front 0x00655F36 that NPlayerGui::CMultiStatBar::AddStatUpdate 0x00647457 applies to its Updates list; Ego_r.pdb NPlayerGui::CMultiStatBar::Updates is
//   list<NPlayerGui::CMultiStatBar::CStatUpdate> (a 12-byte record: the 0x14-byte node). The manifest's "std_allocate_and_copy_pair"
//   label is descriptive.
// Form: as row 0x00578F1A (the same template function), the types as in row 0x00655495, shared headers.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NPlayerGui {
class CMultiStatBar {
public:
    class CStatUpdate {                                          // Ego_r.pdb, 12 bytes
    public:
        unsigned long Members[3];
    };
};
}
#pragma optimize("s",on)
template std::_List_node<NPlayerGui::CMultiStatBar::CStatUpdate> * std::list<NPlayerGui::CMultiStatBar::CStatUpdate, std::allocator<NPlayerGui::CMultiStatBar::CStatUpdate> >::_M_create_node(NPlayerGui::CMultiStatBar::CStatUpdate const &);
