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
class CThingFilter_HasTC {public:bool operator()(const CThing&)const;};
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
bool CThing::IsIncludedInThingScans()const {return visible(flags);}
inline bool CThingFilter_HasDefName::operator()(const CThing& t)const {++firstCalls;return pass1[t.index];}
inline bool CThingFilter_HasScriptData::operator()(const CThing& t)const {++secondCalls;return pass2[t.index];}
static unsigned char manager[32],classinfo[256][20];
static void initSearch(){
void* p=manager;memcpy(search.words+8,&p,4);p=classinfo;memcpy(manager+4,&p,4);
p=&root;memcpy(classinfo[11],&p,4);
}
// Check that the linked fixture interfaces have members of the expected C++ types.
template<class Method> static bool HasFixtureMember(Method value) { return value != 0; }
int main() {
#ifdef FABLE_TEST_LINK_SUBJECT
    if (!(HasFixtureMember(&CThingFilter_HasDefName::operator()) && HasFixtureMember(&CThingFilter_HasScriptData::operator()))) return 1;
#endif

    initSearch();unsigned expectedTotal=0;
    CThingFilter_HasDefName f; CThingFilter_HasScriptData g;CFilter_Bind2<CThingFilter_HasDefName,CThingFilter_HasScriptData> filter;filter.first=&f;filter.second=&g;
    for(unsigned seed=0;seed<8192;++seed) {
        unsigned count=seed%14,state=seed*613+3;root.next=count?nodes:&root;root.previous=count?nodes+count-1:&root;
        unsigned want=0,expectFirst=0,expectSecond=0;CThingMarker* expected[13];
        for(unsigned j=0;j<count;++j){
            state=state*1664525u+1013904223u;things[j].index=j;things[j].flags=(unsigned char)(state>>8);
            pass1[j]=(state%3)!=0;pass2[j]=((state>>3)%3)!=0;
            nodes[j].previous=j?nodes+j-1:&root;nodes[j].next=j+1<count?nodes+j+1:&root;nodes[j].thing=things+j;
            if(!visible(things[j].flags)||want!=0)continue;
            ++expectFirst;if(!pass1[j])continue;++expectSecond;
            if(pass2[j])expected[want++]=things+j;
        }
        firstCalls=secondCalls=0;
CThingMarker* out=things+12;bool got=search.GetPFirstLeafThing(filter,&out);
        assert(got==(want!=0)&&out==(want?expected[0]:things+12));
        assert(firstCalls==expectFirst&&secondCalls==expectSecond);expectedTotal+=want;
    }
    assert(expectedTotal);
    printf("8192 tested marker lists, %u accepted markers\n005800d6_TEST PASS\n",expectedTotal);return 0;
}
