# fnof.py ADDR..: the function (auto-re-candidates start, name) that holds each address, and the landed own name
import sys,re,bisect,collections
R='/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/rebuild/oracles/'
F={}
for l in open(R+'auto-re-candidates.tsv',errors='replace'):
    x=l.rstrip('\n').split('\t')
    if re.fullmatch('[0-9a-f]{8}',x[0]): F[int(x[0],16)]=x[1]
N={}
for l in open(R+'self_symbols.tsv',errors='replace'):
    x=l.split('\t'); N[x[0]]=x[1]
K=sorted(F)
for a in sys.argv[1:]:
    b=K[bisect.bisect_right(K,int(a,16))-1]; print(a,'%08x'%b,F[b],N.get('%08x'%b,'')[:160])
