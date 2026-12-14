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


namespace {
template<class T> union Image { double alignment;unsigned char data[sizeof(T)]; };
void store(void* p,void* value) {memcpy(p,&value,4);}
int errors;
}

namespace {
typedef NAnimationEvents::CManager Manager;
typedef std::vector<std::pair<CCharString,float> > List;
Image<Manager> manager;
Image<List> output;
unsigned long id;
int stage;
}

void NAnimationEvents::CManager::GetEmbeddedEvents(unsigned long anim,List& out) const {
    if (anim!=id || &out!=reinterpret_cast<List*>(output.data) || stage++!=0 ||
        static_cast<const void*>(this)!=manager.data) ++errors;
}
void NAnimationEvents::CManager::GetExtraEvents(unsigned long anim,List& out) const {
    if (anim!=id || &out!=reinterpret_cast<List*>(output.data) || stage++!=1 ||
        static_cast<const void*>(this)!=manager.data) ++errors;
}
int main()
{
    for (int i=0;i<4096;++i) {
        manager.data[61]=i&1;
        stage=(i&1)?0:1;
        id=i*2654435761UL;
        reinterpret_cast<Manager*>(manager.data)->Manager::GetEvents(id,*reinterpret_cast<List*>(output.data));
        if(stage!=2 || errors) return 2;
    }
    puts("006f9bb0_TEST PASS");return 0;
}
