"""tohdr2.py: second try for the 'no' rows of tohdr.tsv whose own name changes: the row's stand-in stays, the member moves to the shared header's class (selfmem); second: several local
definitions of one class go together"""
import sys; sys.path[:0]=['.','pylib']
from tohdr import *
import hdrgain_f as HF
OUT=ME+'/data/tohdr.tsv'; R_=tsv(OUT); T0=time.time()
for r in R_:
    if r['verdict']!='no' or r['note'].startswith('2nd') or time.time()-T0>float(sys.argv[1]): continue
    a=r['row']; T=run.tasks(a); rel='rebuild/src/compiled/'+ent[a]['Source'].replace('\\','/'); t0=open(path(ent[a]['Source']),encoding='latin1',newline='').read().replace('\r\n','\n'); n='-'
    try:
        if T[0][0]=='self' and '??$' not in T[0][2]:
            t,o,opt=selfmem.selfmem(t0,T[0][1],T[0][2],run.DM,run.isns,bb.OV,a); v=('none','')
            for w in range(3 if opt else 1):
                if opt and not selfmem.write_optins(opt,bb.OV,ME,rel,w): break
                v=run.prove_(a,t,T[:1])
                if v[0]=='PROVEN': break
            if v[0]!='PROVEN' and opt: selfmem.drop_optins(opt,bb.OV)
            for s,X,P,h in T[1:] if v[0]=='PROVEN' else []:
                t=bb.reb(rel,t,[(X,P)],h,run.coffu.flags_of(ent[a]))[0]
            if v[0]=='PROVEN' and len(T)>1: v=run.prove_(a,t,T)
            n=v[0]+' '+v[1][:200]
            if v[0]=='PROVEN' and not HF.gain(a,t): r['verdict']='OK'; open(ME+'/proven/%s.cpp'%a,'w',encoding='latin1',newline='').write(t)
    except Exception as e: n=repr(e)[:200]
    r['note']='2nd: '+n.replace('\n',' ').replace('\t',' ')+' || '+r['note']; print(a,r['verdict'],n[:160])
open(OUT,'w').write('row\tverdict\tclasses\tnote\n'+''.join('\t'.join(r[k] for k in('row','verdict','classes','note'))+'\n' for r in R_))
