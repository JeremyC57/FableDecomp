#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CManager.h"
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/C3DAnimationStats.h"

#include "engine/CMeshDataBank.h"


namespace {
template<class T> union Image { double alignment;unsigned char data[sizeof(T)]; };
void store(void* p,void* value) {memcpy(p,&value,4);}
int errors;
}

namespace {
typedef NAnimationEvents::CManager Manager;
typedef std::vector<std::pair<CCharString,float> > List;
typedef void (Manager::*Collect)(unsigned long,List&) const;
Collect collect;
template<Collect function> struct Access {
    struct Init { Init() {collect=function;} };
    static Init init;
};
template<Collect function> typename Access<function>::Init Access<function>::init;
template struct Access<&Manager::GetEmbeddedEvents>;
Image<Manager> manager;
Image<List> output;
unsigned long id;
int stage;
}

namespace {
Image<CMeshDataBank> bank;
Image<C3DAnimationInfo> info;
Image<C3DAnimationStats> stats;
CCPPointerInfo* current;
unsigned refs;
void FABLE_FASTCALL release(void* ptr) {
    if(stage++!=3 || ptr!=stats.data)++errors;
}
}
const C3DAnimationInfo* CMeshDataBank::PeekAnimation(unsigned long anim) const {
    if (stage++!=0 || id!=anim || static_cast<const void*>(this)!=bank.data)++errors;
    return reinterpret_cast<C3DAnimationInfo*>(info.data);
}
CCountedPointer<const C3DAnimationStats> C3DAnimationInfo::GetAnimationStats() const {
    if (stage++!=1 || static_cast<const void*>(this)!=info.data)++errors;
    CCountedPointer<const C3DAnimationStats> result;
    result.Data=reinterpret_cast<C3DAnimationStats*>(stats.data);
    current=refs?new CCPPointerInfo(refs,release,stats.data):0;
    result.Info=current;
    return result;
}
void C3DAnimationStats::GetAllEvents(List& out) const {
    if(stage++!=2 || static_cast<const void*>(this)!=stats.data ||
       &out!=reinterpret_cast<List*>(output.data) || (current && current->RefCount!=refs))++errors;
}
int main()
{
    store(manager.data+4,bank.data);
    if(!collect)return 1;
    for(int i=0;i<4096;++i){
        id=i*2654435761UL; refs=i%7; stage=0;
        (reinterpret_cast<Manager*>(manager.data)->*collect)(id,*reinterpret_cast<List*>(output.data));
        if(stage!=(refs==1?4:3) || errors)return 2;
        if(refs>1){if(current->RefCount!=refs-1)return 3;delete current;}
    }
    puts("006f91e0_TEST PASS");return 0;
}
