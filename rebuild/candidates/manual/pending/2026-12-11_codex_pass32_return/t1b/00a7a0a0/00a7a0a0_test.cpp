// Both modes run the original C++ implementation. The linked fixture excludes
// the source and obtains SetUpRegions and all list code from the graded object.
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00a7a0a0.cpp"
#endif
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {
struct Links { Links* next; Links* prev; };
struct RawRegion { unsigned long id; Links* connections; long search; };
struct RegionEntry { Links links; RawRegion data; };
struct Entry { Links links; void* node; };
struct StubNode { void** vtable; int index, borderCount; bool assigned, removed; unsigned long region; };
struct Position { float x,y; long layer; };
struct Vector { void* start; void* finish; void* limit; };
struct Layer { Vector nodes; char other[28]; };
struct RawTree { unsigned char bytes[0x88]; };
RawTree tree;
StubNode subjects[5];
void* methods[15];
Layer layers[2]; StubNode* first[3]; StubNode* second[3];
Position seeds[4];
int seedCount, seedLookup, edges[5], visited[5], visitedEdges;
template<class T> T& field(void* p,int offset) { return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+offset); }
void append(Links*& sentinel,void* n) {
    Entry* it=(Entry*)malloc(sizeof(Entry)); assert(it); it->node=n;
    it->links.next=sentinel; it->links.prev=sentinel->prev;
    sentinel->prev->next=&it->links; sentinel->prev=&it->links;
}
void verifyRegion(const RawRegion* r) {
    assert(r && r->search==0 && r->connections->next==r->connections && r->connections->prev==r->connections);
}
}

extern "C" StubNode BlockedFixture;
StubNode BlockedFixture;
extern "C" void __fastcall RunRegions(void*,void*,long);
extern "C" const StubNode* __fastcall NodeAt(void* t,void*,const float* xy,long layer) {
    assert(t==&tree && seedLookup<seedCount && xy==&seeds[seedLookup].x && layer==seeds[seedLookup].layer);
    assert(xy[1]==float(seedLookup)+0.5f); ++seedLookup;
    int n=(int)xy[0]; return n < 0 ? 0 : &subjects[n];
}
extern "C" bool __fastcall Make(StubNode* n,void*,const RawRegion* r,Links** out) {
    verifyRegion(r); assert(n->index>=0 && n->index<5 && !n->removed);
    ++visited[n->index];
    if(n->assigned) return false;
    n->assigned=true; n->region=r->id;
    if(edges[n->index]>=0) { append(*out,&subjects[edges[n->index]]); ++visitedEdges; }
    return true;
}
extern "C" bool __fastcall Border(StubNode* n,void*,const RawRegion* r,Links** out) {
    verifyRegion(r); assert(!n->removed && (*out)->next==*out && (*out)->prev==*out);
    if(n==&BlockedFixture || !n->borderCount) return false;
    --n->borderCount; n->assigned=true; n->region=r->id;
    if(edges[n->index]>=0) append(*out,&subjects[edges[n->index]]);
    return true;
}
extern "C" bool __fastcall RemoveZero(StubNode* n,void*) { return !n->assigned; }
extern "C" void* __fastcall Delete(StubNode* n,void*,unsigned flags) {
    assert(n!=&BlockedFixture && !n->removed && !n->assigned && flags==1); n->removed=true; return n;
}
unsigned long pack(long map,int region) {
    return ((unsigned long)map << 16) | (unsigned long)(region & 65535);
}
extern "C" void* __fastcall ConstructRegion(void*,void*,long,long);
#pragma comment(linker,"/alternatename:@ConstructRegion@16=??0CNavRegion@@QAE@JJ@Z")
extern "C" void* __fastcall CopyRegion(void*,void*,const void*);
extern "C" void __fastcall ClearConnections(void*,void*);
#pragma comment(linker,"/alternatename:@CopyRegion@12=??0CNavRegion@@QAE@ABV0@@Z")
#pragma comment(linker,"/alternatename:@ClearConnections@8=?clear@?$_List_base@V?$CCountedPointer@VCNavRegionConnection@@@@V?$allocator@V?$CCountedPointer@VCNavRegionConnection@@@@@std@@@std@@QAEXXZ")

static void checkCopy(int length) {
    struct Count { unsigned long refs; void* destructor; void* data; };
    struct ConnectionEntry { Links links; void* data; Count* counter; };
    Count counts[3];
    RawRegion source, output;
    Links head;
    head.next=head.prev=&head; source.id=0xfedc29ab; source.search=-41;source.connections=&head;
    ConnectionEntry inputs[6];
    for(int j=0;j<3;++j) {counts[j].refs=1;counts[j].data=&counts[j];counts[j].destructor=0;}
    for(int i=0;i<length;++i) {
        ConnectionEntry& e=inputs[i];e.data=&counts[i%3];e.counter=&counts[i%3];
        e.links.prev=head.prev;e.links.next=&head;head.prev->next=&e.links;head.prev=&e.links;
    }
    assert(CopyRegion(&output,0,&source)==&output);
    assert(output.id==source.id && output.search==source.search && output.connections!=source.connections);
    Links* cur=output.connections->next;
    for(int i=0;i<length;++i) {
        ConnectionEntry* e=(ConnectionEntry*)cur;
        assert(cur!=&inputs[i].links && cur!=output.connections && e->data==inputs[i].data && e->counter==inputs[i].counter);
        assert(cur->next->prev==cur);cur=cur->next;
    }
    assert(cur==output.connections);
    for(int j=0;j<3;++j) assert(counts[j].refs==1+(length+2-j)/3);
    ClearConnections(&output.connections,0);
    assert(output.connections->next==output.connections && output.connections->prev==output.connections);
    for(int j=0;j<3;++j) assert(counts[j].refs==1);
    free(output.connections);
}

