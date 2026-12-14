#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
namespace NGraphicAppearance { class CMeshInfo {public:long Index;float SizeX;unsigned char PrimaryMesh;}; }
class CEngineTextureMorphSet {public:long storage[3];};
namespace std {
template<class A,class B>struct pair { A first; B second; };
struct random_access_iterator_tag {};
template<class I,class P>I __fastcall __find_if(I,I,P,const random_access_iterator_tag&);
template<class I,class P>I __fastcall find_if(I,I,P);
}
class CIsMeshInfoWithIndex {public: explicit CIsMeshInfoWithIndex(long i):Index(i){} private:long Index;};
class CIsMeshAndMorphInfoWithIndex {public: explicit CIsMeshAndMorphInfoWithIndex(long i):Index(i){} private:long Index;};
int main() {
    typedef std::pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet> Record;
    Record records[32];assert(sizeof(Record)==24);
    for(unsigned sample=0;sample<8192;++sample) {
        unsigned count=(sample/5)%32;long wanted=(sample*61)%41-20;
        Record* expected=records+count;
        for (unsigned i=0;i<count;++i) {
            long key=long((i*3+sample/7)%39)-19;records[i].first.Index=key;
            if(key==wanted && expected==records+count)expected=records+i;
        }
        assert(std::__find_if(records,records+count,CIsMeshAndMorphInfoWithIndex(wanted),std::random_access_iterator_tag())==expected);
    }
    puts("005ba2a3_TEST PASS 8192 native search ranges");
}
