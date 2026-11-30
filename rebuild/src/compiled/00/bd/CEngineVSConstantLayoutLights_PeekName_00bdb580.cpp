// Leaf: ?PeekName@CEngineVSConstantLayoutLights@@UBE?AVCCharString@@XZ
// CEngineVSConstantLayoutLights::PeekName  @ 00bdb580
// Struct-return __fastcall: returns a CCharString by value built from a
// literal string pointer (0x012a7d2c) and length -1 (null-terminated).
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/CEngineVSConstantLayoutLights.h (opt-ins FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTLIGHTS); the member is defined on the real class as the header declares it (NF533-1), the PDB
//   spelling ?PeekName@CEngineVSConstantLayoutLights@@UBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTLIGHTS
#include "fable_string.h"
#include "engine/CEngineVSConstantLayoutLights.h"

CCharString CEngineVSConstantLayoutLights::PeekName() const
{
    return CCharString("LayoutLights", -1);
}
