// Leaf: ?ForceLoad@CWorldMap@@UAEXJ@Z
// Switch route (NF318, 2026-11-23): defined on the real class of engine/CWorldMap.h (class-model switch FABLE_RETAIL_CWORLDMAP; was ?ForceLoad@CWorldMap_Methods@@QAEXJ@Z);
//   the retail RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) names this PDB member at this address. Bytes unchanged.
// wfn1 WN1A (2026-12-01): the callee 0x00502620 is the protected Ego_r.pdb / FableWin.pdb ?LoadLevel@CWorldMap@@IAEXJW4ELoadType@1@@Z
//   (engine/CWorldMap.h FABLE_RETAIL_CWORLDMAP_LOADLEVEL), was the free __stdcall stand-in ?fl_helper@@YGXJH@Z: `this` is already in ecx,
//   so the thiscall call pushes the same two arguments (WAIT_FOR_LOAD = 0). Bytes unchanged.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_LOADLEVEL
#include "engine/CWorldMap.h"  // retyped onto the PDB layout; byte parity re-verified
void CWorldMap::ForceLoad(long x){ LoadLevel(x, WAIT_FOR_LOAD); }
