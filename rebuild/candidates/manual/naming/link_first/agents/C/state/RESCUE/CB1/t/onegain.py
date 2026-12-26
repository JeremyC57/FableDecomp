"""onegain.py KIT [BASEKIT...]: addresses that have more names after the kit than before (the tracker of the pre-check stops there: "addresses that gain a spelling outside EXPECTED_MOVES"), base kits applied first.
Names of an address = its self name + every name a landed row binds it by (head_pairs.json of the newest build) + lines of reloc_bindings.tsv. An old name goes only when no landed row outside the
kit still binds it (corrected 26 Dec: the first version dropped it as soon as one row of the kit did, and missed 0x00C48560 of C_PKTABLES_7)."""
import json,os,re,sys,glob,subprocess,collections
L=os.environ['L']; W=os.environ['W']; ref=os.environ.get('BASEREF','origin/FullDecomp-C'); K=sys.argv[1]
g=lambda k:[q for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%k,encoding='latin-1')) if len(q)>3 and q[0]!='owner']
P=json.load(open(max(glob.glob(L+'/out/*/_work/head_pairs.json')+[L+'/pm/head_pairs.json'],key=os.path.getmtime)))['pairs']
B=collections.defaultdict(lambda:collections.defaultdict(set))   # address -> name -> rows
for a,v in P.items():
    if a.endswith('#self'): B[a[:-5]][v]|={a[:-5]+'#self'} if isinstance(v,str) else set()
    elif '#' not in a:
        for s,t in map(tuple,v): B[t][s].add(a)
s=subprocess.run(['git','-C',W,'show',ref+':rebuild/oracles/self_symbols.tsv'],capture_output=True).stdout.decode('latin-1')
for l in s.splitlines():
    q=l.split('\t')
    if len(q)>1 and q[1]: 
        if not any(x.endswith('#self') for r in B[q[0]].values() for x in r): B[q[0]][q[1]].add(q[0]+'#self')
b=subprocess.run(['git','-C',W,'show',ref+':rebuild/oracles/reloc_bindings.tsv'],capture_output=True).stdout.decode('latin-1')
for l in b.splitlines():
    q=l.split('\t')
    if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[1]) and not B[q[1]].get(q[0]): B[q[1]][q[0]].add('table')
def apply(k):
    t=set()
    for a,o,w,x in (q[:4] for q in g(k)):
        if not re.fullmatch('[0-9a-f]{8}',x): continue
        t.add(x); N=B[x]
        if o!=w:
            for r in (a,a+'#self') if a==x else (a,): N[o].discard(r)
            N[o].discard('table') if not N[o]-{'table'} else None
        N[w].add(a)
        if a==x:
            for n in N: 
                if n!=w: N[n].discard(a+'#self')
            N[w].add(a+'#self')
    return t
names=lambda x:{n for n,r in B[x].items() if r}
for k in sys.argv[2:]: apply(k)
import copy
T={q[3] for q in g(K) if re.fullmatch('[0-9a-f]{8}',q[3])}; before={x:names(x) for x in T}; apply(K); n=0
for x in sorted(T):
    z=names(x); new=z-before[x]
    if len(z)>max(1,len(before[x])):
        n+=1; print('GAIN',x,'before',len(before[x]),'after',len(z),'new',[m[:80] for m in sorted(new)])
        for m in sorted(before[x]&z): print('   stays',m[:90],'by',sorted(B[x][m])[:8])
print(K,'gain',n)
