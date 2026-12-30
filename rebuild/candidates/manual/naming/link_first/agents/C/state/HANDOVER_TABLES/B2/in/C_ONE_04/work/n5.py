"""n5.py: rows that join after the first pre-check, because their objects hold a copy under a name that the kit takes away (runs n1 to n4 before)"""
from n4 import *
def J(a,*subs):
    t=text(W+src(a)).replace('\r','')
    for o,n in subs: assert o in t,(a,o); t=t.replace(o,n)
    q=ST+src(a); os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t)
J('00ed4420',('GetTimeOfDayFraction','GetAngleBasedOnTimeOfDay'))
J('00becba0',('#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33\n',''),('__uninitialized_copy (both const and non-const source)','__uninitialized_copy'))
