from v5 import *
LOD='''FABLE_FORCEINLINE unsigned long FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetAppropriateLOD(const C3DMeshInfo* mesh_info, float distance, float radius, float tolerance)
{
    float nearest = distance - radius > DELTA_NOTIONAL_ZERO ? distance - radius : DELTA_NOTIONAL_ZERO;
    float screen_error = nearest / (CEnginePrimitiveRenderUtil::GetLODVirtualScreenSizeFOVAdjusted() * radius);
    float lod_error = screen_error * tolerance;
    unsigned long lod;
    for (lod = 0; mesh_info->HasLOD(lod + 1); ++lod) {
        if (mesh_info->GetLODError(lod + 1) > lod_error)
            return lod;
    }
    return lod;
}
'''
def lod(t,x=LOD):
    a=t.index('FABLE_FORCEINLINE unsigned long FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetAppropriateLOD('); b=t.index('\n}\n',a)+3; return t[:a]+x+t[b:]
if __name__=='__main__': print('lod',unit('m',mag(lod(H),None)))
