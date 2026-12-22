// clear_00673dd0(CTCCarryable*) @ 00673dd0  (51 bytes) -- _Rb_tree<EHeroTrainableStatType, pair<.., float> >::clear() expanded: erase every node from the root and reset the header
// Leaf: ?clear_00673dd0@@YIXPAVCTCCarryable@@@Z
// Name: clear_00673dd0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (clear) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Rb_tree::clear; later evidence replaces it.
// __fastcall, void, modeled as __fastcall(this in ecx).
//
// Retail idiom:
//   esi = this
//   if (this->m4 != 0) {
//       this->Detach( this->m0->f4 );   // __fastcall, one int arg
//       this->m0->f8 = this->m0;        // reloads this->m0 each store
//       this->m0->f4 = 0;
//       this->m0->fc = this->m0;
//       this->m4 = 0;
//   }
// The tree type follows from its callee, _M_erase 0x004506ED (Ego_r.pdb member of CCreatureDef; bound so by the landed 0x006768F0). Nothing in retail refers to this copy, so the function keeps its link-only name.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EHeroTrainableStatType.h"
typedef std::_Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, float>, std::_Select1st<std::pair<EHeroTrainableStatType const, float> >, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, float> > > TStatTree;
class CTCCarryable;
void __fastcall clear_00673dd0(CTCCarryable* self) { ((TStatTree*)self)->clear(); }
#pragma optimize("s", on)   // the state at the end of the file is the one the unused out-of-line copy of clear() takes: its home 0x00450EDF is size-optimised
