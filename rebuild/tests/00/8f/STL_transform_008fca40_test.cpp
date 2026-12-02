#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_CALLER_PASS30
#include "engine/CPhysicsMesh.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NCameraModes_CPhysicsForceModelBase.h"

#include <stdio.h>
#include <string.h>
// The two opaque inputs cross the geometric query boundary. The actual row reads
// the CThing physics field at +0x60 and operates on real STLport and mesh objects.
union ThingStorage { double align; unsigned char data[sizeof(CThing)]; };
union PhysicsStorage { double align; unsigned char data[sizeof(CTCPhysicsBase)]; };
union MeshStorage { double align; unsigned char data[sizeof(CPhysicsMesh)]; };
static ThingStorage things[4];
static PhysicsStorage physics[4];
static MeshStorage original[2];
static int query_order[16], queries, failed, mask;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CPhysicsMeshObject::~CPhysicsMeshObject() {}
CPhysicsMeshObject CTCPhysicsBase::GetPhysicsMeshObject() const
{
    int i=0;
    while(i<4 && (const void*)this!=physics[i].data) ++i;
    if(i==4) { ++failed; i=0; }
    query_order[queries++]=i;
    CPhysicsMeshObject result;
    CPhysicsMesh* mesh=(mask&(1<<i)) ? (CPhysicsMesh*)original[i%2].data : 0;
    if(mesh) mesh->AddRef();
    memcpy((unsigned char*)&result+4,&mesh,sizeof(mesh));
    for(int j=0;j<14;++j) {
        const float value=float(i*15+j);
        memcpy((unsigned char*)&result+8+j*4,&value,4);
    }
    return result;
}
namespace std {
template<> _List_base<const CThing*,allocator<const CThing*> >::~_List_base()
{
    clear();
    _M_node.deallocate(_M_node._M_data,1);
}
template<> void _List_base<CPhysicsMeshObject,allocator<CPhysicsMeshObject> >::clear()
{
    _List_node<CPhysicsMeshObject>* node=(_List_node<CPhysicsMeshObject>*)_M_node._M_data->_M_next;
    while (node!=_M_node._M_data) {
        _List_node<CPhysicsMeshObject>* next=(_List_node<CPhysicsMeshObject>*)node->_M_next;
        node->_M_data.~CPhysicsMeshObject();
        _M_node.deallocate(node,1);
        node=next;
    }
    _M_node._M_data->_M_prev=_M_node._M_data->_M_next=_M_node._M_data;
}
}
static long count(int i)
{
    long result;
    memcpy(&result,original[i].data+4,4);
    return result;
}
int main()
{
    typedef std::list<const CThing*> Input;
    typedef std::list<CPhysicsMeshObject> Output;
    long reserved=120;
    for(int j=0;j<2;++j) memcpy(original[j].data+4,&reserved,4);
    for(int j=0;j<4;++j) {
        CTCPhysicsBase* p=(CTCPhysicsBase*)physics[j].data;
        memcpy(things[j].data+0x60,&p,sizeof(p));
    }
    int cases=0;
    for(int n=0;n<=7;++n) for(int start=0;start<4;++start)
    for(mask=0;mask<16;++mask) for(int prefix=0;prefix<=2;++prefix) {
        failed=queries=0;
        {
            Input input;
            Output result;
            CPhysicsMeshObject initial;
            int i;
            for(i=0;i<prefix;++i) result.push_back(initial);
            int refs[2]={0,0};
            for(i=0;i<n;++i) input.push_back((CThing*)things[(i+start)%4].data);
            std::back_insert_iterator<Output> out=std::transform(input.begin(),input.end(),std::back_inserter(result),
                                                                  NCameraModes::CGetMeshObject());
            if(queries!=n || failed || (int)result.size()!=prefix+n) return 1;
            Output::iterator it=result.begin();
            for(i=0;i<prefix;++i) ++it;
            for(i=0;i<n;++i,++it) {
                int id=(i+start)%4;
                CPhysicsMesh* expected=(mask&(1<<id))?(CPhysicsMesh*)original[id%2].data:0;
                CPhysicsMesh* actual;
                memcpy(&actual,(unsigned char*)&*it+4,4);
                if(query_order[i]!=id || actual!=expected) return 2;
                if(expected) ++refs[id%2];
                for(int k=0;k<14;++k) {
                    float f; memcpy(&f,(unsigned char*)&*it+8+4*k,4);
                    if(f!=float(id*15+k)) return 3;
                }
            }
            if(count(0)!=reserved+refs[0] || count(1)!=reserved+refs[1]) return 4;
            *out=initial;
            if((int)result.size()!=prefix+n+1) return 5;
        }
        if(count(0)!=reserved || count(1)!=reserved) return 6;
        ++cases;
    }
    printf("008fca40_TEST PASS %d cases\n",cases);
    return 0;
}
