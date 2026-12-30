// Leaf: ?clear@?$_Rb_tree@_KU?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@U?$_Select1st@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@@std@@QAEXXZ
// CTCCarryable::OnKill @ 0047c880  (51 bytes)
// Name: clear_00824eb0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (clear) says what the body does. descriptive_names.tsv basis generated:link-only:template=_Rb_tree::clear; later evidence replaces it.
//   The body is an instance of _Rb_tree<T>::clear (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00824fb0 agree_std _Rb_tree<unsigned __int64, struct std::pair<unsigned __int64 const,.
// __fastcall, void, modeled as __fastcall(this in ecx).
// Retail idiom:
//   esi = this
//   if (this->m4 != 0) {
//       this->Detach( this->m0->f4 );   // __fastcall, one int arg
//       this->m0->f8 = this->m0;        // reloads this->m0 each store
//       this->m0->f4 = 0;
//       this->m0->fc = this->m0;
//       this->m4 = 0;
//   }
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSETS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CScriptedMapBrush.h"

typedef std::pair<unsigned __int64 const, CScriptedMapBrush::CThingPosAndOrientation> TThingToMove;
template void std::_Rb_tree<unsigned __int64, TThingToMove, std::_Select1st<TThingToMove>, std::less<unsigned __int64>, std::allocator<TThingToMove> >::clear();
