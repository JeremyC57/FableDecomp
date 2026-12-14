#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE
#include "engine/CIntelligentPointer.h"
#include <cassert>
#include <cstdio>
#include <new>
class CThing;
struct Watch{void* p;unsigned refs;};
static unsigned starts,ends,access,sets;
inline CBaseIntelligentPointer::CBaseIntelligentPointer(){reinterpret_cast<Watch**>(this)[1]=0;++starts;}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer(){Watch* w=reinterpret_cast<Watch**>(this)[1];if(w)--w->refs;++ends;}
inline CBaseObject* CBaseIntelligentPointer::GetPItem()const{++access;Watch* w=reinterpret_cast<Watch*const*>(this)[1];return w?static_cast<CBaseObject*>(w->p):0;}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* p){++sets;Watch* w=p?reinterpret_cast<Watch**>(p)[1]:0;if(w)++w->refs;reinterpret_cast<Watch**>(this)[1]=w;}
int main(){
    {CBaseIntelligentPointer p;assert(!p.GetPItem());p.SetPItem(0);}
    starts=ends=access=sets=0;
    for(unsigned i=0;i<4096;++i){
        unsigned long input[2]={0},out[2]={0},obj[2]={0};Watch item={obj,5};
        obj[1]=reinterpret_cast<unsigned long>(&item);bool present=(i%3)!=0;
        input[1]=present?reinterpret_cast<unsigned long>(&item):0;
        const CIntelligentPointer<CThing>& source=*reinterpret_cast<const CIntelligentPointer<CThing>*>(input);
        CIntelligentPointer<CThing>* p=new(out) CIntelligentPointer<CThing>(source);
        assert(out[0] && out[1]==input[1] && item.refs==5+unsigned(present));p->~CIntelligentPointer<CThing>();
        assert(item.refs==5 && starts==i+1 && ends==starts && access==starts && sets==starts);
    }
    printf("004a9730_TEST PASS 4096 intelligent pointer copies\n");return 0;
}
