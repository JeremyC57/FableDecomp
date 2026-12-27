# slots.py TABLE N [BASETABLE]: slots of a class table of Fable.exe with the landed names
import sys,os,struct
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; k=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(k)]
def rd(a,n):
    for s in sec:
        v=s[2]+0x400000
        if v<=a<v+s[1]: q=s[4]+a-v; return d[q:q+n]
G='/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/'
N={}
for l in open(G+'rebuild/oracles/self_symbols.tsv'):
    p=l.split('\t'); N[p[0]]=p[1]
n=int(sys.argv[2]); T=[int(x,16) for x in [sys.argv[1]]+sys.argv[3:]]
R=[struct.unpack('<%dI'%n,rd(t,4*n)) for t in T]
for i in range(n):
    print(i,*['%08x'%r[i] for r in R],'' if len(R)<2 else ('OVR' if R[0][i]!=R[1][i] else ''),N.get('%08x'%R[0][i],'-')[:110])
