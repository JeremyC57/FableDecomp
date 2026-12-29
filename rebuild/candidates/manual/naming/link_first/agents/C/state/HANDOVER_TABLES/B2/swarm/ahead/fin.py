# fin.py KIT : the exact EXPECTED_ADD.tsv from the measured moves of the trial pre-check, what changes against the present file, moves to an open or unverified state, descriptive lines at HEAD whose name no longer stands
import sys,re,os,json,collections
A='@S@/lanes/ahead/'; S=A[:-13+0]; K=sys.argv[1]; S='@S@/'; L=next(l.split()[1] for l in open(A+'kits.txt') if l.split()[0]==K); I=S+f'lanes/{L}/in/{K}/'; H='/home/user/FableDecomp/rebuild/'; D=A+'t/rebuild/candidates/manual/naming/link_first/agents/C/kits/'+K+'/'
trk=A+f'run/{K}/tracker.txt'; T=open(trk).read().splitlines() if os.path.exists(trk) else sys.exit(K+' no tracker.txt'); mv={q[1]:(q[2],q[4]) for q in (l.split('\t') for l in T) if q[0]=='MOVE'}
cur={l.split('\t')[0]:tuple(l.split('\t')[1:3]) for l in (open(I+'EXPECTED_ADD.tsv').read().splitlines() if os.path.exists(I+'EXPECTED_ADD.tsv') else []) if re.match('[0-9a-f]{8}\t',l)}
kf={l.split('\t')[0]:tuple(l.split('\t')[1:3]) for l in open(D+'EXPECTED_MOVES.tsv').read().splitlines()[1:]}; pred={x:v for x,v in kf.items() if x not in cur}
print('=====',K,'measured',len(mv),'in EXPECTED_ADD',len(cur),'| the build predicts by itself, rightly:',sum(mv.get(x)==v for x,v in pred.items()))
wr=[x for x,v in sorted(pred.items()) if mv.get(x)!=v]; print(' PREDICTED WRONGLY BY THE BUILD (goes out of EXPECTED_MOVES.tsv of the built kit, or takes the measured move by a line of EXPECTED_ADD)',len(wr)); [print('  x',x,*pred[x],'measured',*mv.get(x,('no move',)),sep='\t') for x in wr]
rem=sorted(x for x in cur if x not in mv); ch=sorted(x for x in cur if x in mv and mv[x]!=cur[x]); ad=sorted(x for x in mv if x not in cur and pred.get(x)!=mv[x])
print(' OUT',len(rem)); [print('  -',x,*cur[x],sep='\t') for x in rem]; print(' CHANGE',len(ch)); [print('  -',x,*cur[x],'  =>  ',x,*mv[x],sep='\t') for x in ch]; print(' ADD',len(ad)); [print('  +',x,*mv[x],sep='\t') for x in ad]
W=[(x,)+v for x,v in sorted(mv.items()) if v[1] in('agree_unverified','standin') or v[1].startswith('split') or v[1]=='-']; print(' TO AN OPEN OR UNVERIFIED STATE',len(W)); [print('  !',*w) for w in W]
print(*[l for l in T if l.startswith('addresses that gain')])
C=collections.defaultdict(set); N=lambda s:re.sub('A0x[0-9a-f]{8}','A0x',s)
for l in open(H+'oracles/reloc_bindings.tsv',errors='replace').read().splitlines()[1:]: q=l.split('\t'); C[q[1]].add(N(q[0]))
P0={k:set(v) for k,v in C.items()}
for l in open(D+'TABLE_CHANGES.tsv').read().splitlines()[1:]:
    q=l.split('\t'); C[q[2]].discard(N(q[1])) if q[0]=='delete' else C[q[2]].add(N(q[1]))
sf=json.load(open(A+f'kit_{K}.selfs.json'))['self']; d0={l.split('\t')[0]:l.split('\t')[1] for l in open(H+'oracles/descriptive_names.tsv')}; dk={l.split('\t')[1]:l.split('\t')[2] for l in open(D+'DESCRIPTIVE.tsv') if '\t' in l}
t={q[2] for q in (l.split('\t') for l in open(D+'TABLE_CHANGES.tsv').read().splitlines()[1:])}|set(sf); st=[]
for a in sorted(t):
    s=dk.get(a,d0.get(a))
    if s and a in d0 and a not in dk:
        names=C.get(a,set())|({N(sf[a][1])} if a in sf else set())
        if names and N(s) not in names: st.append((a,s,sorted(names)))
print(' DESCRIPTIVE LINES OF HEAD LEFT ON A NAME THAT GOES',len(st)); [print('  ~',a,s[:150],'| now',str(n)[:170]) for a,s,n in st]
