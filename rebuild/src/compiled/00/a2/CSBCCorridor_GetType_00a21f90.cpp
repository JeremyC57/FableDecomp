// CSBCCorridor::GetType() -- returns ESBC_CORRIDOR
// Leaf: ?GetType@CSBCCorridor@@UAE?AW4ESB_TYPE@CSB@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A21F90.
// Identity: slot 2 of the vftable that the constructor 0x00A21F50 stores, RTTI .?AVCSBCCorridor@@.
// Name: the spelling is in FableWin.pdb (one PDB name set). Was the stand-in ?CSBCCorridor_GetType@@YIHXZ (GEN5, 2026-12-22, kit GEN_CSB_1).
#define FABLE_RETAIL_SB_CORRIDOR_PASS29
#define FABLE_RETAIL_CSB
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CSBCCorridor.h"

CSB::ESB_TYPE CSBCCorridor::GetType()
{
    return ESBC_CORRIDOR;
}
