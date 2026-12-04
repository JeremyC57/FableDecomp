#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"
#undef private
#undef protected
typedef std::pair<float,CSubtitledMessage::CCameraTag> Value;
typedef std::vector<Value> Vector;
extern "C" Value* __fastcall CallSelected(const Value*,const Value*,Value*,const std::__false_type&);
#pragma comment(linker,"/alternatename:@CallSelected@16=??$__uninitialized_copy@PBU?$pair@MVCCameraTag@CSubtitledMessage@@@std@@PAU12@@std@@YIPAU?$pair@MVCCameraTag@CSubtitledMessage@@@0@PBU10@0PAU10@ABU__false_type@0@@Z")


extern "C" void* __fastcall CopyString(void* dest,void*,const void* src){memcpy(dest,src,4);return dest;}
extern "C" void __fastcall ReleaseString(void*,void*){}
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker,"/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@CopyString@12")
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=@ReleaseString@8")
static void fillValue(Value* v,int seed){float key=float(seed)/4.0f;memcpy(v,&key,4);for(unsigned i=4;i<sizeof(Value);++i)((unsigned char*)v)[i]=(unsigned char)(seed+i);}
static bool same(const Value& a,int seed){union {double align;unsigned char b[sizeof(Value)];} expected;fillValue((Value*)expected.b,seed);return memcmp(&a,expected.b,sizeof(Value))==0;}

int main(){for(int count=0;count<=6;++count) for(int start=0;start<4;++start){
 union {double align;unsigned char b[10*sizeof(Value)];} source,destination;Value* src=(Value*)source.b;Value* out=(Value*)destination.b;for(int i=0;i<10;++i)fillValue(src+i,i+11);memset(out,0xec,sizeof(destination.b));
 std::__false_type tag;Value* end=CallSelected(src+start,src+start+count,out+1,tag);if(end!=out+1+count)return 1;for(int j=0;j<10;++j){if(j>=1 && j<1+count){if(!same(out[j],start+j+10))return 2;}else for(unsigned k=0;k<sizeof(Value);++k)if(((unsigned char*)(out+j))[k]!=0xec)return 3;if(!same(src[j],j+11))return 4;}
 }puts("004cfac0_TEST PASS 5");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.