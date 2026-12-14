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
namespace NAnimationEvents {
class CFillEvents {
public:
    std::vector<std::pair<CCharString,float> >* Events;
    const CSymbolMap* EventSymbolMap;
    CFillEvents(std::vector<std::pair<CCharString,float> >& events,const CSymbolMap& symbols)
        : Events(&events), EventSymbolMap(&symbols) {}
    void operator()(const CEvent& event);
};
}
namespace std {
template<class Iterator, class Function> Function FABLE_FASTCALL for_each(Iterator, Iterator, Function);
}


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
template struct Access<&Manager::GetExtraEvents>;
Image<Manager> manager;
Image<List> output;
unsigned long id;
int stage;
}

namespace {
typedef NAnimationEvents::CEvent Event;
Event entries[32];
unsigned count;
}
namespace std {
template<> NAnimationEvents::CFillEvents FABLE_FASTCALL for_each(const Event* first,const Event* last,NAnimationEvents::CFillEvents fn)
{
    if(first!=entries || last!=entries+count || fn.Events!=reinterpret_cast<List*>(output.data) ||
       static_cast<const void*>(fn.EventSymbolMap)!=manager.data+8 || stage++!=0)++errors;
    return fn;
}
}
int main()
{
    typedef std::pair<unsigned long,CSmallVector<Event,32> > Entry;
    struct Cell {unsigned char data[sizeof(Entry)];} items[3];
    if(!collect||sizeof(Entry)!=12)return 1;
    for(int i=0;i<4096;++i) {
        count=i%33;stage=0;
        for(unsigned j=0;j<3;++j){
            unsigned key=2*j+1;
            memcpy(items[j].data,&key,4);
            store(items[j].data+4,entries);
            memcpy(items[j].data+8,&count,4);
        }
        unsigned length=i%4;
        id=(i/4)%9;
        store(manager.data+44,items);
        store(manager.data+48,items+length);
        store(manager.data+52,items+3);
        (reinterpret_cast<Manager*>(manager.data)->*collect)(id,*reinterpret_cast<List*>(output.data));
        if(errors || stage!=((id%2 && id<length*2)?1:0))return 2;
    }
    puts("006f9b50_TEST PASS");return 0;
}
