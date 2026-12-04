#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@copy_text@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@destroy_text@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@assign_text@12")
#pragma comment(linker, "/alternatename:@copy_mutable@20=??$_M_allocate_and_copy@PAVCCharString@@@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEPAVCCharString@@IPAV2@0@Z")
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
int main(){

    Text vals[6];for(unsigned i=0;i<6;++i)vals[i].value=0x18254680+i;
    for(unsigned count=0;count<=6;++count)for(unsigned n=count;n<=9;++n){
        Strings self;memset(&self,0x67,sizeof self);
        {
            assigned=constructed=destroyed=0;Text* dest=copy_mutable(&self,0,n,vals,vals+count);
            CHECK(!!dest==!!n);counts(0,count,0);
            for(unsigned i=0;i<count;++i)CHECK(dest[i].value==vals[i].value);
            free(dest);
        }
    }

 puts("004b83e0_TEST PASS");return 0;
}
