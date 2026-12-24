import glob,os,re
N=dict(l.strip().split('=',1) for l in open(os.environ['L']+'/ip2_ren.txt') if '=' in l)
for a,E,slot in (('00bcf760','Start',30),('00bcf930','End',31)):
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
    h=os.popen('git show HEAD:'+f).read()
    shape=re.search(r'(?s)// Shape:.*?\n(?=#include)',h).group(0)
    rot=re.search(r'(?s)struct CMatrix3x3 \{.*?\n\}\n\n?(?=class CEngineInternalPrimitiveMeshBase)',h).group(0)
    e=E.lower()
    t='''// CEngineInternalPrimitive2DAnimatedMesh::GetTransformFrame%s(CMatrix3x4& transform) const -- the object matrix at the %s of the frame: the %s orientation re-orthogonalised and normalised, CalcObjectMatrix at the %s position with a hundredth of the mesh's bounding radius as scale, then turned a quarter about X; always true
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 464 bytes, `ret 4`.
// Identity: slot %d of CEngineInternalPrimitive2DAnimatedMesh's vftable 0x012A7A44, inherited by CEngineInternalPrimitive2DMorphedAnimatedMesh's; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: CRightHandedSet::MakePerpendicular 0x00A22E10, C3DVector::AccurateNormalise 0x00A14440 (x2, from the inlined Normalise), CalcObjectMatrix 0x00BEBAA0.
// Constants: 0.01f 0x01230A5C, 0.0f 0x0122DEDC, 1.0f 0x0122DED8.
'''%(E,e,e,e,N[a],a.upper(),slot)+shape+'''#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DANIMATEDMESH
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_NORMALISE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_WORLDPOS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_CALCOBJECTMATRIX
#include "fable_compiler.h"
#include "engine/CRightHandedSet.h"
#include "engine/CMatrix3x4.h"
#include "engine/CEngineInternalPrimitive2DAnimatedMesh.h"
#include "engine/C3DMeshInfo.h"

'''+rot+'''bool CEngineInternalPrimitive2DAnimatedMesh::GetTransformFrame%s(CMatrix3x4& transform) const
{
    {
        CRightHandedSet orientation(Orientation.%sOrientation);
        orientation.MakePerpendicular();
        orientation.Normalise();
        CalcObjectMatrix(transform, WorldPos.%sPosition, orientation, MeshInfo->GetBoundingSphere().GetRadius() * 0.01f);
    }
    Rotate(transform, CMatrix3x3(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f));
    return true;
}
'''%(E,E,E)
    open(f,'w',newline='').write(t)
