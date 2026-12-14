// std::_Rb_tree<CUnprovenKey_00a394d0, CUnprovenValue_00a394d0, CUnprovenKeyOfValue_00a394d0, std::less<CUnprovenKey_00a394d0>, std::allocator<CUnprovenValue_00a394d0>>::_Rb_tree(std::less<CUnprovenKey_00a394d0> const &, std::allocator<CUnprovenValue_00a394d0> const &) -- STLport 4.6 tree constructor _Rb_tree(const _Compare&, const allocator_type&): allocate the header node, colour it red, root 0, leftmost/rightmost = header
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A394D0, 56 bytes.
// Types: unproven -- no retail evidence names this instantiation's key/value, so they are the per-instantiation
//   placeholders CUnprovenKey/Value/KeyOfValue_00a394d0 (key signed (jl/jge) or unobserved, node 0x14); every row of the instantiation shares them.
// Model: STLport 4.6 stl/_tree.h + stl/_tree.c text in namespace std (speed TU); explicit instantiation emits the member as
//   its own COMDAT, as retail kept every used inline member (no /OPT:REF). Replaces the invented stand-in (was std::_Rb_tree<T_node0x14_00a394d0>::_Rb_tree).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a394d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAE@ABU?$less@K@1@ABV?$allocator@K@1@@Z
// Flags: /O2 /Oy /W3
// The original DebugCycleThroughSpeech Main owns a std::set<unsigned long>.
#define FABLE_RETAIL_STLP_SET
#include "fable_compiler.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator<unsigned long> >::_Rb_tree(const std::less<unsigned long>&, const std::allocator<unsigned long>&);
