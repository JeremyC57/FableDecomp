#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@copy_text@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@destroy_text@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@assign_text@12")
#pragma comment(linker, "/alternatename:@true_destroy@8=??$_Destroy@PAVCCharString@@@std@@YIXPAVCCharString@@0@Z")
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
Text text[12];for(unsigned i=0;i<12;++i)text[i].value=i+1;for(unsigned first=0;first<11;++first)for(unsigned end=first;end<12;++end){destroyed=0;true_destroy(text+first,text+end);CHECK(destroyed==end-first);for(unsigned j=first;j<end;++j)CHECK(text[j].value==0);}
 puts("00414e00_TEST PASS");return 0;
}
