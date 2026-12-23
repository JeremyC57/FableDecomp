"""kits.py: input for respell_batch.py from the proven patches: respell/KIT.tsv (one line per home), respell/HAND.tsv (owner old new target per edited row), KITS.tsv (rows and homes
that must go into one kit: connected through homes whose own name changes), extra FOR_OTHERS lines (held rows that bind a home whose name changes)"""
import sys,glob; sys.path[:0]=['.','pylib']
from base import *; import entries as EN
D,FX,R=EN.D,EN.FX,EN.R; wrote={os.path.basename(p)[:-6] for p in glob.glob(ME+'/blocks/rows/*.patch')}
os.makedirs(ME+'/respell',exist_ok=True); par={}
def find(x):
    par.setdefault(x,x)
    while par[x]!=x: x=par[x]
    return x
H=set(); byhome=collections.defaultdict(set)
for a in wrote:
    for t in R[a]['tasks'].split(' '):
        m=re.match(r'(self|use):(\w{8}):(.*)',t)
        if not m: continue
        s,h,x=m.groups()
        if '%s: '%h in R[a]['note'] and R[a]['verdict']!='PROVEN': continue
        old=FX[a][0] if s=='self' else x; H.add((a,old,D[h]['P'],h)); byhome[h].add((s,a))
sc={h for h in byhome if any(s=='self' for s,a in byhome[h])}
for h in byhome:
    for s,a in byhome[h]:
        find(a)
        if h in sc: par[find(a)]=find(h)
for h in wrote:
    if h in EN.SDD and EN.SDD[h]['includes'] in wrote: par[find(h)]=find(EN.SDD[h]['includes'])
open(ME+'/respell/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(z)+'\n' for z in sorted(H) if z[1]!=z[2]))
open(ME+'/respell/KIT.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'+''.join('\t'.join([h,'C7',('self' if h in sc else 'use'),D[h]['side'],'hand',D[h]['P'],' '.join(sorted({a for s,a in byhome[h]})),''])+'\n' for h in sorted(byhome)))
K=collections.defaultdict(set)
for a in wrote: K[find(a)].add(a)
callers=EN.callers; held=[]; miss={}
for h in sc:
    for c in set(callers.get(h,{})):
        if c==h or c in wrote: continue
        f=FX.get(c)
        if claim(c) and any(e['name_used']==D[h]['P'] and c in e['rows_that_use_it'].split() for e in IN): continue      # binds the new name already
        if claim(c): held.append((c,h)); miss.setdefault(find(h),set()).add(c+'(held)')
        elif f and any(int(h,16) in t and s!=D[h]['P'] for s,t in f[1].items()): miss.setdefault(find(h),set()).add(c+'(by hand)')
L=sorted(K.items(),key=lambda kv:(bool(miss.get(kv[0])),-len(kv[1])))
open(ME+'/KITS.tsv','w').write('kit\trows\thomes_renamed\tstill_binding_the_old_name\trows_list\n'+''.join('\t'.join([str(i),str(len(v)),' '.join(sorted(v&sc)),' '.join(sorted(miss.get(k,()))),' '.join(sorted(v))])+'\n' for i,(k,v) in enumerate(L,1)))
F=open(ME+'/FOR_OTHERS.tsv').read()
with open(ME+'/FOR_OTHERS.tsv','a') as f:
    for c,h in sorted(set(held)):
        if not re.search(r'^%s\t\w+\t%s\t'%(c,h),F,re.M):
            f.write('\t'.join([c,claim(c),h,'(its present name for the home)',D[h]['P'],'not an entry: this held row also calls the home, whose own name changes in C7\'s patches; it must bind the new name in the same kit or later'])+'\n')
print(len(H),'pairs',len(byhome),'homes',len(L),'kits; ready',sum(not miss.get(k) for k,v in L),'largest',[len(v) for k,v in L][:8],'held binders',len(set(held)),'waiting',{k:sorted(v)[:4] for k,v in list(miss.items())[:12]})
Q=[('00a47ef0, 00a61d20','~_List_base<T> v. ~list<T>: each has one copy in its unit, so the twin order says nothing; I kept ~_List_base<T> (descriptive), the spelling of the landed siblings','accept, or find a caller in source form that needs ~list'),
('009f0c40','not an entry: lower twin of 009f0e30, landed with CUnproven placeholders; by the corrected rule it is std::_Rb_tree<CCharString,pair<const CCharString,unsigned long>,..>::erase(iterator)','take it into the kit of 009f0e30 (blocks/rows/009f0e30.patch shows the recipe)'),
('31 rows in blocks/rows_header_stop','names proven, but the new text needs a nested or changed class (e.g. CVsyncCallbackTimer::CPendingQuery) whose shared header lacks it, so the row models the class locally and the landing gate refuses it','proposal: allow the nested class declaration as an add-only opt-in in the shared header, as done for methods')]
with open(ME+'/OPEN.tsv','w') as f:
    f.write('subject\tquestion\tproposal_or_what_settles_it\n'+''.join('\t'.join(q)+'\n' for q in Q))
