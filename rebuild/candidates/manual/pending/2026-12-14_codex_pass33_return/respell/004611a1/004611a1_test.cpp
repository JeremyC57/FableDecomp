#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cstring>
class CDefClassBase {public:class CSubDefInfo{public:long Index,Parent;};CDefClassBase& operator=(const CDefClassBase&);};
namespace std {template<class T> class allocator{};template<class A,class B>struct pair{A first;B second;};template<class T,class A=allocator<T> >class vector{public:vector& operator=(const vector&);};}
class CParentDefClassBase{public:CParentDefClassBase& operator=(const CParentDefClassBase&);};
struct Storage {unsigned char data[96];};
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

class CAttackPatternDef : public CParentDefClassBase {
public:
    virtual void Copy(const CDefClassBase*);
};

namespace std {
template<> inline vector<long>& vector<long>::operator=(const vector<long>& other)
{
    assert(step++==2);
    assert(reinterpret_cast<void*>(this)==dest->data+0x3c);
    assert(reinterpret_cast<const void*>(&other)==src->data+0x3c);
    if (src!=dest) std::memcpy(dest->data+0x3c,src->data+0x3c,12);
    return *this;
}
}

int main()
{
    typedef CAttackPatternDef Definition;
    Storage first, second;
    dest=&first;
    src=&second;
    std::memset(dest,0,sizeof(first));
    std::memset(&second,0,sizeof(second));
    *reinterpret_cast<CDefClassBase*>(dest)=*reinterpret_cast<const CDefClassBase*>(src);
    typedef std::vector<std::pair<unsigned long,CDefClassBase::CSubDefInfo> > Vector;
    *reinterpret_cast<Vector*>(dest->data+0x29)=*reinterpret_cast<const Vector*>(src->data+0x29);
    *reinterpret_cast<std::vector<long>*>(dest->data+0x3c)=*reinterpret_cast<const std::vector<long>*>(src->data+0x3c);

    for (unsigned sample=0;sample<8192;++sample) {
        for (unsigned i=0;i<sizeof(Storage);++i) {
            first.data[i]=static_cast<unsigned char>(sample*3+i*19);
            second.data[i]=static_cast<unsigned char>((sample>>5)+i*7);
        }
        Storage original=first;
        src=(sample&1) ? &first : &second;
        const Storage& expected=(sample&1) ? original : second;
        Definition* value=reinterpret_cast<Definition*>(dest);
        step=0;
        value->Definition::Copy(reinterpret_cast<const CDefClassBase*>(src));
        assert(step==3);
        for(unsigned j=0;j<sizeof(Storage);++j) {
            bool copied=(j>=4 && j<0x35) || j==0x36 || (j>=0x3c && j<0x48);
            assert(first.data[j]==(copied ? expected.data[j] : original.data[j]));
        }
    }
    std::puts("004611a1_TEST PASS 8192 definition copies, inherited assignments and self assignments");
    return 0;
}
