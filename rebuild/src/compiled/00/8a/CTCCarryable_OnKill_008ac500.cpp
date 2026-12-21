// std::set<unsigned long>::clear() -- STLport 4.6 _set.h clear(): _M_t.clear() inline (when the tree holds nodes, _M_erase 0x004CF810 on the root,
//   then the header's left / parent / right reset and the count zeroed)
// Leaf: ?clear@?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AC500, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_3): the tree type is the proven callee's: 0x004CF810 is STLport _M_erase of set<unsigned long> (landed). An exe scan of
//   every rel32 call to it finds three bodies of the 51-byte clear shape: 0x004CFF70, landed as the tree's own _Rb_tree::clear; 0x00AD3900,
//   landed as QuadricOptimiserInternals::CIndexList::Clear (PDB name: a wrapper member that inlines its set's clear has the same bytes);
//   and this row. A wrapper member of some other class could have the same bytes too, so set<unsigned long>::clear (STLport's inline
//   forwarder to _M_t.clear(), emitted out of line) is a best guess by elimination (descriptive_names.tsv line, basis one-source:callee-tree).
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x004CF810 instead of emitting a
//   pick-any copy.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"

template void std::set<unsigned long >::clear();
