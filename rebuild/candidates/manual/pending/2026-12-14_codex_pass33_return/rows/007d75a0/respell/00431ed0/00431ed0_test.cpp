#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cstring>
class CDefClassBase {public:class CSubDefInfo{public:long Index,Parent;};CDefClassBase& operator=(const CDefClassBase&);};
namespace std {template<class T> class allocator{};template<class A,class B>struct pair{A first;B second;};template<class T,class A=allocator<T> >class vector{public:vector& operator=(const vector&);};}
class CParentDefClassBase{public:CParentDefClassBase& operator=(const CParentDefClassBase&);};
struct Storage {unsigned char data[68];};
static Storage* dest;static const Storage* src;static unsigned step;
inline CDefClassBase& CDefClassBase::operator=(const CDefClassBase& other){
    if(step++ || reinterpret_cast<void*>(this)!=dest || reinterpret_cast<const void*>(&other)!=src)std::abort();
    if(src!=dest)std::memcpy(dest->data+4,src->data+4,0x21);
    return *this;
}
namespace std {template<class T,class A> vector<T,A>& vector<T,A>::operator=(const vector<T,A>& other){
    if(step++!=1 || reinterpret_cast<void*>(this)!=dest->data+0x29 || reinterpret_cast<const void*>(&other)!=src->data+0x29)std::abort();
    if(src!=dest)std::memcpy(dest->data+0x29,src->data+0x29,12);return *this;
}}
int main(){
    Storage first,second;
    dest=&first;src=&second;std::memset(&first,0,sizeof(first));std::memset(&second,0,sizeof(second));
    *reinterpret_cast<CDefClassBase*>(dest)=*reinterpret_cast<const CDefClassBase*>(src);
    typedef std::vector<std::pair<unsigned long,CDefClassBase::CSubDefInfo> > Vector;
    *reinterpret_cast<Vector*>(dest->data+0x29)=*reinterpret_cast<const Vector*>(src->data+0x29);
    for(unsigned test=0;test<16384;++test){
        for(unsigned j=0;j<68;++j){first.data[j]=static_cast<unsigned char>(test+j*7);second.data[j]=static_cast<unsigned char>((test>>5)+j*13);}
        Storage before=first;src=test&1?&first:&second;const Storage& expect=test&1?before:second;step=0;
        CParentDefClassBase& result=(*reinterpret_cast<CParentDefClassBase*>(dest)=*reinterpret_cast<const CParentDefClassBase*>(src));
        if(step!=2 || static_cast<void*>(&result)!=dest || std::memcmp(first.data,before.data,4) || std::memcmp(first.data+4,expect.data+4,0x31) || first.data[0x35]!=before.data[0x35] || first.data[0x36]!=expect.data[0x36] || std::memcmp(first.data+0x37,before.data+0x37,13))return 1;
    }
    std::puts("00431ed0_TEST PASS 16384 typed definition and vector assignments");return 0;
}
