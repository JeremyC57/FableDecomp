#define CHECK_SINGLE 0
#define CHECK_RANGE 0
#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>

class CEngineTextureMorph {public:unsigned data[5];};
namespace std {
template<class T> class allocator {};
template<class T,class A=allocator<T> > class vector {
public:
    T* first; T* last; T* end;
    ~vector();
};
template<class A,class B> struct pair {A first;B second;};
struct __false_type {};
template<class I> void __fastcall __destroy_aux(I,I,const __false_type&);
template<class T> void __fastcall _Destroy(T*);
}
namespace NGraphicAppearance {class CMeshInfo { public:long Index;float SizeX;unsigned char PrimaryMesh; };}
class CEngineTextureMorphSet { public:std::vector<CEngineTextureMorph> morphs; };
typedef std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet> MeshEntry;
static unsigned destroyed,seen,expected;
namespace std {
template<> inline vector<CEngineTextureMorph>::~vector() {
    unsigned count=first?unsigned(last-first):0;
    assert(last==end && count<=4);
    for(unsigned i=0;i<count;++i){assert(first[i].data[1]==~first[i].data[0]);seen+=first[i].data[0];}
    ++destroyed;free(first);
}
}
int main(){
    assert(sizeof(MeshEntry)==24);
    {std::vector<CEngineTextureMorph> empty;empty.first=empty.last=empty.end=0;} assert(destroyed==1);
    for(unsigned sample=0;sample<8192;++sample) {
        unsigned count=CHECK_SINGLE?1:sample%10;
        MeshEntry* entries=count?static_cast<MeshEntry*>(malloc(count*sizeof(MeshEntry))):0;
        destroyed=seen=expected=0;
        for(unsigned i=0;i<count;++i){
            entries[i].first.Index=i;std::vector<CEngineTextureMorph>& v=entries[i].second.morphs;
            unsigned n=(sample+i)%5;v.first=n?static_cast<CEngineTextureMorph*>(malloc(n*sizeof(CEngineTextureMorph))):0;
            v.last=v.end=n?v.first+n:0;
            for(unsigned j=0;j<n;++j){unsigned tag=(sample*17+i*5+j)%231;v.first[j].data[0]=tag;v.first[j].data[1]=~tag;expected+=tag;}
        }
#if CHECK_SINGLE
        std::_Destroy(entries);free(entries);
#elif CHECK_RANGE
        std::__destroy_aux(entries,count?entries+count:0,std::__false_type());free(entries);
#else
        struct VectorWords {MeshEntry* first,*last,*capacity;} words={entries,count?entries+count:0,count?entries+count:0};
        typedef std::vector<MeshEntry> MeshVector;
        reinterpret_cast<MeshVector*>(&words)->~MeshVector();
#endif
        assert(destroyed==count && seen==expected);
    }
    puts("005bc2d7_TEST PASS 8192 nested mesh-vector lifetimes");
}
