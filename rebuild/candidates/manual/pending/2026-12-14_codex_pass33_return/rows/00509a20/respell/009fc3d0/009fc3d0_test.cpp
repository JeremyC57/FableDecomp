#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
class CResource;
class CResourceBank {public: void AddToLoadingQueue(CResource&);};
int main()
{
    for (unsigned run=0;run<8192;++run) {
        unsigned storage[31], previous[7], nodes[5][7];
        memset(storage,0,sizeof(storage));
        memset(previous,0,sizeof(previous));
        memset(nodes,0,sizeof(nodes));
        unsigned* list=storage+0x40/4;
        unsigned* head=list+1;
        unsigned* tail=(run&1)?previous:head;
        list[8]=run&1;
        head[3]=(unsigned)tail;
        head[4]=(unsigned)tail;
        if(tail!=head) tail[3]=tail[4]=(unsigned)head;
        list[11]=run*233;
        list[9]=run+5;
        const unsigned count=run%5+1;
        unsigned bytes=run+5;
        for (unsigned k=0;k<count;++k) {
            unsigned* node=nodes[k];
            node[5]=(run+k)*71;
            ((CResourceBank*)storage)->AddToLoadingQueue(*(CResource*)node);
            bytes+=node[5];
            assert(node[2]==(unsigned)list && node[6]==run*233);
            assert(node[3]==(unsigned)tail && node[4]==(unsigned)head && tail[4]==(unsigned)node);
            assert(head[3]==(unsigned)node && list[8]==(run&1)+k+1 && list[9]==bytes);
            tail=node;
        }
        assert(storage[8+1]==0);
    }
    puts("009fc3d0_TEST PASS 8192 empty/populated resource queues with one to five entries");
}
