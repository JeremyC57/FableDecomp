#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSubtitledMessage.h"
#undef private
#undef protected
extern "C" void __fastcall CallSelected(std::vector<CSubtitledMessage>*,void*,CSubtitledMessage*,unsigned,const CSubtitledMessage&);
#pragma comment(linker, "/alternatename:@CallSelected@20=?_M_fill_insert@?$vector@VCSubtitledMessage@@V?$allocator@VCSubtitledMessage@@@std@@@std@@QAEXPAVCSubtitledMessage@@IABV3@@Z")


typedef std::vector<CSubtitledMessage> Messages;
static int copies,assignments,releases;
extern "C" CSubtitledMessage* __fastcall CopyMessage(CSubtitledMessage* dest,void*,const CSubtitledMessage& src){++copies;memcpy(dest,&src,sizeof(src));return dest;}
extern "C" CSubtitledMessage* __fastcall AssignMessage(CSubtitledMessage* dest,void*,const CSubtitledMessage& src){++assignments;memcpy(dest,&src,sizeof(src));return dest;}
extern "C" void __fastcall ReleaseMessage(CSubtitledMessage*,void*){++releases;}
#pragma comment(linker,"/alternatename:??0CSubtitledMessage@@QAE@ABV0@@Z=@CopyMessage@12")
#pragma comment(linker,"/alternatename:??4CSubtitledMessage@@QAEAAV0@ABV0@@Z=@AssignMessage@12")
#pragma comment(linker,"/alternatename:??1CSubtitledMessage@@QAE@XZ=@ReleaseMessage@8")
extern "C" const void* __fastcall AssignWord(void* a,void*,const void* b){memcpy(a,b,4);return a;}
#pragma comment(linker,"/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@AssignWord@12")
#pragma comment(linker,"/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignWord@12")
static void mark(void* element,unsigned char id){memset(element,0,sizeof(CSubtitledMessage));((unsigned char*)element)[4]=id;}
static void word(void* base,unsigned off,void* val){memcpy((char*)base+off,&val,4);}
int main(){
 for(int len=0;len<=4;++len)for(int spare=0;spare<=3;++spare)for(int at=0;at<=len;++at)for(int count=0;count<=4;++count)for(int alias=0;alias<(len?2:1);++alias){
 union{double align;unsigned char bytes[sizeof(Messages)];} vec;
 union{double align;unsigned char bytes[sizeof(CSubtitledMessage)];} value;
 mark(value.bytes,0xe9);Messages* v=(Messages*)vec.bytes;
 CSubtitledMessage* src=(CSubtitledMessage*)malloc((len+spare+1)*sizeof(CSubtitledMessage));for(int i=0;i<len;++i)mark(src+i,0x20+i);
 word(v,0,src);word(v,4,src+len);word(v,8,src+len+spare);copies=assignments=releases=0;int seed=alias?0x20+len-1:0xe9;
 CallSelected(v,0,src+at,count,alias?src[len-1]:*(CSubtitledMessage*)value.bytes);
 if(v->size()!=unsigned(len+count) || v->capacity()<v->size() || (count<=spare && v->begin()!=src) || (count>spare && v->begin()==src) || (!count && (copies || assignments || releases)))return 1;
 for(int j=0;j<len+count;++j){const int expected=j<at?0x20+j:j<at+count?seed:0x20+j-count;for(unsigned k=0;k<sizeof(CSubtitledMessage);++k) if(((unsigned char*)&(*v)[j])[k]!=(k==4?expected:0))return 2;}
 free(v->begin());
 }puts("0071a2f0_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ??0CCharString@@QAE@ABV0@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ??1CCharString@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=_UnusedActionBoundary1")