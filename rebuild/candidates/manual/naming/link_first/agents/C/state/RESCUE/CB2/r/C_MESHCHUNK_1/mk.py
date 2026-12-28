# mk.py : the three files and the thin rows of C_MESHCHUNK_1
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MESHCHUNK_1/'
P={'sub':('00aba980','C3DMeshFileSubMeshChunk_FindFirstPrimitive_00aba980','00/ab'),'mat':('00ac0ce0','C3DMeshFileMaterialChunk_FindFirstMap_00ac0ce0','00/ac'),'ani':('00a99110','C3DAnimFileRootChunk_FindFirstObject_00a99110','00/a9')}
D=lambda s:''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
CP='CCountedPointer<%s>'
def first(cls,fn,T,cv=1,c='const '):
    R=CP%(c+T); return '%s %s::%s()%s\n{\n    %s chunk;\n    chunk.SetStaticCast(FindFirstSubChunkOfType(%s::GetStaticChunkType()));\n    return chunk;\n}\n'%(R,cls,fn,' const' if cv else '',R,T)
def nxt(cls,fn,T,cv=1,c='const '):
    R=CP%(c+T); return '%s %s::%s(const %s& previous)%s\n{\n    %s chunk;\n    chunk.SetStaticCast(FindNextSubChunkOfType(previous));\n    return chunk;\n}\n'%(R,cls,fn,CP%('const '+T),' const' if cv else '',R)
SM,PR,MA='C3DMeshFileSubMeshChunk','C3DMeshFilePrimitiveChunk','C3DMeshFileMaterialChunk'
sub=D('DEF_CLASS_BASE CCHARSTRING STLP_VECTOR CCHUNKEDFILECHUNK CCHUNKEDFILESUPERCHUNK CCHUNKEDFILESUPERCHUNK_FINDNEXT_CONST C3DPRIMITIVE2_LOADER C3DMESHFILESUBMESHCHUNK C3DMESHFILESUBMESHCHUNK_COUNTS PHYSICS_MESH_READER_PASS30 C3DMESHFILEPRIMITIVECHUNK C3DMESHFILEPRIMITIVECHUNK_STATICCHUNKTYPE C3DMESHFILEVERTICESCHUNK C3DMESHFILEVERTICESCHUNK_STATICCHUNKTYPE C3DMESHFILETRIANGLESCHUNK C3DMESHFILETRIANGLESCHUNK_ACCESSORS')+'''#include "engine/C3DMeshFileSubMeshChunk.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileVerticesChunk.h"
#include "engine/C3DMeshFileTrianglesChunk.h"

'''+'\n'.join([first(SM,'FindFirstPrimitive',PR),nxt(SM,'FindNextPrimitive',PR),'''unsigned long C3DMeshFileSubMeshChunk::CountVertices() const
{
    unsigned long count = 0;
    for (CCountedPointer<const C3DMeshFilePrimitiveChunk> primitive = FindFirstPrimitive(); primitive.Data; primitive = FindNextPrimitive(primitive))
        count += primitive->PeekVertices()->GetCount();
    return count;
}
''','''unsigned long C3DMeshFileSubMeshChunk::CountTriangles() const
{
    unsigned long count = 0;
    CCountedPointer<const C3DMeshFilePrimitiveChunk> primitive = FindFirstPrimitive();
    while (primitive.Data) {
        CCountedPointer<const C3DMeshFileTrianglesChunk> triangles = primitive->FindFirstTriangles();
        while (triangles.Data) {
            count += triangles->GetCount();
            triangles = primitive->FindNextTriangles(triangles);
        }
        primitive = FindNextPrimitive(primitive);
    }
    return count;
}
''',first(PR,'PeekVertices','C3DMeshFileVerticesChunk'),first(PR,'FindFirstTriangles','C3DMeshFileTrianglesChunk'),nxt(PR,'FindNextTriangles','C3DMeshFileTrianglesChunk'),'''unsigned long C3DMeshFileVerticesChunk::GetCount() const
{
    return VertexList.size();
}
''','''unsigned long C3DMeshFileTrianglesChunk::GetCount() const
{
    return TriangleList.size();
}
'''])
def gm(c,cv):
    R=CP%(c+'C3DMeshFileMapChunk'); return '''%s C3DMeshFileMaterialChunk::GetMap(EMaterialMapType type)%s
{
    %s map = FindFirstMap();
    while (map.Data && map->GetType() != type)
        map = FindNextMap(map);
    if (map.Data)
        return map;
    return %s();
}
'''%(R,cv,R,R)
M='C3DMeshFileMapChunk'
mat=D('CCHARSTRING CCHUNKEDFILECHUNK CCHUNKEDFILESUPERCHUNK CCHUNKEDFILESUPERCHUNK_FINDNEXT_CONST CCHUNKEDFILESUPERCHUNK_FINDNEXTSUBCHUNKOFTYPE C3DMESHFILEMATERIALCHUNK C3DMESHFILEMATERIALCHUNK_METHODS C3DMESHFILEMATERIALCHUNK_GETMAP C3DMESHFILEMATERIALCHUNK_FINDMAP C3DMESHFILEMAPCHUNK_METHODS C3DMESHFILEMAPCHUNK_STATICCHUNKTYPE')+'''#include "engine/C3DMeshFileMapChunk.h"
#include "engine/C3DMeshFileMaterialChunk.h"

'''+'\n'.join([gm('',''),gm('const ',' const'),first(MA,'FindFirstMap',M,0,''),nxt(MA,'FindNextMap',M,0,''),first(MA,'FindFirstMap',M),nxt(MA,'FindNextMap',M)])
ani=D('CCHARSTRING STLP_VECTOR CCHUNKEDFILECHUNK CCHUNKEDFILESUPERCHUNK C3DANIMFILEROOTCHUNK_DURATION C3DANIMFILEOBJECTCHUNK_FINDFIRST C3DANIMFILESEQUENCECHUNK_ADDMATRIX C3DANIMFILESEQUENCECHUNK_GETTERS')+'''#include "engine/C3DAnimFileObjectChunk.h"
#include "engine/C3DAnimFileRootChunk.h"
#include "engine/C3DAnimFileSequenceChunk.h"

float C3DAnimFileRootChunk::GetNonLoopingDuration() const
{
    CCountedPointer<const C3DAnimFileObjectChunk> object = FindFirstObject();
    CCountedPointer<const C3DAnimFileSequenceChunk> sequence = object->FindFirstSequence();
    float duration = ((float)sequence->GetMatrixCount() - 1.0f) / sequence->GetSamplesPerSecond();
    return duration;
}

'''+first('C3DAnimFileRootChunk','FindFirstObject','C3DAnimFileObjectChunk')
import subprocess,re
W='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/'
src={'sub':sub,'mat':mat,'ani':ani}
if __import__('os').path.exists(K+'heads.py'): exec(open(K+'heads.py').read())
for a in open(K+'in.txt').read().split():
    g='sub' if a[:4]=='00ab' else 'mat' if a[:4]=='00ac' else 'ani'; h,n,d=P[g]
    f=subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout if 'fl' not in globals() else fl; fl=f
    p=[x for x in f.split('\n') if x.endswith('_%s.cpp'%a)][0]; t=open(W+p,encoding='latin-1').read()
    head=globals().get('HD',{}).get(a) or ''.join(l+'\n' for l in t.split('\n')[:40] if l.startswith('//'))
    open(K+'e/%s.cpp'%a,'w',encoding='latin-1').write(head+(src[g] if a==h else '#include "../src/compiled/%s/%s.cpp"\n'%(d,n)))
