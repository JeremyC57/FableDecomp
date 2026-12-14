#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE_SET_AS_UNLOADABLE_PASS33
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#include "engine/CResourceList.h"
#include <assert.h>
#include <stdio.h>
int main(){
 unsigned data[16]={0},list[17]={0};CResource& resource=*reinterpret_cast<CResource*>(data);
 for(unsigned i=0;i<8192;++i){
  unsigned frame=11*i-19,delay=37*i+43,previous=i*23+7;
  data[6]=previous;data[2]=i%3?(unsigned)list:0;list[11]=frame;list[13]=delay;resource.SetAsUnloadable();
  assert(data[6]==(data[2]?frame-delay:previous));assert(list[11]==frame && list[13]==delay);
 }
 puts("009fbf50_TEST PASS 8192 resource age, null list and wraparound cases");
}
