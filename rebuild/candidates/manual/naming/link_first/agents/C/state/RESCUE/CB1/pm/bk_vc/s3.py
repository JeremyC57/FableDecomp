from sw import *
B=open(D+'src/00ac8c80.cpp').read(); vs=[('base',B)]
P='FABLE_RETAIL_C3DVECTOR_'; O='#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF\n'; assert O in B
GF='''C3DVector COptimisedPrimitive::GetFaceNormal(const COptimisedFace& face) const
{
    const COptimisedVertex& vertex0 = Vertices[face.VertexIndices[0]];
    const COptimisedVertex& vertex1 = Vertices[face.VertexIndices[1]];
    const COptimisedVertex& vertex2 = Vertices[face.VertexIndices[2]];
    C3DVector normal = (vertex2.Position - vertex0.Position) ^ (vertex1.Position - vertex0.Position);
    if (normal.IsNonZero())
        normal.Normalise();
    return normal;
}
'''
A='C3DVector COptimisedPrimitive::MakeOrthogonal'
def G(s): return s.replace(A,GF+A,1).replace(O,O+''.join('#define '+P+x+'\n' for x in('SUBTRACT_NAMED_RESULT','CROSS_XZ_GROUP')))
vs.append(('facebody',G(B)))
for b,pre in((B,''),(G(B),'G_')):
  for m in ['MAGNITUDE_X_THEN_YZ','MAGNITUDE_SQUARED_LOCAL','MAGNITUDE_NAMED_SQUARED','MAGNITUDE_XY_THEN_Z','']:
    vs.append((pre+'m_'+m,b.replace(O,('#define %s%s\n'%(P,m) if m else '')+'inline float FABLE_FASTCALL GFRoot(float n){return sqrt(n);}\n' if 0 else ('#define %s%s\n'%(P,m) if m else ''))))
  for m in ['ORIGINAL_COPY_FORMAL','ORIGINAL_COMPONENT_CTOR','LIBPK_IMPLICIT_COPY_PASS23','INITIALISE_SCALE','SCALE_NAMED_RESULT','ADD_NAMED_RESULT','SUBTRACT_NAMED_RESULT','ACCURATE_MAGNITUDE']:
    vs.append((pre+m,b.replace(O,O+'#define %s%s\n'%(P,m))))
sweep(vs)
