#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C3DMESHSTATS_UNPACKNAMES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/C3DMeshStats.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned crc(const char* x){unsigned h=0;for(;*x;++x){h^=(unsigned char)*x;for(int j=0;j<8;++j)h=(h>>1)^((h&1)?0xedb88320:0);}return h;}
static void sortTable(unsigned* words,unsigned count,unsigned stride){
 for(unsigned i=0;i<count;++i)for(unsigned j=i+1;j<count;++j)if(words[i*stride]>words[j*stride]){unsigned t=words[i*stride];words[i*stride]=words[j*stride];words[j*stride]=t;}
}
int main(){
 unsigned stats[31]={0},helpers[10*5]={0},dummies[10*14]={0};
 const char* keys[2][3]={{"Q_helper","R","Q_other"},{"Q_dummy","D","Q_last"}};
 char packed[256]={0};char* write=packed+2;
 for(int group=0;group<2;++group){if(group)*(unsigned short*)packed=(unsigned short)(write-packed);for(int i=0;i<3;++i){strcpy(write,keys[group][i]);write+=strlen(write)+1;}*write++=0;}
 C3DMeshStats* subject=reinterpret_cast<C3DMeshStats*>(stats);
 for(unsigned n=0;n<8192;++n){
  unsigned counts[2][3];for(int group=0;group<2;++group){unsigned* map=stats+(group?0x48:0x38)/4;unsigned* data=group?dummies:helpers;unsigned stride=group?14:5;unsigned total=0;
   for(int i=0;i<3;++i){counts[group][i]=(n/(i+1)+group+i)%4;for(unsigned k=0;k<counts[group][i];++k)data[(total++)*stride]=crc(keys[group][i]);}
   sortTable(data,total,stride);map[1]=(unsigned)data;map[2]=total;
  }
  stats[0x74/4]=(n%17)?(unsigned)packed:0;unsigned selectedGroup=n%2;bool once=(n/2)%2!=0;const char* prefix=(n/4)%3==1?"Q_":(n/4)%3==2?"ZZ":"";
  CCharString wanted(prefix,-1);std::vector<CCharString> out;
  if(!*prefix){if(selectedGroup)subject->GetAllDummyObjectNames(out,once);else subject->GetAllHelperPointNames(out,once);}
  else{if(selectedGroup)subject->GetDummyObjectNamesStartingWith(out,wanted,once);else subject->GetHelperPointNamesStartingWith(out,wanted,once);}
  unsigned cursor=0;
  if(stats[0x74/4])for(int i=0;i<3;++i){if(strncmp(keys[selectedGroup][i],prefix,strlen(prefix)))continue;unsigned count=once?1:counts[selectedGroup][i];
   while(count--){assert(cursor<out.size()&&!strcmp(out[cursor].GetAsCharArray(),keys[selectedGroup][i]));++cursor;}}
  assert(cursor==out.size());
 }
 puts("00a2ed10_TEST PASS 8192 packed dummy and helper name maps, filters, counted duplicates and empty buffers");
}
