// CEngineVSConstantLayoutRepeatedMesh::CEngineVSConstantLayoutRepeatedMesh() -- run the base constructor, then name the registers this layout uses
// Leaf: ??0CEngineVSConstantLayoutRepeatedMesh@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDB080. Name: Ego_r.pdb and FableWin.pdb. Class table 0x012A7CE4; the base is the one of the type descriptor.
// Callees: CEngineVSConstantLayoutBasic 0x00BDBB70, CBaseClass 0x0099A2D0 and ~CBaseClass 0x0099A2E0 for each temporary range.
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT_SETTERS_INLINE
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_IMPLICIT_COPY
#define FABLE_RETAIL_CSHADERCONSTANTRANGE_CTORS_INLINE
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES
#define FABLE_RETAIL_CENGINEVSCONSTANTLAYOUTREPEATEDMESH
#include "engine/CEngineVSConstantLayoutRepeatedMesh.h"

CEngineVSConstantLayoutRepeatedMesh::CEngineVSConstantLayoutRepeatedMesh()
{
    LightingResults = CShaderConstantRange(0x33, 0x10);
    MainLightLightingResults = CShaderConstantRange(0x43, 0x10);
    ObjectMatricies = CShaderConstantRange(0x13, 0x10);
    ObjectOffsets = CShaderConstantRange(0x23, 0x10);
    SetUser(CShaderConstantRange(0x53, 0xd));
}
