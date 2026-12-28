// std::_Rb_tree::insert_unique(iterator position, const value_type& v) -- (map<CCharString, CCountedPointer<NUISystem::CComponent> >) STLport 4.6 hinted unique insert: begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@V?$CCountedPointer@VCComponent@NUISystem@@@@@2@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042CF69, 456 bytes, thiscall `ret 0Ch` (hidden iterator result, position, v), ebp frame (a size-optimised /Os module: unaligned entry).
// Identity (proven): std::_Rb_tree<CCharString, pair<const CCharString, CCountedPointer<NUISystem::CComponent>>, _Select1st<...>, less<CCharString>, allocator<...> >::insert_unique(iterator, const value_type&); evidence: the tree is map<CCharString, CCountedPointer<NUISystem::CComponent> > (NUISystem::CManager): _M_insert 0x0042CC03 / node factory 0x0042BE2F -> pair copy 0x0042A961 (families J044 / J041); the hinted insert 0x0042CF69 serves the landed operator[] 0x0042D45D (through 0x0042D2A9); this body calls that tree's _M_insert 0x0042CC03 and its insert_unique(v) 0x0042CC98; its call sites: 0x0042D2BA
// Label: the manifest's "CMemoryAllocatorVariableSize_InsertStringNode" is a descriptive placeholder (family J046: five byte-similar hinted inserts over CCharString keys, each its own
//   COMDAT; retail has no identical-code folding, so each address is one tree type).
// Callees: std::less<CCharString>::operator() 0x0042AAB3 (??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z), _M_insert 0x0042CC03 (family J044),
//   insert_unique(const value_type&) 0x0042CC98 (family J045), std::_Rb_global<bool>::_M_increment 0x004292C0 / _M_decrement 0x004294E2 (__cdecl).
// Shape: STLport 4.6 _tree.c verbatim (as the landed 0x0042C082 hinted insert of map<NUISystem::CComponent*, long>).
// Model: stlport/fable_map.h over fable_string.h (was a row-local STLport / CCharString model whose size-mode CBasicString<char>::operator<
//   copy differed from the speed-built home 0x00429950). The compare and the step functions keep their visible bodies (declared only, VC7.1
//   does not know that they write no memory): less<CCharString> 0x0042AAB3 and _Rb_global<bool>'s 0x004294E2 / 0x004292C0 are the size forms.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
// Inline-budget: FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (shared header) -- CCharString::operator< inside less<CCharString>, as in its home 0x0042AAB3;
//   without it this row is 419 bytes for 456.
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_MENU_BASICSTRING_SPEED_OWNER_PASS29   // 0x00429950 is speed code in this size unit
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY   // insert_unique(const value_type&) is only called
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
namespace NUISystem { class CComponent; }

typedef std::pair<const CCharString, CCountedPointer<NUISystem::CComponent> > TValue;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template TTree::iterator TTree::insert_unique(iterator, const TValue&);