int main() {
    for(int count=0;count<=6;++count) checkCopy(count);
    const long fields[]={0,1,-1,65535,65536,-65537,0x12345678};
    for(int i=0;i<7;++i) for(int j=0;j<7;++j) {
        RawRegion region;
        assert(ConstructRegion(&region,0,fields[i],fields[j])==&region);
        verifyRegion(&region); assert(region.id==pack(fields[i],fields[j])); free(region.connections);
    }
    methods[0]=(void*)&Delete; methods[12]=(void*)&Make; methods[13]=(void*)&Border; methods[14]=(void*)&RemoveZero;
    const long mapIds[]={0,1,65535,-2,65536,0x12345678};
    unsigned long cases=0;
    for(int mi=0;mi<6;++mi)
    for(int seedSet=0;seedSet<8;++seedSet)
    for(int edgeSet=0;edgeSet<8;++edgeSet)
    for(int borders=0;borders<3;++borders)
    for(int nlayers=0;nlayers<3;++nlayers) {
        memset(&tree,0,sizeof(tree)); memset(subjects,0,sizeof(subjects)); memset(visited,0,sizeof(visited));
        memset(&BlockedFixture,0,sizeof(BlockedFixture));
        BlockedFixture.vtable=methods; BlockedFixture.index=-1; visitedEdges=0;
        int s;
        for(s=0;s<5;++s) { subjects[s].vtable=methods;subjects[s].index=s;edges[s]=-1; }
        if(edgeSet&1)edges[0]=1;
        if(edgeSet&2)edges[1]=2;
        if(edgeSet&4)edges[3]=4;
        subjects[3].borderCount=borders;
        first[0]=&subjects[0]; first[1]=&subjects[1]; first[2]=&subjects[2];
        second[0]=&subjects[3]; second[1]=&subjects[4]; second[2]=&BlockedFixture;
        layers[0].nodes.start=first; layers[0].nodes.finish=layers[0].nodes.limit=first+3;
        layers[1].nodes.start=second; layers[1].nodes.finish=layers[1].nodes.limit=second+3;
        Vector& lv=field<Vector>(&tree,0x1c); lv.start=layers; lv.finish=lv.limit=layers+nlayers;
        int seedIDs[4]; seedCount=seedLookup=0;
        if(seedSet&1)seedIDs[seedCount++]=0;
        if(seedSet&2)seedIDs[seedCount++]=2;
        if(seedSet&4){seedIDs[seedCount++]=-1;seedIDs[seedCount++]=0;}
        for(s=0;s<seedCount;++s) {seeds[s].x=(float)seedIDs[s];seeds[s].y=float(s)+0.5f;seeds[s].layer=s-1;}
        Vector& sv=field<Vector>(&tree,0x68);sv.start=seeds;sv.finish=sv.limit=seeds+seedCount;
        Links head;head.next=head.prev=&head;field<Links*>(&tree,0x74)=&head;
        RunRegions(&tree,0,mapIds[mi]);

        bool expectedAssigned[5]={false,false,false,false,false};
        unsigned long ids[5]={0,0,0,0,0}; int expectedVisits[5]={0,0,0,0,0},region=1;
        for(s=0;s<seedCount;++s) {
            int idx=seedIDs[s];if(idx<0)continue;
            bool fresh=!expectedAssigned[idx];
            while(idx>=0) {
                ++expectedVisits[idx];if(expectedAssigned[idx])break;
                expectedAssigned[idx]=true;ids[idx]=pack(mapIds[mi],region);idx=edges[idx];
            }
            if(fresh)++region;
        }
        if(nlayers==2) for(int b=0;b<borders;++b) {
            expectedAssigned[3]=true;ids[3]=pack(mapIds[mi],region);
            if(edges[3]>=0){++expectedVisits[4];if(!expectedAssigned[4]){expectedAssigned[4]=true;ids[4]=ids[3];}}
            ++region;
        }
        assert(seedLookup==seedCount && !BlockedFixture.removed);
        int count=0;
        for(Links* it=head.next;it!=&head;) {
            RegionEntry* e=(RegionEntry*)it;
            assert(e->links.next->prev==it && e->links.prev->next==it);
            verifyRegion(&e->data);assert(e->data.id==pack(mapIds[mi],++count));
            it=it->next;
        }
        assert(count==region);
        for(s=0;s<5;++s){
            bool exists=s<3 ? nlayers>0 : nlayers==2;
            assert(subjects[s].assigned==expectedAssigned[s] && subjects[s].region==ids[s] && visited[s]==expectedVisits[s]);
            assert(subjects[s].removed==(exists && !expectedAssigned[s]));
            if(exists)assert((s<3 ? first[s] : second[s-3])==(expectedAssigned[s] ? &subjects[s] : &BlockedFixture));
        }
        assert(second[2]==&BlockedFixture);
        while(head.next!=&head) {RegionEntry* e=(RegionEntry*)head.next;head.next=e->links.next;free(e->data.connections);free(e);}
        ++cases;
    }
    printf("%lu region graph, sentinel and packed-index cases; 7 connection-list copy/clear cases and 49 constructor cases\n00a7a0a0_TEST PASS\n",cases);
}
#pragma comment(linker,"/alternatename:@RunRegions@12=?SetUpRegions@CNavQuadTree@@AAEXJ@Z")
#pragma comment(linker,"/alternatename:?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A=_BlockedFixture")
#pragma comment(linker,"/alternatename:?GetNodeAt@CNavQuadTree@@QBEPBVCANavQuadTreeNode@@ABVC2DVector@@J@Z=@NodeAt@16")
#ifndef FABLE_TEST_LINK_SUBJECT
bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long) { abort(); return false; }
#endif
