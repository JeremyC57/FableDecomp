#define FABLE_TEST_LINK_SUBJECT
// Leaf: ?GetAllDummyObjectNames@CTCGraphicAppearance@NGraphicAppearance@@QBEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECTNAMES
#define FABLE_RETAIL_C3DMESHOBJECT_GETNAMES
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPER_BODY
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DMESHOBJECT_INLINE
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"

#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/C3DMeshObject.h"
#include "fable_string.h"
#include <assert.h>
#include <stdio.h>

using namespace NGraphicAppearance;
struct Subject : NGraphicAppearance::CTCGraphicAppearance { using NGraphicAppearance::CTCGraphicAppearance::GetMeshObject; };
static unsigned appearance[128],head[3],node[3],component[1],vt[3];
static unsigned indices[4],meshCount,created,consumed;
static const void* namesArg;
struct BoundComponent {
 virtual void meshes(void* out)const{
    assert(this==reinterpret_cast<const BoundComponent*>(component));unsigned** range=(unsigned**)out;
    assert(range[0]==range[1] && range[2]-range[0]>=12);
    for(unsigned i=0;i<meshCount;++i){range[1][0]=indices[i];range[1][1]=0x3f800000;range[1][2]=0;range[1]+=3;}
 }
};
inline void NGraphicAppearance::CTCGraphicAppearance::GetMeshObject(const CMeshInfo& info,float scale,C3DMeshObject& object)const{
    assert(this==reinterpret_cast<const NGraphicAppearance::CTCGraphicAppearance*>(appearance) && scale==1.0f);assert(info.Index!=0);
    ((unsigned*)&object)[1]=info.Index;++created;
}
inline void C3DMeshObject::GetAllDummyObjectNames(std::vector<CCharString>& names)const{
    assert(&names==namesArg && ((const unsigned*)this)[1]!=0 && ++consumed==created);
}
int main(){
 BoundComponent fixture;component[0]=(unsigned)vt;vt[2]=(*reinterpret_cast<unsigned**>(&fixture))[0];appearance[0x3c/4]=(unsigned)head;
 head[0]=head[1]=(unsigned)node;node[0]=node[1]=(unsigned)head;node[2]=(unsigned)component;
 Subject* subject=reinterpret_cast<Subject*>(appearance);unsigned vectorWords[3]={0};std::vector<CCharString>& names=*reinterpret_cast<std::vector<CCharString>*>(vectorWords);namesArg=&names;
 unsigned object[32]={0};CMeshInfo sanity;sanity.Index=9;subject->GetMeshObject(sanity,1.0f,*reinterpret_cast<C3DMeshObject*>(object));
 reinterpret_cast<C3DMeshObject*>(object)->GetAllDummyObjectNames(names);
 for(unsigned j=0;j<8192;++j){
    meshCount=j%5;created=consumed=0;unsigned expected=0;
    for(unsigned i=0;i<meshCount;++i){indices[i]=((j>>i)&1)?i+1:0;expected+=indices[i]!=0;}
    subject->GetAllDummyObjectNames(names);assert(created==expected && consumed==expected);
 }
 puts("004bdb40_TEST PASS 8192 empty and mixed component mesh lists with native enumeration");
}
