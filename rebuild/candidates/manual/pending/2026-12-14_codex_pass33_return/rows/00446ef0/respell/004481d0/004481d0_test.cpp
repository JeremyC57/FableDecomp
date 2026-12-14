#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>

class CDefClassBase {public:virtual void unused(){} virtual void release(){++released;}unsigned refs,released;};
class CControlsDef:public CDefClassBase {};
template<class T>class CDefPointer{ public:T* value;CDefPointer():value(0){} CDefPointer(const CDefPointer& r):value(r.value){if(value)++const_cast<CDefClassBase*>(static_cast<const CDefClassBase*>(value))->refs;} ~CDefPointer(){if(value && !--const_cast<CDefClassBase*>(static_cast<const CDefClassBase*>(value))->refs)const_cast<CDefClassBase*>(static_cast<const CDefClassBase*>(value))->release();}};
class CDefinitionManager {public:template<class T> bool GetDef(long,CDefPointer<const T>*)const;CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long)const;};
static CControlsDef objects[2];static CDefinitionManager manager;static CControlsDef* nextDef;static long key;static unsigned calls;
inline CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long k)const{
    if(k!=key || this!=&manager)calls+=10000;++calls;CDefPointer<const CDefClassBase> result;result.value=nextDef;if(nextDef)++nextDef->refs;return result;
}
int main(){
    CDefPointer<const CDefClassBase> touch=manager.GetPDefFromGlobalIndex(0);
    unsigned cases=0;
    for(unsigned bits=0;bits<1024;++bits)for(unsigned used=0;used<3;++used)for(unsigned incoming=0;incoming<3;++incoming){
        key=long(bits%9)-3;nextDef=incoming?objects+incoming-1:0;CControlsDef* was=used?objects+used-1:0;
        CDefPointer<const CControlsDef> out;out.value=was;unsigned count[2],release[2];
        for(unsigned i=0;i<2;++i){objects[i].refs=count[i]=((bits>>(i+2))&3)+(was==objects+i);objects[i].released=release[i]=0;}
        const bool want=key>0 && nextDef!=0;
        if(want && was!=nextDef){if(was && !--count[used-1])++release[used-1];++count[incoming-1];}
        calls=0;bool result=manager.GetDef(key,&out);
        if(result!=want || calls!=unsigned(key>0) || out.value!=(want?nextDef:was))return 1;
        for(unsigned i=0;i<2;++i)if(objects[i].refs!=count[i] || objects[i].released!=release[i])return 2;
        out.value=0;++cases;
    }
    printf("004481d0_TEST PASS %u definition transfers\n",cases);return 0;
}
