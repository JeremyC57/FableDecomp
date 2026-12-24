import glob,os
N=dict(l.strip().split('=',1) for l in open(os.environ['L']+'/ip2_ren.txt') if '=' in l)
P='CEngineInternalPrimitive'
MAT='''#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX_CALCULATE_MATRIX_PASS32
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_PREMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_POSTMULTIPLY
'''
def w(a,cls,desc,slot,table,sw,body,inc=None,extra='',pre='',more=''):
    c=P+cls; s='VT_CENGINEINTERNALPRIMITIVE'+cls.upper()
    t='// %s::%s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s.\n// Identity: slot %d of %s\'s vftable %s%s; the spelling is in Ego_r.pdb and FableWin.pdb.\n%s'%(c,desc,N[a],a.upper(),slot,c,table,', inherited by its derived classes\' tables' if sw=='i' else ' and of no other table',extra)
    t+='#define FABLE_RETAIL_%s\n%s#include "engine/%s.h"\n%s%s'%(s,pre,c,more,body.replace('@C',c))
    open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],'w',newline='').write(t)
w('00b9d060','2DStaticMesh','IsInsideFrustum(const CEngineCamera&, bool) -- a 2D mesh is never culled: always true',20,'0x012A42E4','','''bool @C::IsInsideFrustum(const CEngineCamera&, bool)
{
    return true;
}
''')
w('00b9d090','2DStaticMesh','SetObjectTransform(const CMatrix3x4&) -- copies the matrix into ObjectTransform; always true',22,'0x012A42E4','','''bool @C::SetObjectTransform(const CMatrix3x4& transform)
{
    ObjectTransform = transform;
    return true;
}
''')
for a,m,sl,d in (('00b9d0b0','GetTransformFrameStart',30,'start'),('00b9d0d0','GetTransformFrameEnd',31,'end')):
    w(a,'2DStaticMesh','%s(CMatrix3x4&) const -- the transform at the frame\'s %s is ObjectTransform itself; always true'%(m,d),sl,'0x012A42E4','','''bool @C::%s(CMatrix3x4& transform) const
{
    transform = ObjectTransform;
    return true;
}
'''%m)
w('00b9d0f0','StaticMeshFromFile','Update(const CEnginePrimitive&, unsigned long flags) -- only stores the flags',5,'0x012A4374','','''void @C::Update(const CEnginePrimitive&, unsigned long flags)
{
    EnginePrimitiveFlags = flags;
}
''')
w('00b9e290','2DStaticMesh','GetBoundingBoxTransform(CMatrix3x4& transform) -- the mesh\'s object-space bounding box as a matrix, post-multiplied by the object transform; always true',16,'0x012A42E4','','''bool @C::GetBoundingBoxTransform(CMatrix3x4& transform)
{
    MeshInfo->GetBoundingBox().CalculateMatrix(transform);
    transform.PostMultiply(ObjectTransform);
    return true;
}
''',extra='''// Callees: C3DBoundingBox::CalculateMatrix(CMatrix3x4&) const @ 0x00ADEBC0 (on a 24-byte copy of the box).
// Shape: byte twin of CEngineInternalPrimitiveStaticMesh::GetBoundingBoxTransform 0x00B9D980; the box is returned by value (the frame copy),
//   PostMultiply copies the left operand (`rep movsd`) and writes the twelve sums through SetMultiply.
''',pre=MAT,more='#include "engine/C3DMeshInfo.h"\n')
w('00baa410','RepeatedZSprite','GetBoundingBoxTransform(CMatrix3x4& transform) -- the group\'s own bounding box as a matrix; always true',16,'0x012A524C','','''bool @C::GetBoundingBoxTransform(CMatrix3x4& transform)
{
    BoundingBox.CalculateMatrix(transform);
    return true;
}
''',pre='#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE\n#define FABLE_RETAIL_C3DBOUNDINGBOX_CALCULATE_MATRIX_PASS32\n')
w('00bacba0','OcclusionGroup','GetBoundingBoxWorldSpace(C3DBoundingBox& box) -- the bounding box of the group\'s grid cell',17,'0x012A5364','','''bool @C::GetBoundingBoxWorldSpace(C3DBoundingBox& box)
{
    return Grid->GetCellBoundingBox(box, GridX, GridY);
}
''',more='''class CEngineSceneGrid {
public:
    bool GetCellBoundingBox(C3DBoundingBox& bbox, unsigned long x, unsigned long y);   // 0x00B92D10
};
''')
w('00bc5fb0','Group','GetAsOcclusionPrimitive() -- a group is itself an occlusion primitive',27,'0x012A66E4','','''CEngineInternalPrimitiveOcclusionBase* @C::GetAsOcclusionPrimitive()
{
    return this;
}
''')
w('00bcea10','AnimatedMesh','GetTransformFrameEnd(CMatrix3x4&) const -- the object matrix from the end position and orientation; always true',31,'0x012A79B4','i','''bool @C::GetTransformFrameEnd(CMatrix3x4& transform) const
{
    CalcObjectMatrix(transform, WorldPos.EndPosition, Orientation.EndOrientation, Scale);
    return true;
}
''',extra='// Callee: the static CEngineInternalPrimitiveMeshBase::CalcObjectMatrix @ 0x00BEBAA0.\n',pre='''#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_WORLDPOS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_CALCOBJECTMATRIX
''')
w('00bcea30','2DAnimatedMesh','GetRenderLayerMask() const -- the 2D render layer bit',35,'0x012A7A44','i','''unsigned long @C::GetRenderLayerMask() const
{
    return 0x80000000;
}
''')
w('00bcea40','2DAnimatedMesh','IsInsideFrustum(const CEngineCamera&, bool) -- a 2D mesh is never culled: always true',20,'0x012A7A44','i','''bool @C::IsInsideFrustum(const CEngineCamera&, bool)
{
    return true;
}
''')
w('00bcea50','AnimatedMeshFromFile','Update(const CEnginePrimitive&, unsigned long) -- does nothing',5,'0x012A7C04','','''void @C::Update(const CEnginePrimitive&, unsigned long)
{
}
''')
