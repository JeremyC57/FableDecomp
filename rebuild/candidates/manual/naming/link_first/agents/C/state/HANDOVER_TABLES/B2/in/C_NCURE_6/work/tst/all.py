"""all.py [ROW..]: record, write tests/ROW.cpp, run it on the row's object; one process"""
import sys,os,re
R=sys.argv[1:];sys.argv=['x']
import tg,trim
from concurrent.futures import ThreadPoolExecutor
rows=R or [l.split('\t')[0] for l in open('../co.tsv') if l.split('\t')[1]=='TEST_NEEDED' and l[:8]!='0077d5b0']
def one(r):
    try:
        t=tg.run(r,tg.build(r));open(tg.N+f'rec/{r}.txt','w').write(t);L=t.split('\n')
        rec=[l[6:] for l in L if l.startswith('@@log ')];two=[l[6:] for l in L if l.startswith('@@two ')];ends=[l[7:] for l in L if l.startswith('@@ends ')]
        if len(rec)!=len(tg.SPEC[r]['cases']) or len(ends)!=2*len(rec):return r,'RECORD '+t[-600:]
        if t.split('\n@@log')[0].strip().find(' line ')>=0 or any(l and not l.startswith('@@') for l in L[:-2] if 'CHECK' in l):return r,'RECORD '+t[:600]
        if ' FAIL' in t:return r,'RECORD FAIL '+' '.join(l for l in L if l and not l.startswith('@@'))[:600]
        ends=list(zip(ends[::2],ends[1::2]));rec2=[x for x in rec for _ in(0,1)]
        if two!=rec2:return r,'TWO RUNS DIFFER '+next('case %d: %s || %s'%(i,x[max(0,k-80):k+120],y[max(0,k-80):k+120]) for i,(x,y) in enumerate(zip(rec2,two)) if x!=y for k in [next((k for k in range(min(len(x),len(y))) if x[k]!=y[k]),min(len(x),len(y)))])
        lack=[];seen=set();crash=set()
        for l in L:
            m=re.match(r'@@lack (\d+) (\d+) (\w+) (crash|\d+)(?: (.*))?$',l)
            if not m:continue
            if m[4]=='crash':crash.add(m[3])
            elif m[4]=='0' and m[3] not in seen:seen.add(m[3]);lack.append((int(m[1]),int(m[2]),m[5]))
            elif m[4]!='0':crash.add(m[3]+'!')
        if re.search(r'[^\x20-\x7e]',''.join(rec)):return r,'NOT PLAIN '+repr(re.search(r'.{60}[^\x20-\x7e]',''.join(rec))[0])
        s=trim.trim(tg.build(r,rec,ends,lack));open(tg.N+f'tests/{r}.cpp','w').write(s);q=tg.run(r,s)
        return r,('PASS' if len(q)<60 and 'FAIL' not in q else 'BAD '+q[:900])+' cases %d bytes %d longest %d ends %d lacks %d crash %s'%(len(rec),len(s),max(map(len,rec)),sum(len(e.split('@'))-1 for q in ends for e in q),len(lack),sorted(crash-seen))
    except (Exception,SystemExit) as e:return r,'ERROR %r'%e
if __name__=='__main__':
    if not R or len(R)>1: tg.tabs()
    for r in rows:print(*one(r),flush=True)
    print('ALLDONE')
