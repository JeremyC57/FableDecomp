#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CCHARSTRING
#include "fable_compiler.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/CResourceList.h"
#include "engine/C3DAnimation2.h"

namespace {
template<class T> union Image { double alignment;unsigned char data[sizeof(T)]; };
void store(void* p,void* value) {memcpy(p,&value,4);}
int errors;
}

namespace {
Image<C3DAnimationInfo> info;
Image<C3DAnimationInfo::CAnimationData> resource;
Image<C3DAnimation2> animation;
Image<CResourceList> chain;
unsigned stage,touches;
CCPPointerInfo* counter;
void FABLE_FASTCALL unexpected(void*) {abort();}
void populate() {
    store(resource.data+40,animation.data);
    store(resource.data+44,counter);
}
}
void C3DAnimationInfo::BeginLoading(bool sync) const
{
    if (!sync || stage!=0 || static_cast<const void*>(this)!=info.data)++errors;
    stage=1;
    store(info.data+12,resource.data);
}
void CResource::RemoveFromResourceList()
{
    if (stage!=1 || static_cast<void*>(this)!=resource.data)++errors;
    stage=2;
}
void C3DAnimationInfo::CAnimationData::BuildSharedAnimation()
{
    if (stage!=2 || static_cast<void*>(this)!=resource.data)++errors;
    stage=3;
    populate();
}
void CResource::ListRemove() {
    if(stage!=3 || touches++) ++errors;
}
void CResource::ListInsert(CResource* prev,CResource* next) {
    if(touches++!=1 || static_cast<void*>(prev)!=animation.data ||
       static_cast<void*>(next)!=chain.data+4) ++errors;
}
int main()
{
    store(chain.data+16,animation.data);
    for (unsigned i=0;i<4096;++i) {
        unsigned path=i%4;
        unsigned long frame=i+1;
        memset(resource.data,0,sizeof(resource.data));
        store(info.data+12,path ? resource.data : 0);
        store(resource.data+8,(i&4)?chain.data:0);
        memcpy(chain.data+44,&frame,4);
        if (i&8) memcpy(resource.data+24,&frame,4);
        if(path==2) store(resource.data+48,animation.data);
        stage=path==3?3:path==2?1:0;
        touches=0;
        counter=(i&16)?new CCPPointerInfo(2,unexpected,animation.data):0;
        if(path==3) populate();
        {
            CCountedPointer<const C3DAnimationStats> value=reinterpret_cast<C3DAnimationInfo*>(info.data)->GetAnimationStats();
            if (static_cast<const void*>(value.Data)!=animation.data || value.Info!=counter ||
                (counter && counter->RefCount!=3))return 1;
        }
        if(stage!=3 || touches!=((i&12)==4?2:0) || errors) return 2;
        unsigned long after;
        memcpy(&after,resource.data+24,4);
        if (after != ((i&12)?frame:0)) return 3;
        if(counter && counter->RefCount!=2)return 4;
        delete counter;
    }
    puts("00a269c0_TEST PASS");
    return 0;
}
