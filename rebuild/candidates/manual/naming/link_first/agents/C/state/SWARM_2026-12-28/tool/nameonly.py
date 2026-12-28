"""nameonly.py LANE KIT: every row of the lane: does the object differ from HEAD's object only in symbol names? The names of HEAD are respelled by the pairs of in/KIT/HAND.tsv (row by row); then all
sections (name, flags, data, relocations by symbol name and type) and the symbols (name, value, section, type, class, auxiliary records) have to be equal. Left out: the time stamp, the path of the object file
in .debug$S and of the source (.file); .sxdata holds symbol numbers and is read as names; the numbers of compiler labels ($L12, $T34: read as section and place); the ORDER of the symbol table (the compiler sorts it by a hash of the names)."""
import sys,re,struct,collections
L='/tmp/claude-0/s/912842151751/scratchpad/swarm/tool/'; N=L+sys.argv[1]+'/'; R=open(N+'rows.txt').read().split()
def rd(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,fl=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns
    def nm(x): return (b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1')
    S=[]
    for i in range(n):
        h=b[20+oh+40*i:60+oh+40*i]; sz,ro,rp,lp,nr,nl,ch=struct.unpack_from('<IIIIHHI',h,16); raw=(b[ro:ro+sz] if ro else b'').replace(b'\\obj\\h\\',b'\\obj\\n\\') if h[:8]==b'.debug$S' else (b[ro:ro+sz] if ro else b'')
        S.append((h[:8],sz,ch,raw,[struct.unpack_from('<IIH',b,rp+10*k) for k in range(nr)],nl))
    Y=[];i=0
    while i<ns:
        x=b[ps+18*i:ps+18*i+18]; a=x[17]; Y.append((nm(x),x[8:18],b[ps+18*i+18:ps+18*(i+1+a)])); i+=1+a
    return m,fl,oh,S,Y
K=sys.argv[2]; H={}
for l in open(L+f'in/{K}/HAND.tsv').read().split('\n')[1:]:
    if l: q=l.split('\t'); H.setdefault(q[0],{})[q[1]]=q[2]
EX={'??0CString@@QAE@PAX@Z':'??0CString@@QAE@PAD@Z'} if K=='C_NSOUND_1' else {}   # a copy whose parameter takes the type of the string it is given
if K=='C_NSOUND_3': EX={'??0CString@@QAE@PAX@Z':'??0CString@@QAE@PAD@Z','??0SSampleFormat@@QAE@XZ':'??0CAudioFormat@@QAE@XZ','?v00@PKCBufferedReader@@UAEXXZ':'?OnReadComplete@PKCBufferedReader@@UAEX_NPAE@Z','?Read@COggVorbisStream@@UAEJPAXK@Z':'?Read@COggVorbisStream@@UAEJPAUSAudioBuffer@@K@Z'}   # respelled declarations of the same function or slot
P=collections.Counter(); ok=[]; bad=[]; same=[]
def norm(o,M):
    m,fl,oh,S,Y=o; ix={}; i=0; W=lambda n: M.get(n,n)
    Y=[('$label section %d at %d'%struct.unpack('<hxxI',x[4:6]+b'\0\0'+x[:4]) if re.match(r'\$[A-Z]+\d+$',n) else n,x,u[:8]+b'----'+u[12:] if n=='.sxdata' else u) for n,x,u in Y]
    for n,x,u in Y: ix[i]=n; i+=1+len(u)//18
    weak=lambda x,u: (W(ix[struct.unpack_from('<I',u,0)[0]]),u[4:]) if x[9]==1 and x[8]==105 else u
    return (m,fl,oh),[(s[0],s[1],s[2],tuple(W(ix[k]) for (k,) in struct.iter_unpack('<I',s[3])) if s[0]==b'.sxdata\0' else s[3],[(a,W(ix[j]),t) for a,j,t in s[4]],s[5]) for s in S],collections.Counter((W(n),x,weak(x,u)) for n,x,u in Y if n!='.file')
for r in R:
    M=dict(H.get(r,{}),**(EX if K=='C_NSOUND_3' or r in H and any('PFN' in k or 'LogSink' in k for k in H[r]) else {})); a,b=norm(rd(N+f'obj/h/{r}.obj'),M),norm(rd(N+f'obj/n/{r}.obj'),{}); why=''
    if a[0]!=b[0] or len(a[1])!=len(b[1]): why='header or number of sections'
    for x,y in zip(a[1],b[1]):
        if x!=y and not why: why='section %s: %s'%(x[0].rstrip(b'\0').decode(),[k for k,p,q in zip(('name','size','flags','data','relocations','lines'),x,y) if p!=q]+([(u,v) for u,v in zip(x[4],y[4]) if u!=v][:2] if len(x)>4 else []))
    if a[2]!=b[2] and not why: why='symbols '+str([k[0] for k in (a[2]-b[2])][:2])+' '+str([k[0] for k in (b[2]-a[2])][:2])
    (bad if why else ok).append(r); why and print(r,why)
    if not why and not M: same.append(r)
print(K,'rows',len(R),'| differ from HEAD only in symbol names',len(ok),'(of them no difference at all',len(same),same,') | other',len(bad)); open(N+'nameonly.txt','w').write('\n'.join(ok)+'\n')
