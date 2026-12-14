#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_GRAPHIC_DUMMY_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#include "engine/CCRC.h"
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DMESHSTATS_GENERATORS
#define FABLE_RETAIL_C3DMESHSTATS_INITIALISEFROMFILEDATA
#define FABLE_RETAIL_C3DMESHOBJECT_DUMMY_PAIR_PASS24
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_C3DMESHSTATS_DUMMY_RANGE_END_PASS33
#include "engine/C3DMeshStats.h"
#include "engine/C3DMeshObject.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
static unsigned crc(const char* s){unsigned a=0;while(*s){a^=(unsigned char)*s++;for(unsigned k=0;k<8;++k)a=(a>>1)^((a&1)?0xedb88320:0);}return a;}
int main(){
 unsigned stats[31]={0},entries[24][14]={0},mesh[36]={0};
 C3DMeshStats* owner=reinterpret_cast<C3DMeshStats*>(stats);
 const char* keys[]={"ACTION","DUMMY","HOOK","","c","Z"};
 for(unsigned n=0;n<8192;++n) {
  unsigned key=crc(keys[(n/5)%6]),count=(n/7)%22;
  for(unsigned i=0;i<count;++i)entries[i][0]=crc(keys[(n+i*7+i/3)%6]);
  for(unsigned i=0;i<count;++i)for(unsigned k=i+1;k<count;++k)if(entries[i][0]>entries[k][0]){unsigned t=entries[i][0];entries[i][0]=entries[k][0];entries[k][0]=t;}
  stats[0x4c/4]=(unsigned)entries;stats[0x50/4]=count;
  unsigned first=0;while(first<count&&entries[first][0]<key)++first;unsigned last=first;while(last<count&&entries[last][0]==key)++last;
  mesh[2]=(unsigned)stats;CCharString str(keys[(n/5)%6],-1);assert(((C3DMeshObject*)mesh)->GetNoDummyObjects(str)==long(last-first));
 }
 puts("00a36480_TEST PASS 8192 sorted ranges with empty, missing, repeated and present packed keys");
}
