// CEngineVSConstantLayoutParticles::CEngineVSConstantLayoutParticles() -- run the base constructor, then name the registers this layout uses
// Leaf: ??0CEngineVSConstantLayoutParticles@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDAFF0. Name: Ego_r.pdb and FableWin.pdb. Class table 0x012A7CC8; the base is the one of the type descriptor.
// Callees: CEngineVSConstantLayoutLights 0x00BDB400, CBaseClass 0x0099A2D0 and ~CBaseClass 0x0099A2E0 for each temporary range.
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT_SETTERS_INLINE
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_IMPLICIT_COPY
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_CTORS_INLINE
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTPARTICLES
#include "engine/CEngineVSConstantLayoutParticles.h"

CEngineVSConstantLayoutParticles::CEngineVSConstantLayoutParticles()
{
    SetUser(CShaderConstantRange(0x26, 0x3a));
}
