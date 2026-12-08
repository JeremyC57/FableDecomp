// std::map<EIdleStateGroup, CAIStateGroupBase*>::~map() -- STLport 4.6 container destructor (implicit): a tail jump to the member
//   _Rb_tree's destructor (0x004DD56C, kept out of line in this size TU)
// Leaf: ??1?$map@W4EIdleStateGroup@@PAVCAIStateGroupBase@@U?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DFAC0, 5 bytes: `jmp 0x004DD56C`. No reference in retail (the TU's pick-any copy the linker kept);
//   new row (it had no manifest line: MANIFEST_ROW.tsv; function_partition UNREFERENCED_INCOMPLETE_00 lists it MISSING, manifest-gaps.tsv
//   the 5-byte gap after 0x004DFAA7).
// Identity (agent DEF59, 2026-12-08): CTCIdleScheduler::IdleStates (Ego_r.pdb, engine/CTCIdleScheduler.h +0x0C,
//   map<EIdleStateGroup,CAIStateGroupBase*>). In retail it follows the same map's default constructor 0x004DFAA7 (25 bytes, ends at
//   0x004DFAC0), and its target 0x004DD56C is that map's tree destructor (respelt in DEF59 run cb). The same pair as 0x00593ED0 / 0x00593EE9
//   (map<long, NUISystem::CComponent*>) and 0x004DD2B1 / 0x004DF885 (map<long,long>).
// Name: FableWin.pdb carries std::map<enum EIdleStateGroup,CAIStateGroupBase *,...>::~map (S_GPROC32 at symbols offset 714904, this exact decorated name at
//   publics offset 8401652; one PDB
//   set, used as proven: the class template arguments mangle alike in Dinkumware and STLport, as 0x00593EE9).
// Model: the landed 0x004DF885 / 0x00593EE9 form: a destructor call through a pointer makes VC7.1 emit the implicit ~map COMDAT; the tree
//   destructor is declared only (FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY), so ~map is the 5-byte tail jump. The helper is not a retail
//   function (no address; as DestroyMapOfLongToComponent in 0x00593EE9).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
enum EIdleStateGroup;
class CAIStateGroupBase;

void DestroyMapOfIdleStateGroupToStateGroup(std::map<EIdleStateGroup, CAIStateGroupBase*>* container) { container->~map(); }