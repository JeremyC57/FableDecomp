// CIEngine::PeekGlobalAmbientColour() const -- the global ambient colour: opaque white (1, 1, 1, 1) built in the hidden return record
// Leaf: ?PeekGlobalAmbientColour@CIEngine@@UBE?BVCRGBFloatColour@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B28B60, length 23 bytes.
// Shape: one `mov ecx,3F800000h` feeding four stores through the hidden pointer, `ret 4`.
// Identity: retail RTTI places 0x00B28B60 in slot 84 of CIEngine's vftable 0x012A0D24, as engine/CIEngine.h's retail branch declares it (slot 83 is the
//   landed PeekGlobalDiffuseColour 0x00B28B40). The spelling ?PeekGlobalAmbientColour@CIEngine@@UBE?BVCRGBFloatColour@@XZ is in the FableWin.pdb name set.
// Naming kit P4A_MIX1 (PLAN4 E3): was ?PeekGlobalAmbientColour@CIEngine@@QAE?AUCRGBAColour_00b28b60@@XZ on a row-local CIEngine / CRGBAColour_00b28b60
//   model; the class models are now engine/CIEngine.h under FABLE_RETAIL_CIENGINE (preamble of the landed CIEngine_PeekGlobalDiffuseColour_00b28b40.cpp)
//   and engine/CRGBFloatColour.h (its default four-float member-initialiser constructor).
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CIENGINE_INHERITED_VALIDATE
#define FABLE_RETAIL_CIENGINE_RENDER
#include "fable_string.h"
#include "engine/CInitBaseClass.h"
#include "engine/CIEngine.h"
#include "engine/CRGBFloatColour.h"

const CRGBFloatColour CIEngine::PeekGlobalAmbientColour() const
{
    return CRGBFloatColour(1.0f, 1.0f, 1.0f, 1.0f);
}
