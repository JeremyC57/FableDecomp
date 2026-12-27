import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
for a in ('004b3060','004b3260','004b33e0','004b35e0'):
    t,n=rd(path(a)); s='#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // the copy of _Rb_global<bool>::_M_increment equals 0x004292C0\n'
    if s not in t: t=t.replace('#define FABLE_RETAIL_STLP_MAP\n',s+'#define FABLE_RETAIL_STLP_MAP\n',1); assert s in t,a; wr(path(a),t,n)
t,n=rd(path('0064a3c7')); s='#include "stlport/fable_containers.h"               // list<long>::push_front 0x00655ECE\n'
d='namespace std { template<> void list<long>::push_front(const long& value); }   // only declared: the row calls it\n'
if d not in t: assert s in t; t=t.replace(s,s+d); wr(path('0064a3c7'),t,n)
t,n=rd(path('0065c36e')); d='''namespace std {
template<> list<CIntelligentPointer<CThingAICreature> >::list(const list<CIntelligentPointer<CThingAICreature> >& other);   // only declared: the row calls 0x00519420
}
'''
if d not in t:
    i=t.index('class CTCVillage'); t=t[:i]+d+'\n'+t[i:]; wr(path('0065c36e'),t,n)
g='0066cb00'; t,n=rd(path(g)); t=t.replace('    virtual void v00();\n    ~CSurface() { Uninitialise(); }\n','    virtual ~CSurface() { Uninitialise(); }\n'); wr(path(g),t,n)
