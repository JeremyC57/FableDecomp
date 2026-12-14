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
class CTCSkeletalMorph {
    void CalculateSkeletalMorph() const;
public:
    class CSkeletalMorph;
    CTCSkeletalMorph(CThing&);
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
    reinterpret_cast<CTCSkeletalMorph*>(self)->CTCSkeletalMorph::OnCreate();
    unsigned found=present*match;
    assert(requests==present && reads==found && adds==found*n && calculations==found);
    assert(definition[1]==refs && deletes==found*unsigned(!refs));
}

int main(){
    unsigned owner[9];owner[1]=addr(actor);
    for(unsigned i=0;i<8192;++i) active(i,owner);
    puts("007868a0_TEST PASS 8192 subdefinition, morph, reference and update cases");
    return 0;
}
