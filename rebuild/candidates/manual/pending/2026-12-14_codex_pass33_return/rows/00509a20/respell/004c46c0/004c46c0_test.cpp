#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_containers.h"
#include <assert.h>
#include <stdio.h>
int main(){
 for(unsigned j=0;j<8192;++j){
    typedef NGraphicAppearance::CMeshInfo Item;std::vector<Item> v;unsigned count=j%7;
    unsigned first=count+(j/17)%7;v.reserve(first);
    for(unsigned i=0;i<count;++i) {
        Item entry;entry.Index=int(j)-int(i)*7;entry.SizeX=float(i)+0.5f;entry.PrimaryMesh=i%2;
        Item** range=reinterpret_cast<Item**>(&v);new(range[1]++) Item(entry);
    }
    Item* old=v.begin();unsigned next=(j/19)%19;v.reserve(next);
    assert(v.size()==count && unsigned(reinterpret_cast<Item**>(&v)[2]-v.begin())==(first<next?next:first));
    if(first>=next)assert(v.begin()==old);
    for(unsigned i=0;i<count;++i)assert(v[i].Index==int(j)-int(i)*7 && v[i].SizeX==float(i)+0.5f && v[i].PrimaryMesh==i%2);
 }
 puts("004c46c0_TEST PASS 8192 empty, retained and growing typed mesh-info buffers");
}
