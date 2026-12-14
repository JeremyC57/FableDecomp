#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_MESH_OBJECT_POSITION_CTOR_PASS31
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_SETPOSITIONMATRIX
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"
#include <cassert>
#include <cstdio>
#include <new>
static unsigned constructors,destructors,matrices;
static const C3DVector* expectedPosition;
static const CRightHandedSet* expectedAxes;
static float expectedScale;
inline CBaseClass::CBaseClass(){++constructors;}
inline CBaseClass::~CBaseClass(){++destructors;}
inline CPhysicsMeshObject::~CPhysicsMeshObject(){}
inline void CPhysicsMeshObject::SetPositionMatrix(const C3DVector& pos,const CRightHandedSet& orientation,float scale){
    assert(&pos==expectedPosition && &orientation==expectedAxes && scale==expectedScale);++matrices;
    reinterpret_cast<float*>(this)[14]=scale;
}
int main(){
    unsigned long axesWords[6]={0};const CRightHandedSet& axes=*reinterpret_cast<const CRightHandedSet*>(axesWords);
    expectedAxes=&axes;
    { CBaseClass item; }
    constructors=destructors=0;
    unsigned i;
    for(i=0;i<8192;++i){
        unsigned long mesh[48]={0},source[1]={0},obj[16]={0};mesh[1]=4+i%7;
        const bool present=(i&3)!=0;if(present)source[0]=reinterpret_cast<unsigned long>(mesh);
        C3DVector position(float(i),-float(i%9),float(i%17));expectedPosition=&position;expectedScale=float(int(i%23)-11)/4.0f;
        const CIVCountedPointer<const CPhysicsMesh>& handle=*reinterpret_cast<const CIVCountedPointer<const CPhysicsMesh>*>(source);
        CPhysicsMeshObject* result=new(obj) CPhysicsMeshObject(handle,position,axes,expectedScale);
        assert(result==reinterpret_cast<CPhysicsMeshObject*>(obj) && obj[0] && obj[1]==source[0]);
        assert(mesh[1]==4+i%7+unsigned(present) && reinterpret_cast<float*>(obj)[14]==expectedScale);
        assert(matrices==i*2+1);
        result->SetPositionMatrix(position,axes,expectedScale);
        result->CPhysicsMeshObject::~CPhysicsMeshObject();
        assert(mesh[1]==4+i%7 && constructors==i+1 && destructors==constructors);
    }
    printf("00a12cc0_TEST PASS %u mesh constructions, scalar lifetimes and matrix arguments\n",i);
}
