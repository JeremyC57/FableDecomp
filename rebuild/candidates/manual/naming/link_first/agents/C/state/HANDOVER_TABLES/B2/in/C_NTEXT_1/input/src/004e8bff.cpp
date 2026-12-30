// std::uninitialized_fill_n(CDefIndex* first, unsigned int n, const CDefIndex& value) -- n copies of the value into raw memory
// Flags: /Gr
// Leaf: ??$uninitialized_fill_n@PAVCDefIndex@@IV1@@std@@YIPAVCDefIndex@@PAV1@IABV1@@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E8BFF, 27 bytes.
// Body: the shared template of stlport/fable_containers.h, instantiated on the proven types.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefIndex.h"
template CDefIndex* std::uninitialized_fill_n<CDefIndex*,unsigned int,CDefIndex >(CDefIndex*, unsigned int, const CDefIndex&);
