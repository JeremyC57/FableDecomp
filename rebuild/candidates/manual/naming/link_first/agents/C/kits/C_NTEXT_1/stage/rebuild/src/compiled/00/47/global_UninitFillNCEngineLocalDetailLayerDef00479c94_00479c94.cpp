// std::uninitialized_fill_n<CEngineLocalDetailLayerDef*> -- copies one definition into n raw places
// Leaf: ??$uninitialized_fill_n@PAVCEngineLocalDetailLayerDef@@IV1@@std@@YIPAVCEngineLocalDetailLayerDef@@PAV1@IABV1@@Z
// Inline-budget: __uninitialized_fill_n is __forceinline (switch of the shared header) -- Fable.exe has it expanded; with plain inline the size unit calls it: 19 bytes instead of 38.
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x00479C94, 38 bytes.
// Flags: /Gr
// Callee: the copy constructor 0x004773F1.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_CENGINELOCALDETAILLAYERDEF_COPY_CTOR_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineLocalDetailLayerDef.h"
#pragma optimize("s", on)

template CEngineLocalDetailLayerDef* FABLE_FASTCALL std::uninitialized_fill_n<CEngineLocalDetailLayerDef*, unsigned int, CEngineLocalDetailLayerDef>(
    CEngineLocalDetailLayerDef*, unsigned int, const CEngineLocalDetailLayerDef&);
