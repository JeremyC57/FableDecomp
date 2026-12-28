from cin4 import *
ALL=(2,3,4,5,6)
def o(refs='ODBC',ct=0,spec=ALL,da=1,cona=0,**k):
    t=v(refs.replace('O',''),ct=ct,spec=spec,da=da,**k)
    t=one(t,'#include "engine/CIsThingAlive.h"\n','#include "engine/CIsThingAlive.h"\n#include "engine/CIsThingConscious.h"\n')
    t=one(t,'#define FABLE_RETAIL_CINEMA_ORIGINAL_BODY_PASS31\n','#define FABLE_RETAIL_OPINION_MAN_PASS33\n#define FABLE_RETAIL_CINEMA_ORIGINAL_BODY_PASS31\n')
    if cona: t=one(t,'#define FABLE_RETAIL_PHASE1_ARCHER_PASS26\n','inline NScript::CIsThingConscious::~CIsThingConscious() { }\n#define FABLE_RETAIL_PHASE1_ARCHER_PASS26\n')
    ls=t.split('\n'); i=[n for n,l in enumerate(ls) if re.match(r'(CinemaAllocator Get|CCountedPointer<CEntityScriptBase> \(FABLE_FASTCALL \*GetDragon)',l)]
    ls.insert(i[0]+refs.index('O') if i else 0,'CinemaAllocator GetOpinionManAllocator() { return &CinemaScript::COpinionMan::Alloc; }'); return '\n'.join(ls)
if __name__=='__main__':
    V={}
    for r in('ODBC','DOBC','DBOC','DBCO'): V[r+'_all']=o(r)
    V['ODB']=o('ODB'); V['ODB_ct']=o('ODB',ct=1,spec=()); V['ODBC_ct']=o('ODBC',ct=1,spec=()); V['ODBC_all_cona']=o('ODBC',cona=1); V['ODBC_ct_cona']=o('ODBC',ct=1,spec=(),cona=1); V['ODBC_noct']=o('ODBC',spec=())
    crep([(n,t,F0) for n,t in V.items()])
