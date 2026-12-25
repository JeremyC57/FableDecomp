# reltar.py EQ.txt.. : unique relocation targets of functions read by eqretail.py, against self_symbols / reloc_bindings of wt_cb2_h (?A0x numbers ignored)
import sys,re,subprocess
W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_h/rebuild/oracles/'; N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
own={}; bind={}
for l in open(W+'self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: own[q[0].lower()]=N(q[1])
for l in open(W+'reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: bind.setdefault(q[1].lower(),set()).add(N(q[0]))
T={}
for f in sys.argv[1:]:
    ok=False
    for l in open(f):
        if l.startswith('=='): a=l.split()[1]; continue
        if re.search(r' \d+ (N?EQ)\b',l): ok=' EQ' in l; 
        m=re.match(r'\s+0x[0-9a-f]+ (-?0x[0-9a-f]+) \S+ (\S+)',l)
        if m: T.setdefault((int(m[1],16)&0xffffffff,N(m[2])),set()).add((a,ok))
n=0
for (t,s),w in sorted(T.items()):
    h='%08x'%t; n+=1
    st='OK self' if own.get(h)==s else 'OK bound' if s in bind.get(h,()) else 'NEW'
    if st=='NEW': print(h,s[:130],'| self',own.get(h,'-')[:110],'| bound',len(bind.get(h,())),'| in',len(w),sorted(w)[0][0], '' if all(x[1] for x in w) else 'NEQ')
print(n,'targets')
