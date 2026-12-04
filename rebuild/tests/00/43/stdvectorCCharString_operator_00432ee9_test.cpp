#pragma comment(linker, "/alternatename:??$_Destroy@PAVCCharString@@@std@@YIXPAVCCharString@@0@Z=@fixture_destroy@8")
#pragma comment(linker, "/alternatename:??$_M_allocate_and_copy@PBVCCharString@@@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEPAVCCharString@@IPBV2@0@Z=@fixture_copy@20")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@copy_text@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@destroy_text@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@assign_text@12")
#pragma comment(linker, "/alternatename:?_Destroy@std@@YIXPAVCCharString@@0@Z=@fixture_destroy@8")
#pragma comment(linker, "/alternatename:?_M_allocate_and_copy@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEPAVCCharString@@IPBV3@0@Z=@fixture_copy@20")
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEXXZ=@fixture_clear@4")
#pragma comment(linker, "/alternatename:@assign_vector@12=??4?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEAAV01@ABV01@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Text { unsigned value; };
struct Strings { Text* first; Text* finish; Text* limit; };
static unsigned assigned,constructed,destroyed;
static void check(int value,int line){if(!value){printf("line %d failed\n",line);exit(1);}}
#define CHECK(x) check(!!(x),__LINE__)
extern "C" Text* __fastcall copy_text(Text* dst,void*,const Text* src){++constructed;dst->value=src->value;return dst;}
extern "C" Text* __fastcall assign_text(Text* dst,void*,const Text* src){++assigned;dst->value=src->value;return dst;}
extern "C" void __fastcall destroy_text(Text* dst){++destroyed;dst->value=0;}
extern "C" Strings* __fastcall assign_vector(Strings*,void*,const Strings*);
extern "C" Text* __fastcall copy_const(Strings*,void*,unsigned,const Text*,const Text*);
extern "C" Text* __fastcall copy_mutable(Strings*,void*,unsigned,Text*,Text*);
extern "C" void __fastcall clear_vector(Strings*);
extern "C" void __fastcall reserve_vector(Strings*,void*,unsigned);
extern "C" void __fastcall true_destroy(Text*,Text*);
static Strings setup(unsigned used,unsigned capacity,unsigned start){
    Strings s;s.first=capacity?(Text*)malloc(4*capacity):0;s.finish=capacity?s.first+used:0;s.limit=capacity?s.first+capacity:0;
    for(unsigned i=0;i<used;++i)s.first[i].value=start+i;
    return s;
}
static void counts(unsigned a,unsigned c,unsigned d){CHECK(assigned==a&&constructed==c&&destroyed==d);}
extern "C" void __fastcall fixture_clear(Strings* s){for(Text* p=s->first;p!=s->finish;++p)destroy_text(p);free(s->first);}
extern "C" Text* __fastcall fixture_copy(Strings*,void*,unsigned cap,const Text* first,const Text* end){Text* data=cap?(Text*)malloc(cap*sizeof(Text)):0;Text* p=data;while(first!=end)copy_text(p++,0,first++);return data;}
extern "C" void __fastcall fixture_destroy(Text* a,Text* end){while(a!=end)destroy_text(a++);}
int main(){
    for(unsigned used=0;used<=5;++used)for(unsigned capacity=used;capacity<=7;++capacity)for(unsigned length=0;length<=8;++length){
        Strings dest=setup(used,capacity,20),from=setup(length,length,90);
        assigned=constructed=destroyed=0;
        CHECK(assign_vector(&dest,0,&dest)==&dest);counts(0,0,0);
        CHECK(assign_vector(&dest,0,&from)==&dest);
        unsigned dest_len=dest.first?(unsigned)(dest.finish-dest.first):0;
        CHECK(dest_len==length);for(unsigned i=0;i<length;++i)CHECK(dest.first[i].value==90+i);
        if(length>capacity)counts(0,length,used);
        else if(length<=used)counts(length,0,used-length);
        else counts(used,length-used,0);
        fixture_clear(&dest);fixture_clear(&from);
    }

 puts("00432ee9_TEST PASS");return 0;
}

// These three static maps belong to the original gossip functions compiled beside vector assignment.
// This fixture exercises the assignment through normal calls. Invoking either gossip boundary fails the test.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_MAPS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
typedef std::vector<CCharString> GossipStrings;
typedef std::map<CCharString, GossipStrings> GossipMap;
GossipMap CTCAIScratchpad::Gossip;
GossipMap CTCAIScratchpad::GossipVillages;
GossipMap CTCAIScratchpad::GossipFactions;
bool CCharString::operator<(const CCharString&) const { abort(); return false; }
namespace std {
template<> GossipStrings& map<CCharString,GossipStrings>::operator[](const CCharString&)
{
    abort();
    return *static_cast<GossipStrings*>(0);
}
}