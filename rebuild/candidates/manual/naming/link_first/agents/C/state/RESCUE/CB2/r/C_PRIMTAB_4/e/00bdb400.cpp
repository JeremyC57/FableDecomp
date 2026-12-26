// CEngineVSConstantLayoutLights::CEngineVSConstantLayoutLights() -- run the base constructor, then name the registers this layout uses
// Leaf: ??0CEngineVSConstantLayoutLights@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDB400. Name: Ego_r.pdb and FableWin.pdb. Class table 0x012A7D24; the base is the one of the type descriptor.
// Callees: CEngineVSConstantLayoutBasic 0x00BDBB70, CBaseClass 0x0099A2D0 and ~CBaseClass 0x0099A2E0 for each temporary range.
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT_SETTERS_INLINE
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_IMPLICIT_COPY
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_CTORS_INLINE
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTLIGHTS
#include "engine/CEngineVSConstantLayoutLights.h"

CEngineVSConstantLayoutLights::CEngineVSConstantLayoutLights()
{
    SetShadowedSpotlightFalloffTransform(CShaderConstantRange(0xf, 3));
    SetShadowedSpotlightAttenuation(CShaderConstantRange(0x24, 1));
    SetShadowedSpotlightColour(CShaderConstantRange(0x25, 1));
    SetLightArray(CShaderConstantRange(0x13, 0xc));
    SetLightAttenuations(CShaderConstantRange(0x1f, 4));
    SetLightGlobals(CShaderConstantRange(0x23, 1));
    SetLightSize(2);
    SetUser(CShaderConstantRange(0x26, 0x3a));
}
