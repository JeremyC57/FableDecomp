#define FABLE_TEST_LINK_SUBJECT
#include <new>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#define FABLE_RETAIL_NGRAPHICAPPEARANCE_PASS22_PRIMITIVETYPE
#define FABLE_RETAIL_NGRAPHICAPPEARANCE_CPRIMITIVE_EYEDRAW_PASS24
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/NGraphicAppearance_CPrimitive.h"
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
int main(){
    {CBaseClass base;}
    const long banks[]={LONG_MIN,-1,0,1,17,LONG_MAX};unsigned long expectedTable=0;unsigned checks=0;
    for(unsigned fill=0;fill<256;++fill)for(unsigned t=0;t<4;++t)for(unsigned i=0;i<sizeof(banks)/sizeof(*banks);++i){
        unsigned long storage[sizeof(NGraphicAppearance::CPrimitive)/sizeof(unsigned long)];
        memset(storage,fill,sizeof storage);
        NGraphicAppearance::CPrimitive* p=new (storage) NGraphicAppearance::CPrimitive(static_cast<NGraphicAppearance::EPrimitiveType>(t),banks[i]);
        if(!expectedTable)expectedTable=storage[1];
        if(p->Type!=t||p->BankIndex!=banks[i]||!expectedTable||storage[1]!=expectedTable||storage[2])return 1;
        ++checks;
    }
    printf("%u constructor cases\n00642390_TEST PASS\n",checks);return 0;
}
