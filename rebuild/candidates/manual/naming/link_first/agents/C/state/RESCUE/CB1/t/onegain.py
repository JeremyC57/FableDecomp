"""onegain.py KIT [BASEKIT...]: addresses that have more names after the kit than before (estimate from HAND.tsv, the self names and reloc_bindings.tsv), base kits applied first: the tracker of the pre-check stops there ("addresses that gain a spelling outside EXPECTED_MOVES"). Wanted: 0."""
import os,sys,subprocess
L=os.environ['L']; W=os.environ['W']; g=lambda k,f='HAND.tsv':[l.split('\t') for l in open(L+'/k/%s/%s'%(k,f),encoding='latin-1').read().splitlines()[1:]]
s=subprocess.run(['git','-C',W,'show',os.environ.get('BASEREF','origin/FullDecomp-C')+':rebuild/oracles/self_symbols.tsv'],capture_output=True).stdout.decode('latin-1'); S={}
for l in s.splitlines():
    q=l.split('\t'); S[q[0]]=q[1] if len(q)>1 else ''
b=subprocess.run(['git','-C',W,'show',os.environ.get('BASEREF','origin/FullDecomp-C')+':rebuild/oracles/reloc_bindings.tsv'],capture_output=True).stdout.decode('latin-1'); B={}
for l in b.splitlines():
    q=l.split('\t')
    if len(q)>1: B.setdefault(q[1],set()).add(q[0])
K=sys.argv[1]
for k in sys.argv[2:]:
    for q in g(k):
        if len(q)>3 and q[0]==q[3]: S[q[0]]=q[2]; B[q[0]]={q[2]}
H=g(K); own={q[0]:q[2] for q in H if len(q)>3 and q[0]==q[3]}; n=0; C={}
for a,o,w,t in (q[:4] for q in H if len(q)>3):
    if t not in('-',''): C.setdefault(t,[]).append((a,o,w))
for t,v in sorted(C.items()):
    h=set(B.get(t,()))|({S[t]} if S.get(t) else set()); z=set(h)-{o for a,o,w in v if o!=w}
    if t in own: z.add(own[t])
    elif S.get(t): z.add(S[t])
    z|={w for a,o,w in v}
    if len(z)>max(1,len(h)): print('GAIN',t,'before',len(h),'after',len(z),[(a,w[:70]) for a,o,w in v if w not in h][:4]); n+=1
print(K,'gain',n)
