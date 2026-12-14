#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>

enum EMiniGameType { None=0, Oracle=7 };
static unsigned reads,removed,added;
static long ids[20],addedValue,newId;
static EMiniGameType addedType;

namespace NPlayerGui {
class CDrawQuestInfo {
public:
    enum EElementType { Counter=3, Mini=6 };
    class CQuestInfoElement {
    public:
        virtual void DrawAt() { assert(false); }
        virtual bool Update() { assert(false);return false; }
        virtual void Clear() { assert(false); }
        virtual EElementType GetType()const { ++reads;return kind; }
        long id;
        EElementType kind;
        unsigned payload[10];
        long* start;
        long* finish;
        long* limit;
    };
    struct Node {
        Node* next;
        Node* prev;
        CQuestInfoElement* element;
        void* info;
    };
    unsigned pad[15];
    long current;
    unsigned tail[6];
    Node* elements;
    void DisplayMiniGameInfo(bool,EMiniGameType,long);
    void RemoveElement(long id) {
        assert(!added && removed<20 && current>0);
        ids[removed++]=id;
    }
    long AddMiniGameBar(EMiniGameType type,long value) {
        assert(!added && current<=0);
        ++added;addedType=type;addedValue=value;
        return newId;
    }
};
}
typedef NPlayerGui::CDrawQuestInfo Quest;
int main(){
    assert(&Quest::RemoveElement && &Quest::AddMiniGameBar);
    assert(sizeof(Quest)==92 && sizeof(Quest::CQuestInfoElement)==64);
    Quest q;
    Quest::CQuestInfoElement elements[4];
    Quest::Node nodes[5];
    long payload[4][4],expected[20];
    for(long i=0;i<16384;++i){
        memset(&q,0,sizeof q);
        reads=removed=added=0;
        unsigned hits=0,count=0;
        bool show=(i&1)!=0;
        EMiniGameType type=(EMiniGameType)((i>>6)&7);
        long value=(8192-i)*237L;
        newId=(i%23)-3;
        long old=i&2?i+1:(i&4?0:-i-1);
        q.current=old;
        unsigned n=(i>>3)%5;
        for(unsigned j=0;j<=n;++j){
            nodes[j].next=&nodes[(j+1)%(n+1)];
            nodes[j].prev=&nodes[(j+n)%(n+1)];
            nodes[j].info=0;nodes[j].element=0;
            if(!j)continue;
            unsigned k=j-1;
            Quest::CQuestInfoElement& e=elements[k];
            nodes[j].element=&e;
            e.id=i&(1<<(k+5))?old:old+1;
            e.kind=i&(1<<(k+9))?Quest::Mini:Quest::Counter;
            unsigned len=(i+2*j)%5;
            e.start=payload[k];e.finish=e.start+len;e.limit=e.start+4;
            for(unsigned m=0;m<len;++m)payload[k][m]=value+(j*8+m);
            if(old>0 && e.id==old){
                ++hits;
                if(e.kind==Quest::Mini)
                    for(unsigned m=0;m<len;++m)expected[count++]=payload[k][m];
            }
        }
        if(old>0)expected[count++]=old;
        q.elements=nodes;
        q.DisplayMiniGameInfo(show,type,value);
        assert(q.elements==nodes && reads==hits && removed==count);
        assert(!memcmp(ids,expected,count*sizeof(long)));
        assert(added==unsigned(show) && (!show || (addedType==type && addedValue==value)));
        assert(q.current==(show?newId:(old>0?0:old)));
    }
    puts("00654593_TEST PASS 16384");
    return 0;
}
