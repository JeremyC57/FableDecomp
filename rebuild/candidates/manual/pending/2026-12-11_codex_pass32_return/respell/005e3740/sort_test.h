// Fixture for the CCharString STLport range, including the explicit heap fallback.
#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"

struct Payload {
    const char* text;
    unsigned length,capacity;
    long references;
};
static Payload words[35];
static Payload* payload(CCharStringData* p) { return reinterpret_cast<Payload*>(p); }
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const CCharString& rhs) : PStringData(rhs.PStringData) {
    if (PStringData) ++payload(PStringData)->references;
}
CCharString::~CCharString() {
    if (PStringData) { assert(payload(PStringData)->references>0); --payload(PStringData)->references; }
}
const CCharString& CCharString::operator=(const CCharString& rhs) {
    if (rhs.PStringData) ++payload(rhs.PStringData)->references;
    if (PStringData) { assert(payload(PStringData)->references>0); --payload(PStringData)->references; }
    PStringData=rhs.PStringData;
    return *this;
}
class Word : public CCharString {
public:
    void assign(int key) {
        PStringData=key<0 ? 0 : reinterpret_cast<CCharStringData*>(words+key);
        if (PStringData) ++payload(PStringData)->references;
    }
    int id() const { return PStringData ? int(payload(PStringData)-words) : -1; }
};
namespace std {
template<class I> void __fastcall sort(I,I);
template<class I,class C> void __fastcall __insertion_sort(I,I,C);
template<class I,class V,class Size,class C> void __fastcall __introsort_loop(I,I,V*,Size,C);
}
static int compare(int a,int b) {
    if(a<0 || b<0) return a<b ? -1 : a>b;
    return strcmp(words[a].text,words[b].text);
}
static void verify(int count,int mode,unsigned seed) {
    Word buffer[99];
    CCharString* first=buffer+1;
    int bins[36]={0};
    buffer[0].assign(33); buffer[count+1].assign(34);
    for(int i=0;i<count;++i) {
        seed=seed*1664525u+1013904223u;
        int key=int((seed>>16)%34)-1;
        buffer[i+1].assign(key); ++bins[key+1];
    }
    std::less<CCharString> cmp;
    switch(mode) {
    case 0: std::sort(first,first+count); break;
    case 1: std::__insertion_sort(first,first+count,cmp); break;
    case 2: std::__introsort_loop(first,first+count,(CCharString*)0,0,cmp); break;
    default: std::__introsort_loop(first,first+count,(CCharString*)0,2,cmp);
    }
    // Introsort stops when all partitions fit the 16-element insertion pass.
    if(mode>=2 && (mode!=2 || count<=16))
        std::__insertion_sort(first,first+count,cmp);
    for(int j=0;j<count;++j) {
        int key=buffer[j+1].id();
        assert(key>=-1 && key<33 && --bins[key+1]>=0);
        if(j) assert(compare(buffer[j].id(),key)<=0);
    }
    for(int j=0;j<36;++j) assert(bins[j]==0);
    assert(buffer[0].id()==33 && buffer[count+1].id()==34);
}
int main() {
    char text[35][8];
    for(int i=0;i<35;++i) {
        sprintf(text[i],"%02u",unsigned(i%17));
        words[i].text=text[i]; words[i].length=2;words[i].capacity=8;
    }
    for(int count=0;count<=96;++count) for(int mode=0;mode<4;++mode)
        for(unsigned seed=0;seed<13;++seed) {
            verify(count,mode,seed*137+count);
            for(int i=0;i<35;++i) assert(words[i].references==0);
        }
    puts("5044 ranges, all payload counts and guard handles checked");
    puts(SORT_TEST_MARKER);
}
