// std::_Destroy(CGraphicFrame*) -- STLport destroy of one element: ~CGraphicFrame, expanded
// Leaf: ??$_Destroy@VCGraphicFrame@@@std@@YIXPAVCGraphicFrame@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2EEC0, 96 bytes, __fastcall; no caller and no stored address in Fable.exe.
// Flags: /Gr
// Name: the function of the STLport source for the element CGraphicFrame (the debug build used another library, so no PDB has it). It stands between the deleting destructor of CGraphicFrame
//   0x00B2ED60 and std::__destroy_aux<CGraphicFrame*> 0x00B2EFB0; VC7.1 writes the three in this order for a vector of frames. It was named UnInitialise_00b2eec0 before.
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#include "engine/CGraphicFrame.h"
#include "stlport/fable_containers.h"
template void std::_Destroy<CGraphicFrame>(CGraphicFrame*);
