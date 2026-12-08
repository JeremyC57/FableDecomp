// std::map<long, NUISystem::CComponent*>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator
//   temporaries
// Leaf: ??0?$map@JPAVCComponent@NUISystem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593ED0, 25 bytes, thiscall plain `ret`, /Os (frame; both empty temporaries packed into one
//   `[ebp-1]` slot, `lea eax,[ebp-1]` twice; returns this).
// Identity: the constructor 0x00590D32 builds CTCInventory::ItemsMenuEntries (+0x1FC) and AssignedIcons (+0x208) (Ego_r.pdb map<long,
//   NUISystem::CComponent *,...>) through it (0x00590E26 / 0x00590E31); ported onto engine/CTCInventory.h (agent DEF58 run ca), that row calls
//   this spelling. The same map's tree destructor is 0x00593AC7 and its ~map stub 0x00593EE9 (landed, FableWin.pdb), right after this body.
// Name: FableWin.pdb 0x0214CFB4 ??0?$map@JPAVCComponent@NUISystem@@...@std@@QAE@XZ (one PDB set; no descriptive line). Was the made-up
//   ?map@map_T_00593ed0@std@@QAEPAU12@XZ (catalog std::map<T_00593ed0>::map; key / value types now from the binder); 0x00590D32 bound it as
//   the made-up ??0CComponentByLongMap@@QAE@XZ.
// Callees: the tree constructor _Rb_tree(const less<long>&, const allocator&) 0x00593A9D (respelt in this run).
// Model: the landed map<long,long> 0x004DF86C form: stlport/fable_map.h with the tree constructor's body visible but kept out of line
//   (FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE: VC7.1 then knows it keeps no reference to the temporaries and packs them into one slot);
//   the tree destructor declared only (FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY; 0x00593AC7 is its own row). The object's tree / tree-base
//   constructor COMDATs are retail's 0x00593A9D / 0x005932EA bodies (pk EQ).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
template std::map<long, NUISystem::CComponent*, std::less<long>, std::allocator<std::pair<const long, NUISystem::CComponent*> > >::map();
