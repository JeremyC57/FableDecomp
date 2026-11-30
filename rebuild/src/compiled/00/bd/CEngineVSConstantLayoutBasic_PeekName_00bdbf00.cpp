// Leaf: ?PeekName@CEngineVSConstantLayoutBasic@@UBE?AVCCharString@@XZ
// CEngineVSConstantLayoutBasic::PeekName  @ 0x00bdbf00
// __fastcall, returns CCharString by value (hidden ret buffer as stack arg).
// Body: construct a CCharString from a fixed string literal with length -1.
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/CEngineVSConstantLayoutBasic.h (opt-ins FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTBASIC); the member is defined on the real class as the header declares it (NF533-1), the PDB
//   spelling ?PeekName@CEngineVSConstantLayoutBasic@@UBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTBASIC
#include "fable_string.h"
#include "engine/CEngineVSConstantLayoutBasic.h"
static const char* const kName = "LayoutBasic";

CCharString CEngineVSConstantLayoutBasic::PeekName() const
{
    return CCharString(kName, -1);
}
