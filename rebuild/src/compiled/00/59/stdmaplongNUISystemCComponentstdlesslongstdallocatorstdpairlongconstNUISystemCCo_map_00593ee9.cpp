// std::map<long, NUISystem::CComponent*>::~map() -- STLport 4.6 container destructor (implicit): a tail jump to the member _Rb_tree's
//   destructor (0x00593AC7, kept out of line in this size TU)
// Leaf: ??1?$map@JPAVCComponent@NUISystem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593EE9, 5 bytes: `jmp 0x00593AC7`. No reference in retail (the TU's pick-any copy the linker kept);
//   new row (it had no manifest line: MANIFEST_ROW.tsv).
// Identity (agent DEF57, 2026-12-08): CTCInventory's map<long, NUISystem::CComponent*> members (Ego_r.pdb CTCInventory::ItemsMenuEntries
//   +0x1FC / AssignedIcons +0x208) destroyed on the shared stlport/fable_map.h: the ported 0x00589C55 ~CTCInventory (run tc) emits this
//   exact COMDAT (`jmp ~_Rb_tree`, the target bound at 0x00593AC7, landed DEF56 ta). In retail it follows the same map's default
//   constructor 0x00593ED0 (25 bytes, ends at 0x00593EE9). The same pair as 0x004DD2B1 / 0x004DF885 (map<long,long>).
// Name: FableWin.pdb carries this exact spelling (0x0211D457; one PDB set, used as proven: the class template arguments mangle alike in
//   Dinkumware and STLport, as 0x004DF885's ~map<long, long>).
// Model: the landed 0x004DF885 form: a destructor call through a pointer makes VC7.1 emit the implicit ~map COMDAT; the tree destructor is
//   declared only (FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY), so ~map is the 5-byte tail jump. The helper is not a retail function (no
//   address; as DestroyMapOfLongLong in 0x004DF885).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }

void DestroyMapOfLongToComponent(std::map<long, NUISystem::CComponent*>* container) { container->~map(); }