"""descunw.py KIT... [write]: rows of a kit (pt list) whose HEAD line in descriptive_names.tsv spells a name that the kit's HAND.tsv changes and that have no line in the kit's DESCRIPTIVE.tsv (unwind rows above all). write: adds a replace line"""
import os,sys,re
L=os.environ['L']; S=os.environ['S']; a=sys.argv[1:]; w='write' in a
hd={}
for l in open(S+'/wt_coord/rebuild/oracles/descriptive_names.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t'); hd.setdefault(q[0],[]).append(q)
for k in [x for x in a if x!='write']:
    pt=[l.strip() for l in open(L+'/pm/pt_%s.lst'%k) if l.strip()]; D=L+'/k/%s/DESCRIPTIVE.tsv'%k; have={(q[1]) for q in (l.split('\t') for l in open(D)) if len(q)>2}
    ren={}
    for l in open(L+'/k/%s/HAND.tsv'%k):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[1]!=q[2] and q[3]!='-' and q[0]==q[3]: ren[q[1]]=(q[2],q[3])
    n=0
    for r in pt:
        for q in hd.get(r,[]):
            if q[1] in ren and r not in have:
                n+=1; new,par=ren[q[1]]; line='replace\t%s\t%s\t%s\tEH unwind code of 0x%s, carries the name of its parent; the basis of the name stands in the line of the parent; was:%s'%(r,new,q[2],par.upper(),q[1]); print(k,line[:200])
                if w: open(D,'a').write(('' if open(D).read().endswith('\n') else '\n')+line+'\n')
    print(k,'missing',n)
