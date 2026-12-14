#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_QUEST_REMOVE_THING_PASS33
#include "engine/CThingPhysical.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"


#include "engine/CBaseObjectPointer.h"

template<class T> union Image {
    double alignment;
    unsigned char data[sizeof(T)];
    T* value(){return reinterpret_cast<T*>(data);}
};

#ifndef FABLE_TEST_POINTER_OWNERS
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    if (!PData) return 0;
    if (PData->object) return PData->object;
    assert(PData->refcount==2);
    --PData->refcount;
    PData=0;
    return 0;
}
#endif

static void putPointer(void* start,unsigned int offset,const void* value){
    memcpy(static_cast<unsigned char*>(start)+offset,&value,sizeof(value));
}
static CBaseObjectPointer* readNode(const void* start){
    CBaseObjectPointer* data;
    memcpy(&data,static_cast<const unsigned char*>(start)+4,sizeof(data));
    return data;
}
template<class Node>
static void circular(Image<Node>* nodes,int count){
    for(int i=0;i<=count;++i){
        Node* node=nodes[i].value();
        node->_M_next=nodes[i==count?0:i+1].value();
        node->_M_prev=nodes[i==0?count:i-1].value();
    }
}

using NPlayerGui::CDrawQuestInfo;
typedef CDrawQuestInfo Display;
typedef Display::CQuestInfoElement Element;
typedef Display::CQuestInfoElementBar Bar;
typedef std::_List_node<CCountedPointer<Element> > Node;
static Image<Display> owner;
static Image<Bar> items[4];
static int modes[4], calls, removed;
static Display::EElementType FABLE_FASTCALL typeOf(const Element* element,void*) {
    int index=calls++;
    assert(index<4 && items[index].value()==element);
    return modes[index]==0 ? Display::QUEST_INFO_ELEMENT_TIMER : Display::QUEST_INFO_ELEMENT_BAR;
}
void NPlayerGui::CDrawQuestInfo::RemoveElement(long id){
    assert(this==owner.value() && removed==-1);
    removed=id;
}
int main(){
    Image<CThingPhysical> target,other;
    Image<Node> nodes[5];CBaseObjectPointer info[4];
    void* table[4]={0,0,0,reinterpret_cast<void*>(typeOf)};
    int cases=0;
    for(int n=0;n<=4;++n){
        for(int variant=0;variant<1296;++variant){
            circular(nodes,n);
            putPointer(owner.data,0x58,nodes[0].value());
            int code=variant,match=-1;
            for(int i=0;i<n;++i){
                int mode=modes[i]=code%6;code/=6;
                Bar* bar=items[i].value();
                putPointer(bar,0,table);
                bar->ID=117+i;
                bar->ThingValid=mode!=1;
                info[i].refcount=2;
                info[i].object=mode==3 ? 0 : mode==4 ? other.value() : target.value();
                putPointer(&bar->PThing,4,mode==2 ? 0 : info+i);
                nodes[i+1].value()->_M_data.Data=bar;
                if(mode==5 && match<0) match=i;
            }
            calls=0;removed=-1;
            owner.value()->RemoveElementsForThing(*target.value());
            assert(removed==(match<0 ? -1 : 117+match));
            assert(calls==(match<0 ? n : match+1));
            for(int i=0;i<n;++i){
                bool expired=modes[i]==3 && i<calls;
                assert(info[i].refcount==(expired?1:2));
                assert(readNode(&items[i].value()->PThing)==((expired||modes[i]==2)?0:info+i));
            }
            ++cases;
        }
    }
    printf("006473b9_TEST PASS %d first-match and pointer lifetime paths\n",cases);
    return 0;
}
