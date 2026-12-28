# functions of Fable.exe that no row covers: code after padding, outside every catalog length, that a direct call or a pointer in the file reaches
import sys,struct,re,bisect
from collections import defaultdict
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',d,o+i*40) for i in range(n)]
t=secs[0]; tva=0x400000+t[2]; ln=min(t[1],t[3]); txt=d[t[4]:t[4]+ln]; end=tva+ln
size={}
for l in open('rebuild/oracles/auto-re-candidates.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>2 and re.fullmatch('[0-9a-f]{8}',p[0]) and p[2].isdigit(): size[int(p[0],16)]=int(p[2])
A=sorted(a for a in size if tva<=a<end); cov=[]; hi=tva
gaps=[]
for a in A:
    if a>hi: gaps.append((hi,a))
    hi=max(hi,a+size[a])
gaps.append((hi,end))
S0=[g[0] for g in gaps]
def ingap(x):
    k=bisect.bisect_right(S0,x)-1
    return k>=0 and gaps[k][0]<=x<gaps[k][1]
calls=defaultdict(list); jumps=defaultdict(list); ptr=defaultdict(list)
for op,tab in ((b'\xe8',calls),(b'\xe9',jumps)):
    i=txt.find(op)
    while i>=0 and i+5<=len(txt):
        x=tva+i+5+struct.unpack_from('<i',txt,i+1)[0]
        if tva<=x<end and ingap(x): tab[x].append(tva+i)
        i=txt.find(op,i+1)
for s in secs[1:]:
    b=d[s[4]:s[4]+min(s[1],s[3])]
    for j in range(0,len(b)-3,4):
        x=struct.unpack_from('<I',b,j)[0]
        if tva<=x<end and ingap(x): ptr[x].append(0x400000+s[2]+j)
raw=sum(b-a for a,b in gaps); 
starts=[]
for a,b in gaps:
    seg=txt[a-tva:b-tva]; i=0
    while i<len(seg):
        while i<len(seg) and seg[i] in (0xcc,0x90): i+=1
        if i>=len(seg): break
        j=i
        while j<len(seg) and not (seg[j]==0xcc and (j+1>=len(seg) or seg[j+1]==0xcc or (a+j+1)%16==0)): j+=1
        starts.append((a+i,j-i)); i=j
out=open(sys.argv[2],'w'); c=[0]*5
for s,l in starts:
    k='call' if s in calls else 'pointer' if s in ptr else 'jump' if s in jumps else 'none'
    out.write('%08x\t%d\t%s\t%s\t%s\n'%(s,l,k,'aligned' if s%16==0 else '-',txt[s-tva:s-tva+16].hex()))
from collections import Counter
L=[x.split('\t') for x in open(sys.argv[2]) ] if not out.close() else []
print('gaps',len(gaps),'bytes',raw,'chunks',len(L)); print(Counter((x[2],x[3]) for x in L)); print('bytes by kind',{k:sum(int(x[1]) for x in L if x[2]==k) for k in ('call','pointer','jump','none')})
