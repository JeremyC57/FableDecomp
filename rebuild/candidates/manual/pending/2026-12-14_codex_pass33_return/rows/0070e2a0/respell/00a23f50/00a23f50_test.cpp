#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
class CBankFileAsyncData {public:bool ready;bool IsFinished()const;};
class C3DAnimationInfo {public:bool IsLoaded()const;};
static unsigned queries;
#ifndef FABLE_TEST_WITH_NATIVE_ASYNC_TASK
inline bool CBankFileAsyncData::IsFinished()const{++queries;return ready;}
#endif
int main(){
   unsigned cases=0;CBankFileAsyncData task;
   for(unsigned i=0;i<8192;++i){
       unsigned long animation[10],data[15],original[10];
       memset(animation,0x19,sizeof(animation));memset(data,0x37,sizeof(data));
       bool exists=(i&1)!=0,decoded=(i&2)!=0,stream=(i&4)!=0;task.ready=(i&8)!=0;
       animation[3]=exists?reinterpret_cast<unsigned long>(data):0;
       data[10]=decoded?reinterpret_cast<unsigned long>(original):0;
       data[12]=stream?reinterpret_cast<unsigned long>(&task):0;
       if(task.IsFinished()!=task.ready)return 1;
       memcpy(original,animation,sizeof(animation));queries=0;
       bool loaded=reinterpret_cast<const C3DAnimationInfo*>(animation)->IsLoaded();
       if(loaded!=(exists&&(decoded||(stream&&task.ready)))||queries!=unsigned(exists&&!decoded&&stream)||memcmp(original,animation,sizeof(animation)))return 1;
       ++cases;
   }
   printf("00a23f50_TEST PASS %u decoded and asynchronous animation loads\n",cases);return 0;
}
