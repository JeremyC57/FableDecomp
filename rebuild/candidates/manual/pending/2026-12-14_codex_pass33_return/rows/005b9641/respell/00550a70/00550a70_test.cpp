#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#include <new>

namespace std {
template<class T> class allocator {};
template<class T> struct less {};
template<class T,class A=allocator<T> > class vector {public:T* begin;T* end;T* capacity;};
template<class T,class C=less<T>,class A=allocator<T> > class set {public:void* head;unsigned count;unsigned comparison;set(const set&);};
}
struct Node {unsigned colour;Node* parent;Node* left;Node* right;const char* label;};
class CCharString {public:const char* label;};
template<class T,class C,class A> std::set<T,C,A>::set(const std::set<T,C,A>& other) {
    Node* header=new Node;memset(header,0,sizeof *header);head=header;count=other.count;comparison=other.comparison;
    header->left=header->right=header;
    if(count){Node* item=new Node(*static_cast<Node*>(other.head)->left);header->parent=header->left=header->right=item;item->parent=header;}
}
template class std::set<CCharString>;
class CCompositeBlendDesc {public:unsigned fields[4];};
class CEngineTextureMorph {public:int from,id;std::vector<CCompositeBlendDesc> blends;};
class C2DBoxF {public:float v[4];};
class C3DBoundingSphere {public:float v[4];};
class C3DOrientationInterpolator {public:unsigned table;float directions[12];};
class C3DAnimationBlendState {public:unsigned table;void* data;};
class C3DAnimationInterpolator {public:virtual ~C3DAnimationInterpolator();};
class CRGBColour {public:unsigned word;};
enum EEngineInterpolationSet {First,Second};
class CEnginePrimitive2DAnimatingMesh {
public:
    unsigned words[128/4];
    CEnginePrimitive2DAnimatingMesh(unsigned __int64,unsigned long, const C3DAnimationBlendState&,const C2DBoxF&,
        const C3DBoundingSphere&,const C3DOrientationInterpolator&,EEngineInterpolationSet,unsigned char,CRGBColour);
};
template<class T> static T& field(void* object,unsigned offset){return *reinterpret_cast<T*>(static_cast<char*>(object)+offset);}
int main(){
    for(unsigned sample=0;sample<8192;++sample){
        struct Resource {void* table;unsigned refs;} resource={0,3};
        C3DAnimationBlendState animation={0,(sample&1)?&resource:0};C2DBoxF clip;C3DBoundingSphere sphere;
        C3DOrientationInterpolator orientation;orientation.table=0;
        for(unsigned i=0;i<4;++i){clip.v[i]=float(int(sample%29)-17+i);sphere.v[i]=float(int(sample%13)-6-i);}
        for(unsigned j=0;j<12;++j)orientation.directions[j]=float(int((sample+j*17)%59)-29);
        CRGBColour colour;colour.word=sample*0x101874b9u;unsigned char alpha=static_cast<unsigned char>(sample*37);
        unsigned raw[128/4];memset(raw,0x43,sizeof raw);
        
        new (raw) CEnginePrimitive2DAnimatingMesh(0x100000004ui64+sample,sample*31, animation,clip,sphere,orientation,
            static_cast<EEngineInterpolationSet>((sample/3)&1),alpha,colour);
        assert(raw[0]==37 && raw[1]==((sample/3)&1) && raw[7]==sample*31);
        assert(field<unsigned char>(raw,0x20)==alpha && raw[31]==colour.word);
        assert(!memcmp(&raw[3],&clip,sizeof clip) && !memcmp(&raw[27],&sphere,sizeof sphere));
        assert(!memcmp(&raw[10],orientation.directions,sizeof orientation.directions));
        assert(field<void*>(raw,0x60)==animation.data && field<void*>(raw,0x68)==animation.data);
        assert(resource.refs==(animation.data?5u:3u));
        reinterpret_cast<C3DAnimationInterpolator*>(&raw[22])->C3DAnimationInterpolator::~C3DAnimationInterpolator();
        assert(resource.refs==3);
        
    }
    puts("00550a70_TEST PASS 8192 physical primitive constructor and lifetime cases");
}
