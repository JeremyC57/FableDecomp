# onename.py KIT...: one address, one name: callee names of HAND.tsv (made by the trial; -q or no HAND.tsv: the callee lines of qk/KIT/c/*.out) against the home's name (names.txt of the kit, else self_symbols.tsv). Run in a tree at HEAD, before the build.
import sys,os
I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/'
H={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    c=l.rstrip('\n').split('\t'); H[c[0]]=c[1]
QK=1 if '-q' in sys.argv else None; B={}
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    c=l.rstrip('\n').split('\t'); B.setdefault((c[2],c[0]),[]).append(c[1])
for K in [a for a in sys.argv[1:] if a!='-q']:
    LN=[]
    if os.path.exists(I+K+'/HAND.tsv') and QK is None: LN=[l.split('\t')[:4] for l in open(I+K+'/HAND.tsv').read().splitlines()[1:]]
    else:
        C=f'{I}../qk/{K}/c/'; R=[x[:8] for x in sorted(os.listdir(I+K+'/src'))]; miss=[r for r in R if not os.path.exists(C+r+'.out')]
        for r in R:
            if r in miss: continue
            for l in open(C+r+'.out',errors='replace'):
                if l.startswith('    callee '):
                    a,b=l[11:].rstrip('\n').split(' -> ')[:2]
                    for t in B.get((r,a),()): LN.append([r,a,b,t])
        if miss: print(K,'rows without a trial',len(miss),miss[:8])
    N=dict(l.rstrip('\n').split('=',1) for l in open(I+K+'/names.txt') if '=' in l); T={}; f=lambda s:s.replace('??_E','??_G',1)
    for o,old,new,t in LN:
        if new!='self': T.setdefault(t,{}).setdefault(f(new),[]).append(o)
    n=0
    for t,d in sorted(T.items()):
        h=N.get(t,H.get(t)); bad=[x for x in d if h and f(h)!=x]
        if bad or len(d)>1: n+=1; print(K,t,'home',h,'|',{x:d[x] for x in d})
    print(K,'targets',len(T),'to look at',n)
