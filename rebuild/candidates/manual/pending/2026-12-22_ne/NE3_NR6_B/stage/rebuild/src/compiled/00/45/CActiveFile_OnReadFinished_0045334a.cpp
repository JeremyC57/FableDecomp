// std::vector<CEngineLocalDetailLayerDef>::~vector() -- destroy the elements, free the block
// Leaf: ??1?$vector@VCEngineLocalDetailLayerDef@@V?$allocator@VCEngineLocalDetailLayerDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045334A, 35 bytes.
// Identity: its only caller, the deleting destructor of CEngineLocalDetailGeneratorDef 0x00455CAB (vftable 0x01233674), destroys the member Layers at +0x3C (Ego_r.pdb) with it.
// Form of the landed 0x004DFA35.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CEngineLocalDetailLayerDef.h"
#pragma optimize("s", on)

template std::vector<CEngineLocalDetailLayerDef >::~vector();
