#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANKENTRY_LODINFO_FRIEND
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILE_ENTRYSYMBOL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_C3DMESHSTATS_MESHGENERATORS
#define FABLE_RETAIL_C3DMESH2_HELPERPOINTS
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_C3DPRIMITIVE2_UPLOADBUFFERS
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_C3DMESHINFO_GETMESHSTATS
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_C3DMESHINFO_LOADSTATS
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_CMESHDATABANK_GETANIMATIONMANAGER
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_C3DMESHOBJECT_DUMMY_PAIR_PASS24
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_CRESOURCE_SET_AS_UNLOADABLE_PASS33
#define FABLE_RETAIL_C3DMESHLODINFO_STATS_ACCESS_PASS33
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshLODInfo.h"
#include "engine/CResourceList.h"
#include "engine/C3DMeshInfo.h"
#include "fable_string.h"
void __fastcall DisplayProgress(const CCharString&,bool,float,bool);
#include <stdio.h>
#include <string.h>
#include <assert.h>
static unsigned info[28],slots[8],data[9],lod[4][13],file[24],stats[4][34],ref[4][3];
static unsigned mode,loadCalls,waitCalls,progressCalls,built,deleted,active,index,scenario;
struct NativeSlots{
 virtual void destroy()const{
  assert(this==(const void*)lod[active]);++deleted;active=3;data[6]=(unsigned)lod[3];
 }
 virtual void build()const{
  assert(this==(const void*)lod[active]);++built;
  lod[active][7]=(unsigned)stats[active];lod[active][8]=(unsigned)ref[active];
 }
};
static NativeSlots ops;
inline void C3DMeshInfo::BeginLoadingStats(bool high)const{
 assert((const void*)this==info&&high);++loadCalls;info[3]=(unsigned)data;data[6]=(unsigned)lod[active];
}
inline bool CBankFileAsyncData::WaitUntilFinished(){assert((void*)this==file);++waitCalls;return true;}
inline void __fastcall DisplayProgress(const CCharString& text,bool flag,float fraction,bool second){
 assert(!strcmp(text.GetAsCharArray(),"Asset Wait: Mesh Stats")&&!flag&&fraction==-1&&!second);++progressCalls;
}
static void emitServices(){
 ((C3DMeshInfo*)info)->BeginLoadingStats(true);((CBankFileAsyncData*)file)->WaitUntilFinished();
 CCharString text("Asset Wait: Mesh Stats",-1);DisplayProgress(text,false,-1,false);
}
int main(){
 emitServices();
 unsigned* vt=*(unsigned**)&ops;slots[1]=vt[0];slots[5]=vt[1];
 for(scenario=0;scenario<8192;++scenario){
  memset(info,0,sizeof(info));memset(data,0,sizeof(data));memset(lod,0,sizeof(lod));mode=scenario%8;index=(scenario/8)%3;
  loadCalls=waitCalls=progressCalls=built=deleted=0;active=index;
  for(unsigned k=0;k<4;++k){lod[k][0]=(unsigned)slots;lod[k][1]=8;lod[k][9]=(unsigned)file;
   ref[k][0]=32;ref[k][2]=(unsigned)stats[k];info[20+k]=1;}
  if(mode!=2)info[3]=(unsigned)data;
  if(mode==0||mode==3||mode==6)data[6]=(unsigned)lod[index];
  if(mode==1||mode==4||mode==7)data[2+index]=(unsigned)lod[index];
  if(mode==0||mode==1){lod[index][7]=(unsigned)stats[index];lod[index][8]=(unsigned)ref[index];}
  if(mode>=6)lod[index][1]=0;
  {CCountedPointer<const C3DMeshStats> result=((const C3DMeshInfo*)info)->GetMeshStats();
   assert(result.Data==(void*)stats[active]&&result.Info==(void*)ref[active]&&ref[active][0]==33);
   assert(loadCalls==(unsigned(mode==2||mode==5)+unsigned(mode>=6)));
   assert(waitCalls==(unsigned(mode>=2)+unsigned(mode>=6))&&built==waitCalls&&deleted==unsigned(mode>=6));
   assert(progressCalls==unsigned(mode>=2)&&(((unsigned char*)lod[active])[0x31]!=0)==bool(mode!=0));
  }
  assert(ref[active][0]==32);
 }
 puts("00a25530_TEST PASS 8192 loaded slots and LODs, synchronous loads, replacement resources and counted lifetimes");
}
