#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefPointer.h"
#include "engine/CPlayerGuiDef.h"
#include <assert.h>
#include <stdio.h>
struct MockDefinition {void** methods;unsigned count;unsigned identity;};
static MockDefinition defs[3];static void* table[2];static unsigned deletes[3],queries;
static unsigned context[48],nameStorage[2];static MockDefinition* selected;
static void __fastcall drop(MockDefinition* item,void*){assert(item->count==0 && item->identity<3);++deletes[item->identity];}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromInstantiationName(const CCharString& name)const {
    assert(this==reinterpret_cast<CDefinitionManager*>(context)&&&name==reinterpret_cast<CCharString*>(nameStorage));++queries;
    CDefPointer<const CDefClassBase> result;if(selected){++selected->count;*reinterpret_cast<MockDefinition**>(&result)=selected;}return result;
}
int main(){unsigned cases=0;table[1]=reinterpret_cast<void*>(&drop);
    for(unsigned start=0;start<4;++start)for(unsigned target=0;target<4;++target)for(unsigned refs=1;refs<=4;++refs)for(unsigned repeat=0;repeat<16;++repeat){
        unsigned expected[3],wantedDeletes[3]={0,0,0};for(unsigned i=0;i<3;++i){defs[i].methods=table;defs[i].count=expected[i]=refs+i;defs[i].identity=i;deletes[i]=0;}
        MockDefinition* initial=start<3?defs+start:0;selected=target<3?defs+target:0;CDefPointer<const CPlayerGuiDef> out;
        MockDefinition*& raw=*reinterpret_cast<MockDefinition**>(&out);raw=initial;MockDefinition* want=initial;queries=0;
        for(unsigned c=0;c<=repeat;++c){bool hit=reinterpret_cast<CDefinitionManager*>(context)->GetDef(*reinterpret_cast<const CCharString*>(nameStorage),&out);assert(hit==(selected!=0));
            if(hit&&want!=selected){if(want&&! --expected[want->identity])++wantedDeletes[want->identity];++expected[selected->identity];want=selected;}
            assert(want==raw&&queries==c+1);for(unsigned k=0;k<3;++k)assert(defs[k].count==expected[k]&&deletes[k]==wantedDeletes[k]);++cases;
        }raw=0;
    }printf("%u native lookup, missing, alias, retained and final-release calls\n0043ff30_TEST PASS\n",cases);return 0;
}
