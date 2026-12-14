#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>
struct CountedString : CCharString {static long live(){return NoStrings;}};
int main(){
 const char* texts[]={0,"","S","Fable","serialized value"};
 for(unsigned n=0;n<8192;++n){
  const char* s=texts[n%5];unsigned size=s?strlen(s):0;long limit=n%3?long(n%(size+1)):-1;long before=CountedString::live();
  {CCharString value(s,limit);assert(CountedString::live()==before+1);unsigned wanted=limit<0?size:unsigned(limit);
   const char* actual=value.GetAsCharArray();assert(strlen(actual)==wanted&&(!wanted||!strncmp(actual,s,wanted)));
   {CCharString nested("other",-1);assert(CountedString::live()==before+2&&!strcmp(nested.GetAsCharArray(),"other"));}
   assert(CountedString::live()==before+1);
  }
  assert(CountedString::live()==before);
 }
 puts("0099ebf0_TEST PASS 8192 null, empty, sliced and nested native string lifetimes");
}
