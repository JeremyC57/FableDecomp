// CLocalDetailPrimitiveRepeatedMesh::SetupPrimitiveDesc() -- return repeated-mesh descriptor with fade, lighting flags and scaled wind.
// Leaf: ?SetupPrimitiveDesc@CLocalDetailPrimitiveRepeatedMesh@@AAE?AUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@XZ
// Native0x00bf9bc0 length254; PDB donorAAB060 returns CAddMeshDesc by value, native hidden output+ret4.
// All scalar and pointer fields verified against PDB; the owner and its type are shared headers, the descriptor has none.
#include "fable_compiler.h"
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_PASS22_REPEATED_MESH_CLIP_SIMD
#define FABLE_RETAIL_REPEATED_MESH_LOAD_PASS30
#define FABLE_RETAIL_CLOCALDETAILOBJECTCOLLECTIONTYPE_NORMAL_AND_WIND
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_SETUPPRIMITIVEDESC
#include "engine/CLocalDetailPrimitiveRepeatedMesh.h"
class CEngineFadeDistance { public: float FadeStart,FadeEnd; CEngineFadeDistance(float s,float e):FadeStart(s),FadeEnd(e){} };
namespace NEnginePrimitiveManagerRepeatedStaticMeshes {
struct CAddMeshDesc {
 const C3DMeshInfo* MeshInfo;float MaxScale;const float* VectorNormals;long ObjectCount;const CSubsectionElement* SubSections;
 C3DBoundingBox BoundingBox;C3DBoundingSphere BoundingSphere;CEngineFadeDistance FadeDist;C4DVector* ObjectOffsets;C4DVector* ObjectMatricies;
 unsigned long EnginePrimitiveFlags;long AlphaRef;float AlphaMipBias;bool Persistent;unsigned long EPFFlags;const unsigned char* WindDelayArray;float WindScaleFactor;
 FABLE_FORCEINLINE CAddMeshDesc(const C3DMeshInfo* mesh,long n,C4DVector* matrices,C4DVector* offsets,const float* normals,const CSubsectionElement* sections,const unsigned char* wind,float scale,const C3DBoundingBox& box,const C3DBoundingSphere& sphere,float windscale,const CEngineFadeDistance& fade,unsigned long flags,long alpha,float bias,bool persistent,unsigned long epf):
 MeshInfo(mesh),MaxScale(scale),VectorNormals(normals),ObjectCount(n),SubSections(sections),BoundingBox(box),BoundingSphere(sphere),FadeDist(fade),ObjectOffsets(offsets),ObjectMatricies(matrices),EnginePrimitiveFlags(flags),AlphaRef(alpha),AlphaMipBias(bias),Persistent(persistent),EPFFlags(epf),WindDelayArray(wind),WindScaleFactor(scale*windscale){}
};
}
NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc CLocalDetailPrimitiveRepeatedMesh::SetupPrimitiveDesc() {
 CEngineFadeDistance fade(Type->PeekFadeStartBeforeVideoOptionModifier(),Type->PeekFadeEndBeforeVideoOptionModifier());
 unsigned long flags=0x100;if(Type->HasLandscapeNormalLighting()) flags=0x8100;
 return NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc(Type->PeekMesh(),ObjectCount,ObjectMatricies,ObjectOffsets,LandscapeNormalArray,SubSections,WindDelayArray,MaxObjectScale,BoundingBox,BoundingSphere,
  Type->PeekWindSkewRandomFactor(),fade,flags,Type->PeekAlphaRef(),Type->PeekAlphaMipBias(),true,1);
}
