// std::map<EIdleStateGroup, long>::~map() -- STLport 4.6 container destructor (implicit): a tail jump to the member _Rb_tree's destructor
//   (0x004DD52B, kept out of line in this size TU)
// Leaf: ??1?$map@W4EIdleStateGroup@@JU?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DFAA2, 5 bytes: `jmp 0x004DD52B`. No reference in retail (the TU's pick-any copy the linker kept);
//   new row (it had no manifest line: MANIFEST_ROW.tsv; function_partition UNREFERENCED_INCOMPLETE_00 lists it MISSING, manifest-gaps.tsv
//   the 5-byte gap after 0x004DFA89).
// Identity (agent DEF59, 2026-12-08): CTCIdleScheduler::IdleStatesWeight (+0x18) and CIdleSchedulerDef::Period (+0x3C), both
//   map<EIdleStateGroup,long> (Ego_r.pdb). In retail it follows the same map's default constructor 0x004DFA89 (25 bytes, ends at
//   0x004DFAA2), and its target 0x004DD52B is that map's tree destructor (respelt in DEF59 run cb). The same pair as 0x004DFAA7 / 0x004DFAC0.
// Name: FableWin.pdb carries std::map<enum EIdleStateGroup,long,...>::~map (S_GPROC32 at symbols offset 713212, this exact decorated name at
//   publics offset 8400616; one PDB set, used as
//   proven: the class template arguments mangle alike in Dinkumware and STLport, as 0x004DF885).
// Model: the landed 0x004DF885 / 0x00593EE9 form (pointer destructor call; tree destructor declared only). The helper is not a retail
//   function (no address).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
enum EIdleStateGroup;

void DestroyMapOfIdleStateGroupToLong(std::map<EIdleStateGroup, long>* container) { container->~map(); }