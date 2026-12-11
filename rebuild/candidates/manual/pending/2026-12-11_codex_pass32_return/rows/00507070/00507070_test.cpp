// Exercise the real world-map builder with a small world and an independent visibility oracle.
#include <cstdio>
#include <cstdlib>
#include <cstring>

template<class T> struct Vector { T *first, *last, *end; };
struct TreeNode { unsigned color; TreeNode *parent, *left, *right; long key; };
struct Tree { TreeNode *header; unsigned count, compare; };
struct SeaBody { long name; Vector<long> maps; };
struct Visibility { Vector<Tree> maps; Vector<SeaBody> sea; float maxHeight; };
struct Storage { unsigned words[192]; };
struct Region { unsigned words[22]; };
struct Map { unsigned words[18]; };
template<class T,class U> T& field(U& obj,unsigned off) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(&obj)+off);
}
extern "C" void __fastcall build(Storage*,void*,Visibility*);
extern "C" bool buildRetailMaps=false, enableOptimisations=false;
extern "C" unsigned long fixtureData[32]={0};
static Storage world,component,definitions,global,regionDefs[4];
static Region regions[4];static Map maps[7];
static long localMaps[4][5], visibleMaps[4][5];
static int refs[5], nextId;
static unsigned seq;
extern "C" Storage* __fastcall manager(Storage* object,void*) {
    if(object!=&component)std::abort();return &definitions;
}
extern "C" long* __fastcall emptyString(long* out,void*) {*out=0;return out;}
extern "C" long* __fastcall copyString(long* out,void*,const long* in) {
    *out=*in;if(*out)++refs[*out];return out;
}
extern "C" void __fastcall dropString(long* out,void*) {
    if(*out && --refs[*out]<0)std::abort();
}
extern "C" long* __fastcall assignString(long* out,void*,const long* in) {
    if(out!=in){dropString(out,0);copyString(out,0,in);}return out;
}
static unsigned readKeys(TreeNode* p,int lo,int hi,unsigned& count) {
    if(!p)return 0;
    if(p->key<=lo || p->key>=hi || p->key<0 || p->key>=7 || ++count>7)std::abort();
    return (1u<<p->key)|readKeys(p->left,lo,p->key,count)|readKeys(p->right,p->key,hi,count);
}
template<class T> static void range(Vector<T>& v,T* p,int len) {
    v.first=p;v.last=p+len;v.end=p+len;
}
static int check(Visibility& out) {
    int nr=(seq/3)%5,nm=1+(seq/15)%7;
    range(field<Vector<Region> >(world,0x2c),regions,nr);
    range(field<Vector<Map> >(world,0x20),maps,nm);
    bool buildFlag=seq&1, optim=(seq/2)&1;
    buildRetailMaps=buildFlag;enableOptimisations=optim;
    float camera=float(int(seq%17)-8)*1.75f;field<float>(global,0x58)=camera;
    unsigned expected[7]={0};int seaIndices[4],seaCount=0;
    for(int m=0;m<nm;++m)field<bool>(maps[m],0x28)=(seq>>(m%7))&1;
    for(int i=0;i<nr;++i) {
        int count=(seq+i*7)%5,vis=(seq/5+i*3)%5;
        for(int j=0;j<count;++j)localMaps[i][j]=(seq/7+i*2+j)%nm;
        for(int k=0;k<vis;++k)visibleMaps[i][k]=(seq/13+i+k*2)%nm;
        range(field<Vector<long> >(regions[i],0),localMaps[i],count);
        range(field<Vector<long> >(regions[i],0xc),visibleMaps[i],vis);
        field<long>(regions[i],0x18)=i+1;
        bool defined=((seq/4+i)%5)!=0, sea=((seq+i)%3)!=0;
        field<Storage*>(regions[i],0x24)=defined?&regionDefs[i]:0;
        field<long>(regionDefs[i],4)=3;field<bool>(regionDefs[i],0xa4)=sea;
        if(defined && sea)seaIndices[seaCount++]=i;
        unsigned mask=0;
        for(int j=0;j<count;++j)mask|=1u<<localMaps[i][j];
        for(int k=0;k<vis;++k)mask|=1u<<visibleMaps[i][k];
        for(int j=0;j<count;++j) {
            long m=localMaps[i][j];expected[m]=field<bool>(maps[m],0x28)?mask:0;
        }
    }
    float oldHeight=out.maxHeight;
    build(&world,0,&out);
    if(enableOptimisations!=(optim||buildFlag))return 1;
    if(out.maxHeight!=(enableOptimisations?camera:oldHeight))return 2;
    if((out.sea.first?out.sea.last-out.sea.first:0)!=seaCount)return 3;
    for(int s=0;s<seaCount;++s) {
        int i=seaIndices[s];SeaBody& item=out.sea.first[s];if(item.name!=i+1)return 4;
        const Vector<long>& locals=field<Vector<long> >(regions[i],0);
        const Vector<long>& vis=field<Vector<long> >(regions[i],0xc);
        int n=0;
        for(long* p=locals.first;p!=locals.last;++p,++n)if(item.maps.first+n>=item.maps.last||item.maps.first[n]!=*p)return 5;
        for(long* p=vis.first;p!=vis.last;++p,++n)if(item.maps.first+n>=item.maps.last||item.maps.first[n]!=*p)return 6;
        if((item.maps.first?item.maps.last-item.maps.first:0)!=n)return 7;
    }
    int mapCount=enableOptimisations?nm:0;
    if((out.maps.first?out.maps.last-out.maps.first:0)!=mapCount)return 8;
    for(int m=0;m<mapCount;++m) {
        Tree& t=out.maps.first[m];unsigned count=0;
        if(!t.header || readKeys(t.header->parent,-1,7,count)!=expected[m] || count!=t.count)return 9;
    }
    for(int i=0;i<nr;++i)if(field<long>(regionDefs[i],4)!=3)return 10;
    return 0;
}
int main() {
    field<Storage*>(world,0xc)=&component;field<Storage*>(definitions,0xd0)=&global;
    Visibility v={0};v.maxHeight=77;
    for(seq=0;seq<4200;++seq) {
        int error=check(v);
        if(error){std::printf("case %u, check %d\n",seq,error);return 1;}
    }
    // Clear retained elements through the production paths, then free the residual capacities.
    seq=0;int error=check(v);if(error)return error;
    std::free(v.maps.first);std::free(v.sea.first);
    for(int i=1;i<=4;++i)if(refs[i])return 11;
    std::puts("4200 repeated static map generation and tree ownership cases passed");
    return 0;
}
