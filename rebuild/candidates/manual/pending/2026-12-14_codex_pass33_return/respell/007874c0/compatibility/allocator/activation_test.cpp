#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <new>

template<class T> static unsigned addr(T p){return reinterpret_cast<unsigned>(p);}
static unsigned actor[30],base[12],definition[15],defSlots[15],manager[52],entries[8],row[4],indices[2],names[40];
static unsigned requests,reads,adds,calculations,drops,deletes,match,indexValue;
class CCharString {
public:
    unsigned id;
    CCharString(const char*,long);
    CCharString(const CCharString& v):id(v.id){}
    ~CCharString();
};
CCharString::CCharString(const char* text,long length):id(0){
    assert(length==-1 && !strcmp(text,"CSkeletalMorphDef"));
}
CCharString::~CCharString(){++drops;}
class CDefStringTable {
public:
    CCharString GetString(long) const;
};
CDefStringTable GDefStringTable;
CCharString CDefStringTable::GetString(long id) const{
    assert(this==&GDefStringTable && unsigned(id)==names[adds]);
    CCharString v("CSkeletalMorphDef",-1);v.id=id;
    return v;
}
class CDefinitionManager {
protected:
    void LoadDef(unsigned long) const;
};
void CDefinitionManager::LoadDef(unsigned long idx) const{
    assert(addr(this)==addr(manager)&&idx==indexValue);
    ++reads;
}
class CThing;
class CTCBase;
class CTCSkeletalMorph {
    void CalculateSkeletalMorph() const;
public:
    class CSkeletalMorph;
    static CTCBase* __fastcall Alloc(CThing&);
    virtual void OnCreate();
    void AddSkeletalMorph(long,const CCharString&,float);
};
void CTCSkeletalMorph::CalculateSkeletalMorph() const {++calculations;}
void CTCSkeletalMorph::AddSkeletalMorph(long code,const CCharString& value,float amount) {
    assert(code==0x534b454c && amount==1.0f && names[adds]==value.id);
    ++adds;
}
static unsigned* __fastcall lookup(unsigned* self,void*,const CCharString& key) {
    assert(self==base && key.id==0);++requests;
    return match?indices:0;
}
static void __fastcall discard(unsigned* self,void*) {assert(self==definition&&!definition[1]);++deletes;}
static void active(unsigned i,void* self) {
    requests=reads=adds=calculations=drops=deletes=0;
    unsigned present=i&1;match=(i>>1)&1;indexValue=(i>>2)%8;
    actor[0x70/4]=present?addr(base):0;
    base[0]=definition[0]=addr(defSlots);defSlots[14]=addr(lookup);defSlots[1]=addr(discard);
    base[7]=addr(manager);manager[0xa4/4]=addr(entries);entries[indexValue]=addr(row);row[3]=addr(definition);
    unsigned refs=i%7;definition[1]=refs;indices[0]=indexValue;
    unsigned n=(i/7)%37;definition[10]=addr(names);definition[11]=definition[12]=addr(names+n);
    for(unsigned j=0;j<n;++j) names[j]=i*93+j;
    typedef void (__fastcall *Create)(void*,void*);
    unsigned* virtuals=*reinterpret_cast<unsigned**>(self);
    reinterpret_cast<Create>(virtuals[4])(self,0);
    unsigned found=present*match;
    assert(requests==present && reads==found && adds==found*n && calculations==found);
    assert(definition[1]==refs && deletes==found*unsigned(!refs));
}

namespace std {
template<class T>class allocator {};
template<class T,class A=allocator<T> > class vector {
public:
    vector& operator=(const vector&);
};
template<> vector<CTCSkeletalMorph::CSkeletalMorph>&
vector<CTCSkeletalMorph::CSkeletalMorph>::operator=(const vector& other) {
    assert(this==&other);
    return *this;
}
}
struct Info { unsigned refs; void (__fastcall *deleter)(void*);void* data; };
static unsigned released;
static void __fastcall count(void* token) {assert(token==actor);++released;}
typedef void* (__fastcall *Destroy)(unsigned*,void*,unsigned);
typedef unsigned (__fastcall *Type)(unsigned*,void*);
int main() {
    for(unsigned i=0;i<8192;++i) {
        unsigned* obj=reinterpret_cast<unsigned*>(CTCSkeletalMorph::Alloc(*reinterpret_cast<CThing*>(actor)));
        assert(obj[1]==addr(actor) && !(obj[2]&0xffff) && !(obj[3]&255));
        assert(!obj[4]&&!obj[5]&&!obj[6]&&obj[7]&&obj[8]);
        unsigned* table=reinterpret_cast<unsigned*>(obj[0]);
        assert(reinterpret_cast<Type>(table[21])(obj,0)==120);
        active(i,obj);
        unsigned* morph=reinterpret_cast<unsigned*>(obj[7]);
        for(unsigned j=1;j<6;++j) assert(!morph[j]);
        Info* counter=new Info;counter->refs=1;counter->data=actor;counter->deleter=count;
        morph[4]=addr(actor);morph[5]=addr(counter);
        unsigned parameter[5];parameter[2]=addr(morph);
        unsigned* list=static_cast<unsigned*>(malloc(8));list[0]=addr(parameter);list[1]=0;
        morph[1]=addr(list);morph[2]=morph[3]=addr(list+2);
        unsigned n=(i/7)%25;
        obj[4]=n?addr(malloc(12*n)):0;obj[5]=obj[6]=obj[4]+n*12;
        if(n) memset(reinterpret_cast<void*>(obj[4]),0,12*n);
        Info* info=reinterpret_cast<Info*>(obj[8]);assert(info->refs==1);
        bool shared=(i&1)!=0;if(shared)++info->refs;
        unsigned flags=(i/2)%4;
        drops=released=0;
        unsigned pointer=addr(obj);
        assert(addr(reinterpret_cast<Destroy>(table[0])(obj,0,flags))==pointer);
        assert(drops==n && released==unsigned(!shared));
        if(shared) {
            assert(info->refs==1 && parameter[2]==addr(morph));
            info->deleter(info->data);
            delete info;
        }
        assert(released==1 && !parameter[2]);
        if(!(flags&1)) {
            assert(!obj[7] && !obj[8]);
            ::operator delete(obj);
        }
    }
    puts("007874c0_TEST PASS 8192 component activations, shared releases and deleting flags");
    return 0;
}
