#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C3DMESHOBJECT_RENDER_CONSTRUCTOR_PASS33
#define FABLE_RETAIL_C3DMESHOBJECT_SETPOSITIONMATRIX_PASS32
#define FABLE_RETAIL_C3D_MESH_OBJECT_SET_MESH_PASS33
#include "engine/CRightHandedSet.h"
#include "engine/C3DMeshObject.h"
#include <assert.h>
#include <stdio.h>

static C3DVector pos;
static CRightHandedSet axes;
static unsigned mesh, stats, stage, deletes, id;
static float scale;
static CCPPointerInfo* count;

static void __fastcall release(void* value)
{
    assert(value==&stats && stage==2);
    ++deletes;
}

inline void C3DMeshObject::SetMesh(const C3DMeshInfo* info)
{
    assert(stage==0 && Mesh.Data==0 && Mesh.Info==0 && !InversePositionMatrixSetup);
    assert(info==((id&1)?(const C3DMeshInfo*)&mesh:0) && Scale==scale);
    MeshInfo=info;
    if (info) {
        Mesh.Data=(const C3DMeshStats*)&stats;
        Mesh.Info=count=new CCPPointerInfo((id&2)?2:1,release,&stats);
    }
    stage=1;
}

inline void C3DMeshObject::SetPositionMatrix(const C3DVector& p,const CRightHandedSet& r,float s)
{
    assert(stage==1 && &p==&pos && &r==&axes && s==scale);
    stage=2;
}

int main()
{
    for(id=0;id<8192;++id) {
        scale=((int)id-1800)/8.0f;
        stage=deletes=0;
        const C3DMeshInfo* info=(id&1)?(const C3DMeshInfo*)&mesh:0;
        CBaseClass* object=new C3DMeshObject(info,pos,axes,scale);
        assert(stage==2);
        if (!info) {
            stage=0;
            C3DMeshObject* view=static_cast<C3DMeshObject*>(object);
            view->SetMesh(info);
            view->SetPositionMatrix(pos,axes,scale);
            assert(stage==2);
        }
        delete object;
        assert(deletes==((id&3)==1?1u:0u));
        if ((id&3)==3) {
            assert(count->RefCount==1);
            delete count;
        }
    }
    puts("00a36e70_TEST PASS 8192 mesh constructors, argument checks and virtual counted releases");
}
