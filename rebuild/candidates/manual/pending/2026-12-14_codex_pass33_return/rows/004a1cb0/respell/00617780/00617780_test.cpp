#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
namespace std { template<class T> class allocator {}; template<class T,class A=allocator<T> > class list {public:void* head;}; }
class CClass {};
class CThing : public CClass {public:unsigned char beforeFlags[0x91];unsigned char flags;unsigned index;bool IsIncludedInThingScans()const;};
class CThingMarker : public CThing {};
class CThingFilter_HasDefName {public:bool operator()(const CThing&)const;};
class CThingFilter_HasScriptData {public:bool operator()(const CThing&)const;};
class CThingFilter_HasTC {public:unsigned type;bool operator()(const CThing&)const;};
class CThingFilter_InMap {public:bool operator()(const CThing&)const;};
template<class A,class B> class CFilter_Bind2 {public:const A* first;const B* second;};
class CThingSearchTools {
protected:const std::list<CClass*>& PeekTypeList(long)const;
public:char words[24];
    template<class F,class T> bool GetPFirstLeafThing(const F&,T**)const;
    template<class T,class L,class F> void GetAllLeafThings(const F&,L&)const;
};
struct Node {Node *next,*previous;CThingMarker* thing;};
static Node root,nodes[13];static CThingMarker things[13];static CThingSearchTools search;
static bool pass1[13],pass2[13];static unsigned firstCalls,secondCalls;
static bool visible(unsigned char f){return (f&0x0c)==0x0c&&(f&0x21)==0;}
inline bool CThingFilter_InMap::operator()(const CThing& t)const {++secondCalls;return pass2[t.index];}
static unsigned char manager[32],classinfo[256][20];
static void initSearch(){
void* p=manager;memcpy(search.words+8,&p,4);p=classinfo;memcpy(manager+4,&p,4);
p=&root;memcpy(classinfo[11],&p,4);
}
// Check that the linked fixture interfaces have members of the expected C++ types.
template<class Method> static bool HasFixtureMember(Method value) { return value != 0; }
int main() {
#ifdef FABLE_TEST_LINK_SUBJECT
    if (!(HasFixtureMember(&CThingFilter_InMap::operator()))) return 1;
#endif

    initSearch();unsigned expectedTotal=0;
    CThingFilter_HasTC f; CThingFilter_InMap g;CFilter_Bind2<CThingFilter_HasTC,CThingFilter_InMap> filter;filter.first=&f;filter.second=&g;
    for(unsigned seed=0;seed<8192;++seed) {
        f.type=seed%274;
        unsigned count=seed%14,state=seed*613+3;root.next=count?nodes:&root;root.previous=count?nodes+count-1:&root;
        unsigned want=0,expectFirst=0,expectSecond=0;CThingMarker* expected[13];
        for(unsigned j=0;j<count;++j){
            state=state*1664525u+1013904223u;things[j].index=j;things[j].flags=(unsigned char)(state>>8);
            pass1[j]=(state%3)!=0;
            memset(things[j].beforeFlags+0x20,0,36);
            if(pass1[j])things[j].beforeFlags[0x20+f.type/8]|=(1u<<(f.type%8));pass2[j]=((state>>3)%3)!=0;
            nodes[j].previous=j?nodes+j-1:&root;nodes[j].next=j+1<count?nodes+j+1:&root;nodes[j].thing=things+j;
            if(!visible(things[j].flags)||false)continue;
            ++expectFirst;if(!pass1[j])continue;++expectSecond;
            if(pass2[j])expected[want++]=things+j;
        }
        firstCalls=secondCalls=0;
Node end={0},existing={0};end.next=end.previous=&end;
        std::list<const CThingMarker*> out;out.head=&end;
        const bool seeded=(seed&1)!=0;if(seeded){existing.next=existing.previous=&end;existing.thing=things+12;end.next=end.previous=&existing;}
        search.GetAllLeafThings<CThingMarker>(filter,out);
        Node* it=end.next;if(seeded){assert(it==&existing);it=it->next;}
        for(unsigned j=0;j<want;++j){assert(it!=&end&&it->thing==expected[j]&&it->previous->next==it);Node* done=it;it=it->next;if(done!=end.previous)assert(it->previous==done);}
        assert(it==&end&&end.previous->next==&end);
        it=seeded?existing.next:end.next;while(it!=&end){Node* next=it->next;free(it);it=next;}
        assert(secondCalls==expectSecond);expectedTotal+=want;
    }
    assert(expectedTotal);
    printf("8192 tested marker lists, %u accepted markers\n00617780_TEST PASS\n",expectedTotal);return 0;
}
