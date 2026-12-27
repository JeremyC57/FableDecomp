"""selfmulti.py KIT.. : (2026-12-27, C_TAVERN_1 01229150) own names of the kit that other addresses have in self_symbols.tsv and that the row itself does not have there: self_multi_check.py of the
pre-check stops at them. Exit 1 when extra/KIT/SELF_MULTI_OK.tsv has no line for one. Reads the tree it is started in."""
import sys,os,re,collections
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; H=collections.defaultdict(set)
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.split('\t')
    if len(q)>1: H[q[1]].add(q[0].lower())
bad=0
for K in sys.argv[1:]:
    R=L+'r/'+K+'/'; ok={tuple(l.split('\t')[:2]) for l in open(L+'extra/%s/SELF_MULTI_OK.tsv'%K)} if os.path.exists(L+'extra/%s/SELF_MULTI_OK.tsv'%K) else set(); n=0; own={}
    for a in open(R+'in.txt').read().split():
        p=R+'e/'+a+'.cpp'; m=re.search(r'(?m)^// Leaf:\s*(\S+)',open(p,errors='replace').read()) if os.path.exists(p) else None
        if m: own[a]=m[1]
    if os.path.exists(R+'ren.txt'): own.update(l.strip().split('=',1) for l in open(R+'ren.txt') if '=' in l)
    for a,x in sorted(own.items()):
        o={b for b in set(H.get(x,()))|{b for b in own if own[b]==x} if b not in own or own[b]==x}-{a}
        if o and a not in H.get(x,()) and (x,a) not in ok: print('SELFMULTI',K,a,x,'also at',sorted(o)[:4],len(o)); n+=1
    print('SELFMULTI',K,'rows without a line',n); bad|=n>0
sys.exit(bad)
