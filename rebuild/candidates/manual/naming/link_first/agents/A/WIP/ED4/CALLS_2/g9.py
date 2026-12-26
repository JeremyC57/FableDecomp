"""E4_CALLS_2, part 9: std::vector<CScriptThing> of the shared STL text instead of a row-local vector (destructor 0x008AC970)"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
D={'00d1cac0':'','00d20790':'#define FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE\n','00da0820':''}
for a in (sys.argv[1:] or ['00d20790','00da0820']):
    fresh(a); t,n=rd(path(a))
    m=re.compile(r'^struct CScriptThingVector \{.*?^\};.*?\n',re.S|re.M).search(t); assert m
    t=t[:m.start()]+D[a]+'#include "stlport/fable_containers.h"\n'+t[m.end():]
    t=re.compile(r'^inline void Destroy\(CScriptThing\*.*?^\}\n',re.S|re.M).sub('',t)
    t=t.replace('CScriptThingVector','std::vector<CScriptThing>')
    wr(path(a),t,n)
