// std::vector<CLensFlareElementDef>::~vector() -- destroy the elements, free the block
// Leaf: ??1?$vector@VCLensFlareElementDef@@V?$allocator@VCLensFlareElementDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453327, 35 bytes.
// Identity: its only caller, the deleting destructor of CSkyDef 0x00455899 (vftable 0x0123353C), destroys the member FlareElements at +0x74 (Ego_r.pdb) with it.
// Form of the landed 0x004DFA35.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CLensFlareElementDef.h"
#pragma optimize("s", on)

template std::vector<CLensFlareElementDef >::~vector();
