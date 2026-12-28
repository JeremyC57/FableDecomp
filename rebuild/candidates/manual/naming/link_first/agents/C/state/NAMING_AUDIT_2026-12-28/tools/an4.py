exec(open('/tmp/claude-0/s/912842151751/scratchpad/tmp1/na/an.py').read().split('import random;')[0].replace('print(','(lambda *a,**k:None)('))
import builtins,glob;pr=builtins.print
# fresh sample
F=S+'/tmp1/na/fresh/';same=dif=0;dl=[]
for f in os.listdir(F):
    o=S+'/census/cache/'+f
    x=lambda p:sorted(AN.sub('?A0x',l) for l in open(p).read().splitlines())
    if x(F+f)==x(o): same+=1
    else: dif+=1;dl.append((f[:8],list(set(x(F+f))^set(x(o)))[:2]))
pr('fresh sample same',same,'different',dif,dl[:4])
ok=('pdb','lib','std','pdb-placed')
CAT=collections.Counter();RW=collections.defaultdict(set)
SC=re.compile(r'^_\$[ES]\d+$')
for t in bad:
    h=self_[t];u={s:c for s,c in P[t].items() if s!=h};eh=ev(h,t);best=[s for s in u if ev(s,t) in('pdb','lib')]
    if eh in('pdb','lib','pdb-placed'): k='1 home name proven: correct the users'
    elif best: k='2 a user has the PDB name: correct the home row'
    elif eh=='std': k='3 STLport/compiler function: users follow the home row'
    elif eh=='desc': k='4 home has a listed best-guess name: users follow'
    else: k='5 neither side has a proven name: decide, then both'
    CAT[k]+=1;[RW[k].update(c) for c in u.values()]
    if k[0] in '25': RW[k].add(t)
for k in sorted(CAT): pr(k,CAT[k],'addresses',len(RW[k]),'rows')
D2=[t for t in P if t not in R and len(P[t])>1];k='6 global data with several names';dr=set()
for t in D2:
    d=P[t];b=max(d,key=lambda s:(ev(s,t)=='pdb',len(d[s])))
    for s,c in d.items():
        if s!=b: dr|=c
pr(k,len(D2),'addresses',len(dr),'rows', 'with a PDB name in use',sum(any(ev(s,t)=='pdb' for s in P[t]) for t in D2));RW[k]=dr
nt=[l.split('\t') for l in open(W+'/rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-28/NAMES.tsv').read().splitlines()[1:]]
v=set();va=set();still=0
for x in nt:
    hname=self_.get(x[2].lower().zfill(8));
    if hname and hname!=N(x[1]): still+=1;v|=set(x[4].split(','));va.add(x[2])
pr('7 class table slots under another name still',still,'of',len(nt),'functions',len(va),'rows',len(v),'of these functions not in 1-5:',len(va-set(bad)));RW['7']=v
# single, consistent but not a good name
al=set(P)|set(self_);one=collections.defaultdict(list)
for t in al:
    ns=set(P.get(t,{}))|({self_[t]} if t in self_ else set())
    if len(ns)==1: s=next(iter(ns));one[ev(s,t)].append((t,s))
pl=[(t,s) for t,s in one['standin']];pr('8 one name, placeholder: functions',sum(t in R for t,s in pl),'data',sum(t not in R for t,s in pl))
un=one['unproven'];cE=[x for x in un if SC.match(x[1])];
ph=collections.defaultdict(set)
for s in pdb: ph[head(s)].add(s)
rest=[x for x in un if not SC.match(x[1])]
near=[x for x in rest if x[1].startswith('?') and head(x[1]) in ph]
pr('9 one name, no source noted: total',len(un),'compiler start-up names (fine)',len(cE),'| near a PDB name (other types/const)',len(near),'| no PDB evidence and not listed: functions',sum(t in R for t,s in rest)-sum(t in R for t,s in near),'data',sum(t not in R for t,s in rest)-sum(t not in R for t,s in near))
g=one['gen'];pr('10 generated name_<address>',len(g),'functions',sum(t in R for t,s in g))
RW['8']={t for t,s in pl if t in R}|{r for t,s in pl for c in P.get(t,{}).values() for r in c};RW['9']={t for t,s in rest if t in R}|{r for t,s in near for c in P.get(t,{}).values() for r in c};RW['10']={t for t,s in g if t in R}
sh={s:v for s,v in c1.items() if not SC.match(s) and '?A0x' not in s and ev(s,sorted(v)[0])!='lib'};pr('11 one name on several functions',len(sh),'names',sum(map(len,sh.values())),'rows, with a PDB name',sum(ev(s,sorted(v)[0])=='pdb' for s,v in sh.items()));RW['11']=set().union(*sh.values())
vt={s:v for s,v in c2.items() if s not in c1 and '?A0x' not in s and not s.startswith('_')};pr('12 other names used for several addresses',len(vt),[s[:50] for s in vt][:20])
c=set().union(*[RW[k] for k in RW if k[0] in '1234567' and k[:2] not in('10','11')]);pr('rows to touch for one-name-everywhere (1-7)',len(c),'| with 8-11 too',len(set().union(*RW.values())))
good=sum(len(one[k]) for k in ('pdb','lib','std','pdb-placed'))+len(cE);pr('SUMMARY addresses',len(al),'proven+consistent',good,'best guess listed+consistent',len(one['desc']),'several names',len(al)-sum(map(len,one.values())))
f2=[t for t in al if t in R];pr('functions among them',len(f2),'several names',sum(t in bad for t in f2))
json={k:sorted(v) for k,v in RW.items()};pickle.dump(json,open(S+'/tmp1/na/RW.pkl','wb'))
# claims
