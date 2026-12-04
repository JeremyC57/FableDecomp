#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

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
typedef std::pair<float,CSubtitledMessage::CCameraTag> Value;typedef std::vector<Value> Vector;
extern "C" Vector* __fastcall CallSelected(Vector*,void*,const Vector&);
#pragma comment(linker, "/alternatename:@CallSelected@12=??0?$vector@U?$pair@MVCCameraTag@CSubtitledMessage@@@std@@V?$allocator@U?$pair@MVCCameraTag@CSubtitledMessage@@@std@@@2@@std@@QAE@ABV01@@Z")


static unsigned copies;
extern "C" void* __fastcall StringCopied(void* dst,void*,const void* src){++copies;memcpy(dst,src,4);return dst;}
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopied@12")
static void init(Vector* v,Value* p,unsigned n,unsigned cap){Value* words[3]={p,p+n,p+cap};memcpy(v,words,sizeof words);}
int main(){for(unsigned count=0;count<=8;++count)for(unsigned spare=0;spare<=4;++spare){union{double align;unsigned char b[sizeof(Vector)];} a,b;Vector* src=(Vector*)a.b;Vector* dst=(Vector*)b.b;Value* p=(Value*)malloc((1+count+spare)*sizeof(Value));for(unsigned i=0;i<count;++i){float key=float(i+1);memcpy(p+i,&key,4);for(unsigned j=4;j<sizeof(Value);++j)((unsigned char*)(p+i))[j]=(unsigned char)(23+i+j);}init(src,p,count,count+spare);memset(dst,0xbe,sizeof(*dst));copies=0;
 if(CallSelected(dst,0,*src)!=dst || dst->size()!=count || dst->capacity()!=count || src->size()!=count || src->capacity()!=count+spare || src->begin()!=p || (count?(dst->begin()==0 || dst->begin()==p):dst->begin()!=0) || copies!=0)return 1;
 for(unsigned k=0;k<count;++k)if(memcmp(&(*dst)[k],p+k,sizeof(Value)))return 2;
 free(dst->begin());free(p);}puts("004d08a0_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.